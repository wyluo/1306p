# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

BES (Bestechnic) Bluetooth earbud SDK (`cust/ep_comm_sdk_v3.0`; sub-repo commits are listed in `commit_note.txt`). One tree covers several chips (best1306p/1502x/1502p/1503/1503p/1307p/1307ph/1505). **The product target is best1503**, built with `build_best1503.sh` (renamed locally from `build_best1306p.sh`). Read `config/best1503/` and `*/best1503/` driver dirs, not the other chips'.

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
- 只对 `T=best1503` 生效：`prod_test/ota_copy` 等其他 target 不读这个 target.mk，宏未定义。共享代码若也被这些 target 编译，包起来的改动在那边不会生效。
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
