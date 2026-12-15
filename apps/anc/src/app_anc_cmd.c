/***************************************************************************
 *
 * ANC debug commands over the trace UART.
 *
 *   [ANC,help]
 *   [ANC,status]          current/target mode, coefficient source, opened paths, gains
 *   [ANC,local|N]         switch this earbud only, no TWS sync (N: 0 OFF, 1 ANC, 2 TT)
 *   [ANC,gain|ff|80]      ff/fb/tt gain x100 (0..200). Runs in the ANC thread and
 *                         lasts until the next mode switch: fade-in resets all gains.
 *   [ANC,dump]            coefficients used by the current mode
 *   [ANC,dump|N]          all paths of coefficient set N
 *
 * Synced mode switching stays on [IBRT_UI,anc_switch|N].
 *
 ****************************************************************************/
#if defined(APP_TRACE_RX_ENABLE)
#include <string.h>
#include <stdlib.h>
#include "plat_types.h"
#include "hal_trace.h"
#include "hal_aud.h"
#include "tgt_hardware.h"
#include "aud_section.h"
#include "anc_process.h"
#include "app_trace_rx.h"
#include "app_anc.h"
#include "app_anc_table.h"
#include "app_anc_utils.h"
#include "app_anc_cmd.h"

#ifndef ANC_COEF_LIST_NUM
#define ANC_COEF_LIST_NUM                   (1)
#endif

#define APP_ANC_CMD_NAME                    "ANC"
#define APP_ANC_CMD_BUF_SIZE                (64)
#define APP_ANC_CMD_ARGS_MAX                (3)
#define APP_ANC_CMD_GAIN_MAX                (200)   // x100, i.e. 2.0 (+6 dB)
#define APP_ANC_CMD_NUM_MAX                 (100000)

#define APP_ANC_CMD_ALL_TYPES               (ANC_FEEDFORWARD | ANC_FEEDBACK | ANC_TALKTHRU | ANC_MUSICCANCLE)

// Defined in config/<chip>/anc_cfg.c. anc_load_cfg() repoints them to flash when the aud_section is valid.
extern const struct_anc_cfg * anc_coef_list_50p7k[ANC_COEF_LIST_NUM];
extern const struct_anc_cfg * anc_coef_list_48k[ANC_COEF_LIST_NUM];
extern const struct_anc_cfg * anc_coef_list_44p1k[ANC_COEF_LIST_NUM];

static const char *app_anc_cmd_mode_name(uint32_t mode)
{
#if defined(ANC_MODE_OFF_ANC_TT)
    static const char * const names[APP_ANC_MODE_QTY] = { "OFF", "ANC", "TT" };

    return (mode < APP_ANC_MODE_QTY) ? names[mode] : "INVALID";
#else
    if (mode >= APP_ANC_MODE_QTY) {
        return "INVALID";
    }
    return (mode == APP_ANC_MODE_OFF) ? "OFF" : "ON";
#endif
}

static int32_t app_anc_cmd_index(uint32_t index)
{
    return (index == ANC_INVALID_COEF_INDEX) ? -1 : (int32_t)index;
}

static int32_t app_anc_cmd_gain_x100(enum ANC_TYPE_T type)
{
    float gain_l = 0.0f;
    float gain_r = 0.0f;

    app_anc_get_total_gain_f32(type, &gain_l, &gain_r);

    return (int32_t)(gain_l * 100 + 0.5f);
}

// Split "a|b|c" in place. Returns the number of fields, or max + 1 if there are more than max.
static uint32_t app_anc_cmd_split(char *str, char *argv[], uint32_t max)
{
    uint32_t argc = 0;
    char *p = str;

    while (p != NULL) {
        if (argc == max) {
            return max + 1;
        }
        argv[argc++] = p;
        p = strchr(p, '|');
        if (p != NULL) {
            *p++ = '\0';
        }
    }

    return argc;
}

static bool app_anc_cmd_parse_u32(const char *str, uint32_t *val)
{
    char *end = NULL;
    unsigned long num;

    if ((str == NULL) || (str[0] < '0') || (str[0] > '9')) {
        return false;
    }

    num = strtoul(str, &end, 10);
    if ((end == NULL) || (*end != '\0') || (num > APP_ANC_CMD_NUM_MAX)) {
        return false;
    }

    *val = (uint32_t)num;

    return true;
}

static bool app_anc_cmd_parse_type(const char *str, enum ANC_TYPE_T *type)
{
    if (strcmp(str, "ff") == 0) {
        *type = ANC_FEEDFORWARD;
    } else if (strcmp(str, "fb") == 0) {
        *type = ANC_FEEDBACK;
    } else if (strcmp(str, "tt") == 0) {
        *type = ANC_TALKTHRU;
    } else {
        return false;
    }

    return true;
}

static const struct_anc_cfg **app_anc_cmd_get_coef_list(enum AUD_SAMPRATE_T rate)
{
    switch (rate) {
        case AUD_SAMPRATE_50781:
            return anc_coef_list_50p7k;
        case AUD_SAMPRATE_48000:
            return anc_coef_list_48k;
        case AUD_SAMPRATE_44100:
            return anc_coef_list_44p1k;
        default:
            return NULL;
    }
}

static const char *app_anc_cmd_coef_src_name(app_anc_coef_src_t src)
{
    switch (src) {
        case APP_ANC_COEF_SRC_FLASH:
            return "flash";
        case APP_ANC_COEF_SRC_DEFAULT:
            return "default";
        default:
            return "unknown";
    }
}

static void app_anc_cmd_help(void)
{
    ANC_TRACE(0, "[ANC] commands:");
    ANC_TRACE(0, "[ANC]   [ANC,status]");
    ANC_TRACE(0, "[ANC]   [ANC,local|N]     N: 0..%d, this earbud only (no TWS sync)", APP_ANC_MODE_QTY - 1);
    ANC_TRACE(0, "[ANC]   [ANC,gain|ff|80]  ff/fb/tt, x100, 0..%d, until the next mode switch", APP_ANC_CMD_GAIN_MAX);
    ANC_TRACE(0, "[ANC]   [ANC,dump]        coefficients of the current mode");
    ANC_TRACE(0, "[ANC]   [ANC,dump|N]      all paths of coefficient set N (0..%d)", ANC_COEF_LIST_NUM - 1);
}

static void app_anc_cmd_status(void)
{
    app_anc_mode_t mode = app_anc_get_curr_mode();
    app_anc_mode_t target = app_anc_get_target_mode();
    app_anc_coef_index_cfg_t index_cfg = app_anc_table_get_cfg(mode);

    ANC_TRACE(0, "[ANC] mode: %d(%s), target: %d(%s), work: %s",
              mode, app_anc_cmd_mode_name(mode), target, app_anc_cmd_mode_name(target),
              app_anc_work_status() ? "ON" : "OFF");
    ANC_TRACE(0, "[ANC] coef source at boot: %s, sample rate: %d, coef sets: %d",
              app_anc_cmd_coef_src_name(app_anc_get_coef_src()), app_anc_get_sample_rate(), ANC_COEF_LIST_NUM);
    ANC_TRACE(0, "[ANC] coef set ff: %d, fb: %d, tt: %d",
              app_anc_cmd_index(index_cfg.ff), app_anc_cmd_index(index_cfg.fb), app_anc_cmd_index(index_cfg.tt));
    ANC_TRACE(0, "[ANC] opened ff: %d, fb: %d, tt: %d, mc: %d",
              !!anc_opened(ANC_FEEDFORWARD), !!anc_opened(ANC_FEEDBACK),
              !!anc_opened(ANC_TALKTHRU), !!anc_opened(ANC_MUSICCANCLE));
    ANC_TRACE(0, "[ANC] total gain(x100) ff: %d, fb: %d, tt: %d",
              app_anc_cmd_gain_x100(ANC_FEEDFORWARD), app_anc_cmd_gain_x100(ANC_FEEDBACK),
              app_anc_cmd_gain_x100(ANC_TALKTHRU));
}

static void app_anc_cmd_local(const char *arg)
{
    uint32_t mode = 0;

    if (!app_anc_cmd_parse_u32(arg, &mode) || (mode >= APP_ANC_MODE_QTY)) {
        ANC_TRACE(0, "[ANC] ERROR: invalid mode '%s', expect 0..%d", arg, APP_ANC_MODE_QTY - 1);
        return;
    }

    if (app_anc_switch_locally((app_anc_mode_t)mode)) {
        ANC_TRACE(0, "[ANC] ERROR: local switch to %d failed", mode);
        return;
    }

    ANC_TRACE(0, "[ANC] local switch -> %d(%s), not synced to the peer", mode, app_anc_cmd_mode_name(mode));
}

static void app_anc_cmd_gain(const char *type_str, const char *gain_str)
{
    enum ANC_TYPE_T type = ANC_NOTYPE;
    uint32_t gain_x100 = 0;
    float gain;

    if (!app_anc_cmd_parse_type(type_str, &type)) {
        ANC_TRACE(0, "[ANC] ERROR: invalid path '%s', expect ff/fb/tt", type_str);
        return;
    }

    if (!app_anc_cmd_parse_u32(gain_str, &gain_x100) || (gain_x100 > APP_ANC_CMD_GAIN_MAX)) {
        ANC_TRACE(0, "[ANC] ERROR: invalid gain '%s', expect 0..%d (x100)", gain_str, APP_ANC_CMD_GAIN_MAX);
        return;
    }

    gain = (float)gain_x100 / 100;
    if (app_anc_thread_set_gain(type, gain, gain)) {
        ANC_TRACE(0, "[ANC] ERROR: ANC is not initialized");
        return;
    }

    ANC_TRACE(0, "[ANC] %s gain -> %d/100, applied in the ANC thread, reset by the next mode switch",
              type_str, gain_x100);
}

static void app_anc_cmd_dump_item(const char *path, uint32_t set, const aud_item *item)
{
    uint32_t num = item->iir_counter;

    if (num > AUD_IIR_NUM) {
        num = AUD_IIR_NUM;
    }

    ANC_TRACE(0, "[ANC] %s set %d: total_gain %d, bypass %d, iir_counter %d, dac_offset %d, adc_offset %d",
              path, set, item->total_gain, item->iir_bypass_flag, item->iir_counter,
              item->dac_gain_offset, item->adc_gain_offset);

    for (uint32_t i = 0; i < num; i++) {
        const anc_iir_coefs *coef = &item->iir_coef[i];

        ANC_TRACE(0, "[ANC]   %s iir%d b: 0x%08x 0x%08x 0x%08x, a: 0x%08x 0x%08x 0x%08x",
                  path, i, coef->coef_b[0], coef->coef_b[1], coef->coef_b[2],
                  coef->coef_a[0], coef->coef_a[1], coef->coef_a[2]);
    }
}

static void app_anc_cmd_dump_set(const struct_anc_cfg **list, uint32_t set, uint32_t types)
{
    const struct_anc_cfg *cfg;

    if ((set >= ANC_COEF_LIST_NUM) || (list[set] == NULL)) {
        ANC_TRACE(0, "[ANC] ERROR: coef set %d does not exist (sets: %d)", set, ANC_COEF_LIST_NUM);
        return;
    }

    cfg = list[set];

    if (types & ANC_FEEDFORWARD) {
        app_anc_cmd_dump_item("FF", set, &cfg->anc_cfg_ff_l);
    }
    if (types & ANC_FEEDBACK) {
        app_anc_cmd_dump_item("FB", set, &cfg->anc_cfg_fb_l);
    }
#if (AUD_SECTION_STRUCT_VERSION != 1)
    if (types & ANC_TALKTHRU) {
        app_anc_cmd_dump_item("TT", set, &cfg->anc_cfg_tt_l);
    }
    if (types & ANC_MUSICCANCLE) {
        app_anc_cmd_dump_item("MC", set, &cfg->anc_cfg_mc_l);
    }
#endif
}

static void app_anc_cmd_dump(const char *arg)
{
    enum AUD_SAMPRATE_T rate = app_anc_get_sample_rate();
    const struct_anc_cfg **list = app_anc_cmd_get_coef_list(rate);
    app_anc_mode_t mode = app_anc_get_curr_mode();
    app_anc_coef_index_cfg_t index_cfg = app_anc_table_get_cfg(mode);

    if (list == NULL) {
        ANC_TRACE(0, "[ANC] ERROR: no coefficient list for sample rate %d", rate);
        return;
    }

    ANC_TRACE(0, "[ANC] coefficients at sample rate %d, source at boot: %s",
              rate, app_anc_cmd_coef_src_name(app_anc_get_coef_src()));

    if (arg != NULL) {
        uint32_t set = 0;

        if (!app_anc_cmd_parse_u32(arg, &set)) {
            ANC_TRACE(0, "[ANC] ERROR: invalid coef set '%s'", arg);
            return;
        }
        app_anc_cmd_dump_set(list, set, APP_ANC_CMD_ALL_TYPES);
        return;
    }

    if (mode == APP_ANC_MODE_OFF) {
        ANC_TRACE(0, "[ANC] mode OFF, no coefficients in use. Use [ANC,dump|N] to print set N");
        return;
    }

    ANC_TRACE(0, "[ANC] mode %d(%s)", mode, app_anc_cmd_mode_name(mode));
    if (index_cfg.ff != ANC_INVALID_COEF_INDEX) {
        app_anc_cmd_dump_set(list, index_cfg.ff, ANC_FEEDFORWARD);
    }
    if (index_cfg.fb != ANC_INVALID_COEF_INDEX) {
        // MC is loaded from the same set as FB (app_anc_select_coef adds ANC_MUSICCANCLE to FB)
#if defined(AUDIO_ANC_FB_MC_HW)
        app_anc_cmd_dump_set(list, index_cfg.fb, ANC_FEEDBACK | ANC_MUSICCANCLE);
#else
        app_anc_cmd_dump_set(list, index_cfg.fb, ANC_FEEDBACK);
#endif
    }
    if (index_cfg.tt != ANC_INVALID_COEF_INDEX) {
        app_anc_cmd_dump_set(list, index_cfg.tt, ANC_TALKTHRU);
    }
}

static unsigned int app_anc_cmd_callback(unsigned char *buf, unsigned int len)
{
    char cmd[APP_ANC_CMD_BUF_SIZE];
    char *argv[APP_ANC_CMD_ARGS_MAX];
    uint32_t argc;

    if ((buf == NULL) || (len == 0) || (len >= sizeof(cmd))) {
        ANC_TRACE(0, "[ANC] ERROR: empty or too long command (len: %d)", len);
        app_anc_cmd_help();
        return 1;
    }

    memcpy(cmd, buf, len);
    cmd[len] = '\0';
    ANC_TRACE(0, "[ANC] cmd: %s", cmd);

    argc = app_anc_cmd_split(cmd, argv, APP_ANC_CMD_ARGS_MAX);

    if ((argc == 1) && (strcmp(argv[0], "status") == 0)) {
        app_anc_cmd_status();
    } else if ((argc == 2) && (strcmp(argv[0], "local") == 0)) {
        app_anc_cmd_local(argv[1]);
    } else if ((argc == 3) && (strcmp(argv[0], "gain") == 0)) {
        app_anc_cmd_gain(argv[1], argv[2]);
    } else if ((argc == 1) && (strcmp(argv[0], "dump") == 0)) {
        app_anc_cmd_dump(NULL);
    } else if ((argc == 2) && (strcmp(argv[0], "dump") == 0)) {
        app_anc_cmd_dump(argv[1]);
    } else {
        if ((argc != 1) || (strcmp(argv[0], "help") != 0)) {
            ANC_TRACE(0, "[ANC] ERROR: unknown command");
        }
        app_anc_cmd_help();
        return 1;
    }

    return 0;
}

void app_anc_cmd_init(void)
{
    app_trace_rx_register(APP_ANC_CMD_NAME, app_anc_cmd_callback);
}
#endif
