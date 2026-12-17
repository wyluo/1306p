# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

BES (Bestechnic) Bluetooth earbud SDK (`cust/ep_comm_sdk_v3.0`; sub-repo commits are listed in `commit_note.txt`). One tree covers several chips (best1306p/1502x/1502p/1503/1503p/1307p/1307ph/1505). **The product target is best1503**, built with `build_best1503.sh` (renamed locally from `build_best1306p.sh`). Read `config/best1503/` and `*/best1503/` driver dirs, not the other chips'.

A second target is **best1502p**: the M50xNC wired USB-C headphone, worked on in branch `1502p_usb_audio`. It is built with `bash build_best1502p.sh`. For that work read `config/best1502p/` and `*/best1502p/`, and see the section "best1502p: M50xNC USB audio" below. Everything else in this file describes best1503 unless it says otherwise.

## Build

```bash
./build_best1503.sh          # app image + prod_test/ota_copy for best1503
./build_best1503.sh clean    # rm -rf out/*  (all chips)
./build_best1503.sh lst      # also emit .lst disassembly
```

- `tools/com_sdk/cust/build_pro_<chip>_<NNNN>.sh` are standalone per-customer-project builds. Each one hard-codes its own flag set plus `BES_LIB_DIR=lib/bes/<chip>/PRO_<NNNN>`, and calls `make` directly. They do not go through `build_cust_cmd.sh`. They are run only by `tools/com_sdk/build_pro_all.sh`. The 1503 one is `build_pro_1503_0001.sh` (LEA + GFPS/SASS + Gemini hotword, no ANC), and `build_pro_all.sh` does not call it.

- The script calls `tools/com_sdk/build_cust_cmd.sh best1503`. It composes and runs `make T=best1503 <FLAG=val ...> -j64`, then `make T=prod_test/ota_copy CHIP=best1503 ...`, and echoes both lines at the end.
- To change a feature, rerun that `make` line with extra `FLAG=val`. A command-line value overrides the `?=` defaults in `config/best1503/*.mk` and `config/common.mk`. Some `.mk` files force values with `:=`; for example, `APP_ANC_TEST=1` forces `TOTA_v2 := 1`.
- Outputs: `out/best1503/best1503.{bin,elf}` and `out/prod_test/ota_copy/ota_copy.bin`. `out/<T>/` mirrors the source tree.
- `ALLOW_WARNING=0` (set by the script) adds `-Werror`, so new warnings break the build.
- There is no host-side test suite. `tests/` holds standalone firmware images (programmer, hwtest, ...), not unit tests.

### Prerequisites on a fresh checkout

- `arm-none-eabi-gcc` from GNU Arm Embedded **10.3-2021.10** on `PATH`.
- **Git LFS**: every `*.a` / `*.bin` is in LFS (`.gitattributes`). Without `git lfs pull`, the libs are 131-byte pointer files and the link fails.
- Two per-chip symlinks are required. They are untracked (root `.gitignore`), and no script creates them:
  `ln -s bthost_generic bthost && ln -s algorithms_generic multimedia/algorithms`
  1307p and 1307ph use their own `bthost_*` / `algorithms_*` variants instead.
- Scripts under `tools/` may lack the exec bit (`build_pro_all.sh` does `chmod 777 tools/* tools/com_sdk/* tools/com_sdk/cust/*`). The post-link step needs it.
- `nn/cmsis-nn` is **BES's fork** of CMSIS-NN (commit in `commit_note.txt`). The prebuilt speech/NN libs depend on it. Never swap in upstream ARM CMSIS-NN.
- Some `.gitignore` files come from BES's multi-repo layout. `nn/.gitignore` once hid `cmsis-nn/` and still hides `bes-nn/`, `tflite-micro/`, `ethosu-*`. If a directory seems missing after a clone, run `git check-ignore -v <path>`.

## Architecture

**Build system**: Kbuild-style recursive make (`Makefile`, `scripts/build.mk`).
- `T=` selects `config/<T>/target.mk`.
- `config/common.mk` (~6k lines) turns feature flags into `-D` defines, include paths and module selection. Grep it for a flag to see what that flag pulls in.

**Source vs prebuilt libraries**: many modules ship only as archives in `lib/bes/<CHIP>/`.
- `scripts/lib.mk` builds an archive from source when its sources exist, and otherwise links the prebuilt `.a`.
- The archive name gets suffixes from flags in `config/lib.mk` (`_ble`, `_anc`, `_gfps`, `_sass`, `_btgatt`, `_ai`, `_log_compressed`, ...). Toggling `BLE`, `ANC_APP`, `GFPS_ENABLE` etc. therefore changes which prebuilt lib must exist. Check `lib/bes/best1503/` before changing them.
- `FORCE_TO_USE_LIB=1` forces prebuilt libs. `GEN_LIB=1` regenerates them.
- Closed code lives only in libs: libmultimedia, lib_speech, the BT stack, libanc_spp_tool.

**Board/product config** (`config/best1503/`):
- `target.mk`: feature defaults, `DEBUG_PORT` (UART0), `TRACE_BAUD_RATE` (1152000).
- `tgt_hardware.h/.c`: keys, mic channel map (`ANC_FF/FB/TT_MIC_CH_*`), VMIC routing (`ANC_VMIC_CFG` vs `VMIC_MAP_CFG`), codec input paths, volume tables. `tgt_hardware.c` `#include`s `anc_cfg.c` and `audio_cfg.c`.
- `anc_config.mk`: ANC flags. It is included only when `ANC_ENABLE=1`.
- If `BESUI_TWS_EN` / `BESUI_STEREO_EN` is set, `config/besui.mk` and `apps/besui/besui_define.h` override the `tgt_hardware.h` macros with values from `besui_param/`. The default build has BESUI off.

**Layers**:
- `apps/`: app/UI logic. `apps/main/apps.cpp` holds init and the key table.
- `services/`: BT app, audioflinger, `nv_section/aud_section` (tuning data in flash), `tota_v2` (SPP tool protocol).
- `multimedia/`: audio algorithms.
- `bthost/`: BT host stack.
- `platform/`: `hal/<chip>/` and `drivers/{ana,codec,codec_dsp}/<chip>/`. Mic bias volts are set in `pmu_<chip>.c`, ANC ADC gain in `analog_<chip>.c`.
- Also `rtos/`, `utils/`, `nn/` (cmsis-nn + `beco` NN noise suppression), `thirdparty/`.

**ANC path** (best1503):
- `apps/anc/src/app_anc.c` runs a mode state machine. `app_anc_table.c` maps each `APP_ANC_MODE*` to FF/FB/TT coefficient indices.
- Product modes come from `ANC_MODE_OFF_ANC_TT=1` (`config/best1503/anc_config.mk`): OFF / ANC (`APP_ANC_MODE1`, FF+FB, coef set 0) / TT (`APP_ANC_MODE2`, TT+FB, coef set 1). The PWR key cycles through them. TT needs `AUDIO_ANC_TT_HW=1` and an `IIR_TT_COUNTER` > 0. To add a mode, change these together: `ANC_COEF_NUM` (max 10), the three lists in `config/best1503/anc_cfg.c`, and the enum and table in `app_anc.h` / `app_anc_table.c`. The enum trim sits behind that macro because `app_anc.h` is shared across chips.
- `anc_select_coef()` in `platform/drivers/codec_dsp/anc_cfg.c` ignores any index ≥ `ANC_COEF_LIST_NUM` (from `tgt_hardware.h`).
- `anc_load_cfg()` takes coefficients from the flash aud_section if it is valid (written by the BES tuning tool over SPP/TOTA). Otherwise it uses the defaults in `config/best1503/anc_cfg.c`, which are pass-through biquads.

**Debug**:
- Trace log goes out on UART0.
- UART commands use the form `[name,args]` and are registered with `app_trace_rx_register()` (`apps/common/app_trace_rx.c`). The table holds `APP_TRACE_RX_ROLE_NUM` (10) groups, and about 8 are taken at boot. A registration past the limit is only logged, so check the count before adding a group.
- ANC debug commands live in `apps/anc/src/app_anc_cmd.c`: `[ANC,help]`, `[ANC,status]`, `[ANC,local|N]`, `[ANC,gain|ff|80]`, `[ANC,dump]`, `[ANC,dump|N]`. Synced switching is `[IBRT_UI,anc_switch|N]`. The `audio_test` command set, e.g. `anc_switch`, is registered only when `AUDIO_DEBUG_CMD=1`; the build script passes 0.

**代码改动**
- sdk的代码区域有非bes官方的增删改查，用USER_PROGREM宏包含
- sdk的代码区域有bes官方的增删改查，用SDK_PROGREM宏包含
- 两个宏在 `config/best1503/target.mk` 中定义（`USER_PROGREM ?= 1` / `SDK_PROGREM ?= 1` → `-D`），编译时传 `USER_PROGREM=0` 或 `SDK_PROGREM=0` 可关掉对应改动，回到 BES 原版。
- **best1502p 拼写不同**：`config/best1502p/target.mk` 定义的是 `USER_PROGRAM` / `SDK_PROGRAM`（用法相同，传 `USER_PROGRAM=0` 关掉）。给 1502p 写的改动用 `USER_PROGRAM`：目前 `apps/main/apps.cpp`、`services/norflash_api/norflash_api.cpp`、`services/audio_bt/app_media_player.cpp`、`tests/anc_usb/anc_usb_app.c`、`tests/anc_usb/usb_audio_app.c`、`apps/usbaudio/Makefile`、`config/best1502p/tgt_hardware.c`、`config/best1502p/tgt_hardware.h`、`bthost_generic/apps/bta_apps/earbuds/src/app_ibrt_keyboard.cpp` 里的都是这个拼写，在 best1503 上不生效；反之 `USER_PROGREM` 包的改动在 1502p 上不生效。
- 只对 `T=best1503`（`USER_PROGREM`）/ `T=best1502p`（`USER_PROGRAM`）生效：`prod_test/ota_copy` 等其他 target 不读这些 target.mk，宏未定义。共享代码若也被这些 target 编译，包起来的改动在那边不会生效。
- 写法（以 USER_PROGREM 为例，SDK_PROGREM 同理），保留原代码便于对比和回退：
  ```c
  /* 修改 */
  #ifdef USER_PROGREM
      new_code();
  #else
      bes_original_code();
  #endif

  /* 新增 */
  #ifdef USER_PROGREM
      added_code();
  #endif

  /* 删除 */
  #ifndef USER_PROGREM
      removed_bes_code();
  #endif
  ```
- Makefile/.mk 里的改动用 `ifeq ($(USER_PROGREM),1) ... else ... endif` 包含。
- Shell 脚本没有宏，改动处加注释 `# [USER_PROGRAM]`（见 `tools/com_sdk/build_cust_cmd.sh`）。

## best1502p: M50xNC USB audio

The product is a wired headphone with ANC. It is powered from USB (USB-C, bus power) and has no BT, no A2DP and no battery. The spec is `../../spec/M50xNC-SPEC 20260616-EX(1).xlsx`, Sheet1. Rows 13-18 are the USB audio requirements:
- UAC2.0
- 44.1/48/88.2/96/176.4/192/384k
- 16/24/32 bit
- Windows (WDM, plus ASIO2.0 through a third-party driver), macOS/iOS/iPadOS (Core Audio)

**Build**
- `bash build_best1502p.sh`. The file has no exec bit, so `./build_best1502p.sh` fails. Its `clean` and `lst` work the same way as for best1503. Output goes to `out/best1502p/best1502p.{bin,map}`.
- For `best1502p`, `tools/com_sdk/build_cust_cmd.sh` uses `HEADSET_CFG` (`IBRT=0 IBRT_UI=0`, TWS off) instead of `TWS_CFG`, and adds `$USB_AUDIO_CFG`. Other chips are unchanged.
  - The default is UAC1: `BTUSB_AUDIO_MODE=1 USB_AUDIO_APP=1 USB_ISO=1`. That gives full speed, 48k/16bit, linked against `lib/bes/best1502p/libusbdev_ble_anc.a`. This builds and is only for bringing up the USB path.
  - Temporary diagnostics (`USER_PROGRAM`, `apps/usbaudio/Makefile` → `tests/anc_usb/usb_audio_app.c`, off by default): `USB_AUDIO_DIAG=1 bash build_best1502p.sh` prints `DIAG play:` / `DIAG cap:` once a second (callback counts, bytes, peaks of USB data and of the DAC buffer). `USB_AUDIO_DIAG_SINE=1` also replaces the DAC data with a 1 kHz -12 dBFS sine while the playback stream runs, to test DAC → HP hardware without host data. Make reads these from the environment.
  - `USB_AUDIO_UAC2_BUILD=1 bash build_best1502p.sh` selects UAC2: `USB_ISO=1 USB_HIGH_SPEED=1 USB_AUDIO_UAC2=1 USB_AUDIO_DYN_CFG=1`, 16/24/32 bit. **The link fails** until BES delivers `lib/bes/best1502p/libusbdev_dyn_uac2_ble_anc.a`.
- Crash triage: `../死机专项.md` (outside the repo, next to `ANC_best1503.md`) has the step-by-step handbook (dump fields, addr2line/objdump/nm commands, a `crash_decode` shell function) and the post-mortems of the three 2026-12-16 crashes. The elf must come from the same build as the log (compare `BUILD_DATE`).

**Boot path**
1. `app_init()` (`apps/main/apps.cpp`) calls `app_battery_open()`. best1502p sets `CHARGER_PLUGINOUT_RESET=0`, so booting with USB plugged in returns `APP_BATTERY_OPEN_MODE_CHARGING_PWRON`, not `CHARGING`.
2. The `USER_PROGRAM` blocks set `pwron_case = APP_POWERON_CASE_CHARGING` and `goto exit`. The stock SDK never assigns that value, so without the patch USB mode is never entered.
3. `exit:` calls `app_usbaudio_entry()`, then `btusbaudio_entry()`, then `anc_usb_open()` (`apps/usbaudio/usbaudio_entry.c`). That loops forever on `usb_audio_app_loop()` / `anc_usb_app_loop()`. BT is never started.
4. Because `app_init` jumps to `exit:` early, nothing after `app_battery_open()` runs: no `af_open()` second call is allowed (it asserts), and `app_audio_open()` / `app_prompt_list_init()` never run, so any `media_PlayAudio()` would hit a NULL prompt list. The `USER_PROGRAM` blocks set `app_usbaudio_mode = true` **before** `btusbaudio_entry()` (stock code set it after a call that never returns, so `app_usbaudio_mode_on()` was always false) and make `media_PlayAudio()` return in USB mode. The battery module (`app_battery.cpp`) then skips voltage handling in USB mode.
5. The USB capture path is `CFG_HW_AUD_INPUT_PATH_USBAUDIO` in `config/best1502p/tgt_hardware.c`. The lib's mic is 2 ch, so it must have 2 mics: the `USER_PROGRAM` block uses CH0|CH1 (FF L/R, shared with ANC FF). BES's 1-mic default asserts in `hal_codec_setup_stream`.

**Code map**
- `platform/drivers/usb/usb_dev/`:
  - `usb_audio.c` / `usb_audio_sync.c` hold the UAC descriptors, endpoints and sync. They are **closed source** and ship only in `lib/bes/best1502p/**/libusbdev*.a`.
  - `cfg/usb_dev_desc.c` holds VID/PID and the string descriptors (open source, built from source, not in libusbdev). BES's defaults are VID `0xBE57`, product "Best Audio", manufacturer "bestechnic", and a PID that changes with UAC1/UAC2 and bit depth. The customer's identity is set by the `USER_PROGRAM` block at the end of `config/best1502p/tgt_hardware.h`: product "ATH-M50xNC-USB", VID `0x0909`, PID `0x007A`, fixed for every build. Manufacturer and serial strings are still BES's. The make vars `USB_AUDIO_VENDOR_ID` / `USB_AUDIO_PRODUCT_ID` override the header.
  - `uaud_cfg_flags.mk` maps the `USB_AUDIO_<rate>` / `USB_AUDIO_<n>BIT` flags.
- `tests/anc_usb/usb_audio_app.c` (open source, about 6.8k lines) is the app layer. It handles rate and bit-depth switching (UAC2 branches included), codec streams, `PLL_TUNE_SAMPLE_RATE` sync to host SOF, volume and HID. `apps/usbaudio/Makefile` compiles it into the BT app.
- In USB mode, ANC runs through `tests/anc_usb/anc_usb_app.c`, **not** the `apps/anc` mode state machine.
- `config/anc_usb/` + `tests/anc_usb/anc_usb_main.c` (`T=anc_usb`) is BES's standalone USB+ANC reference. It defaults to HS + UAC2 + DYN_CFG. It is not used for this product.
- The codec DAC table in `platform/hal/best1502p/hal_codec_best1502p.c` goes up to 384k, 88.2k included. Playback to the DAC is 24-bit, so 32-bit USB input is truncated.

**libusbdev pitfalls**
- The lib name is built by `platform/drivers/usb/usb_dev/Makefile` from these parts, in order: `libusbdev`, `_dyn`, `_s<USB_AUDIO_SEND_CHAN>`, `_uac2`, then the `config/lib.mk` suffixes (`_ble`, `_anc`, ...). To see which lib a flag set needs without building: `make T=best1502p <flags> -n | grep -o 'libusbdev[A-Za-z0-9_]*\.a' | sort -u`.
- A `_dyn` lib name does not say which rates and bit depths are inside. For example, `PRO_0020/libusbdev_dyn_s1_ble_anc.a` is only 24bit at 48k/96k. To check, extract `usb_audio.o` and dump `.rodata.configDescriptor.*` and `.rodata.*sample_rate_list` / `samp_freq_range_*` with `arm-none-eabi-objdump -s`.
- The only UAC2 lib for 1502p is `PRO_0008/libusbdev_uac2_ble.a`, which is 48k/16bit with `bInterval=4`. 384k/32bit stereo is 3072 B/ms, which is over the 1024 B HS iso packet limit at 1 ms intervals, so it needs packets every microframe. BES has to confirm this.
- **The SDK has no 88.2k USB rate.** There is no `USB_AUDIO_88_2K` in `uaud_cfg_flags.mk`, `usb_dev_desc.c` or `usb_audio_frm_defs.h`. BES has to add it.
- `common.mk` does not force `USB_AUDIO_SEND_CHAN` here, so there is no `_s1`: `SPEECH_CODEC_CAPTURE_CHANNEL_NUM` is defined later than the check that would set it.
- **`USB_ISO=1` is mandatory.** It adds `-DUSB_ISO` to `platform/hal/hal_usb.c` (only via `platform/hal/Makefile`). That sizes the RX FIFO for iso packets (411 words instead of 59, which was sized for 64 B bulk packets while the OUT endpoint sends 192 B) and sets the even/odd frame (`SETD0PID/SETD1PID` from `DSTS.SOFFN`) before every iso transfer. `ISO_INCOMP_IRQ` stays off either way, because `GLOBAL_OUT_NAK_WORKAROUND` is always defined. `common.mk` sets it only for `BT_USB_AUDIO_DUAL_MODE`, not for `BTUSB_AUDIO_MODE`. Without it the host opens the stream but the board receives **no** USB OUT packets (diag `recv: pkt=0`, silent playback) and IN runs at about half rate (~500 pkt/s, mic `send: Error` + `RESET CODEC`).
- `USB_AUDIO_APP=1` with `BTUSB_AUDIO_MODE=1` turns on `FLASH_API_SIMPLE` (`services/norflash_api/Makefile`). That leaves `_norflash_api_exec_flush_hook` unused, which `-Werror` rejects; the `USER_PROGRAM` block in `norflash_api.cpp` marks it `POSSIBLY_UNUSED`.

**Open items**
- Keys in USB mode: `app_usb_key()` in `apps.cpp`. A PWR **click** toggles ANC on/off (`USER_PROGRAM`). It goes through `anc_usb_app_key()`, then `anc_click_on_off()` in `tests/anc_usb/anc_usb_app.c`, whose click is changed from "next coef set" to on/off. Off means fade-out, then `anc_full_close()` after `ANC_SHUTDOWN_TIMEOUT_MS` (5 s). Still to do: VOL+/VOL- to HID volume, and ANC mode switching per spec.
- UAC2 hi-res is waiting on the BES lib, including 88.2k.
- Silent HP playback and the USB mic errors (`send: Error`, `RESET CODEC` every ~0.3 s) had one cause: `USB_ISO` was not set (see libusbdev pitfalls). Post-mortem and audio triage handbook: `../USB无声与录音error专项.md`. With `USB_ISO=1` the board was confirmed on 2026-12-16 as a USB sound card with working playback. Mic over USB was confirmed on 2026-12-16 (17:23 log, `REV_INFO=74aca39`): the mic stayed open for 40 min with 0 `RESET CODEC`. The few `send`/`capture`/`playback: Error` lines left all come within 50 ms of the host stopping playback (`itf=2 alt=0`, when it pauses or skips a track): stopping the DAC stream delays one capture DMA callback (4.8 ms instead of 2 ms), and the stream recovers by itself. What the mic actually records is still unchecked, because the dev board has no mic fitted. A `send: Error` with the same `wpos` every time does not mean the capture stopped: it repeats every 8 ms because IN ran at half rate and the 1536 B ring wraps once per 8 ms.
