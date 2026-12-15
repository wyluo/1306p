/***************************************************************************
 *
 * Copyright 2015-2023 BES.
 * All rights reserved. All unpublished rights reserved.
 *
 * No part of this work may be used or reproduced in any form or by any
 * means, or stored in a database or retrieval system, without prior written
 * permission of BES.
 *
 * Use of this work is governed by a license granted by BES.
 * This work contains confidential and proprietary information of
 * BES. which is protected by copyright, trade secret,
 * trademark and other intellectual property rights.
 *
 ****************************************************************************/
#include "asm_macros.h"

def_FuncExt  v3,  speech_dc_filter_create,                          0x00120ccc
def_FuncExt  v3,  speech_dc_filter_create_with_custom_allocator,    0x00120bd8
def_FuncExt  v3,  speech_dc_filter_destroy,                         0x00120dc4
def_FuncExt  v3,  speech_dc_filter_set_config,                      0x00120ddc
def_FuncExt  v3,  speech_dc_filter_ctl,                             0x00120e9c
def_FuncExt  v3,  speech_dc_filter_process,                         0x00121038
def_FuncExt  v3,  speech_dc_filter_process_int24,                   0x0012112c
def_FuncExt  v3,  speech_dc_filter_dump,                            0x00120ef8
def_FuncExt  v3,  speech_dc_filter_get_required_mips,               0x00120f18
def_FuncExt  v3,  eq_arm_init,                                      0x0012143c
def_FuncExt  v3,  eq_arm_init_with_custom_allocator,                0x001213d0
def_FuncExt  v3,  multi_eq_arm_init,                                0x0012145c
def_FuncExt  v3,  multi_eq_arm_init_with_custom_allocator,          0x0012136c
def_FuncExt  v3,  eq_arm_destroy,                                   0x00121134
def_FuncExt  v3,  eq_arm_set_config,                                0x00121174
def_FuncExt  v3,  eq_arm_process,                                   0x001214c0
def_FuncExt  v3,  eq_arm_process_int24,                             0x0012159c
def_FuncExt  v3,  eq_arm_process_float,                             0x0012166c
def_FuncExt  v3,  eq_arm_process2,                                  0x001216fc
def_FuncExt  v3,  eq_arm_process2_int24,                            0x00121804
def_FuncExt  v3,  eq_arm_process2_float,                            0x00121904
def_FuncExt  v3,  eq_arm_get_required_mips,                         0x00121a00
def_FuncExt  v3,  speech_ns2float_create,                           0x00121f38
def_FuncExt  v3,  speech_ns2float_create_with_custom_allocator,     0x00121d90
def_FuncExt  v3,  speech_ns2float_destroy,                          0x00121a54
def_FuncExt  v3,  speech_ns2float_set_config,                       0x00121ae8
def_FuncExt  v3,  speech_ns2float_process,                          0x00122ae8
def_FuncExt  v3,  speech_ns2float_process_int24,                    0x00123590
def_FuncExt  v3,  speech_ns2float_set_echo_state,                   0x00121f5c
def_FuncExt  v3,  speech_ns2float_set_echo_suppress,                0x00121f74
def_FuncExt  v3,  speech_ns2float_set_ringtone_mode,                0x00122010
def_FuncExt  v3,  speech_ns2float_set_external_vad,                 0x0012201c
def_FuncExt  v3,  speech_ns2float_get_required_mips,                0x00122030
def_FuncExt  v3,  lpc_plc_create,                                   0x00120004
def_FuncExt  v3,  lpc_plc_destroy,                                  0x0012007c
def_FuncExt  v3,  lpc_plc_save,                                     0x001200a8
def_FuncExt  v3,  lpc_plc_generate,                                 0x001200e8
def_FuncExt  v3,  speech_1mic_preaf_create,                         0x00120138
def_FuncExt  v3,  speech_1mic_preaf_destroy,                        0x001201cc
def_FuncExt  v3,  speech_1mic_preaf_process,                        0x001201f8
def_FuncExt  v3,  speech_1mic_preaf_reset_coef,                     0x0012028c
def_FuncExt  v3,  speech_1mic_preaf_set_config,                     0x0012012c
def_FuncExt  v3,  speech_2mic_preaf_create,                         0x00120348
def_FuncExt  v3,  speech_2mic_preaf_destroy,                        0x001203c4
def_FuncExt  v3,  speech_2mic_preaf_process,                        0x00120418
def_FuncExt  v3,  speech_2mic_preaf_reset_coef,                     0x00120520
def_FuncExt  v3,  speech_2mic_preaf_set_config,                     0x001202a0
def_FuncExt  v3,  speech_3mic_preaf_create,                         0x001205b0
def_FuncExt  v3,  speech_3mic_preaf_destroy,                        0x00120788
def_FuncExt  v3,  speech_3mic_preaf_process,                        0x0012080c
def_FuncExt  v3,  speech_3mic_preaf_set_config,                     0x00120534
def_FuncExt  v3,  speech_3mic_preaf_reset_coef,                     0x00120bb8
def_FuncExt  v3,  speech_3mic_preaf_set_wind_status,                0x00120bcc
def_FuncExt  v3,  speech_3mic_preaf_reset_config_with_mode,         0x00120548
def_FuncExt  v3,  anc_fir_lms_aec_init,                             0x00125838
def_FuncExt  v3,  anc_fir_lms_aec_destroy,                          0x001258b4
def_FuncExt  v3,  anc_fir_lms_aec_process_f32,                      0x00125904
def_FuncExt  v3,  speech_1mic_ns_create,                            0x0005b20c
def_FuncExt  v3,  speech_1mic_ns_destroy,                           0x0005b5d8
def_FuncExt  v3,  speech_1mic_ns_process,                           0x0005b658
def_FuncExt  v3,  speech_1mic_ns_set_af_state,                      0x0005bb38
def_FuncExt  v3,  speech_1mic_ns_set_config,                        0x0005bb40
def_FuncExt  v3,  speech_2mic_ns8_create,                           0x00059dd8
def_FuncExt  v3,  speech_2mic_ns8_destroy,                          0x0005a214
def_FuncExt  v3,  speech_2mic_ns8_process,                          0x0005b168
def_FuncExt  v3,  speech_2mic_ns8_get_required_mips,                0x0005b1f0
def_FuncExt  v3,  speech_2mic_ns8_get_delay,                        0x0005b1fc
def_FuncExt  v3,  speech_2mic_ns8_set_config,                       0x000599d0
def_FuncExt  v3,  speech_2mic_ns8_set_af_state,                     0x0005b204
def_FuncExt  v3,  speech_3mic_ns_create,                            0x00057660
def_FuncExt  v3,  speech_3mic_ns_process,                           0x00057f98
def_FuncExt  v3,  speech_3mic_ns_destroy,                           0x00057d50
def_FuncExt  v3,  speech_3mic_ns_set_config,                        0x00057004
def_FuncExt  v3,  speech_3mic_ns_reset_config_with_mode,            0x00057500
def_FuncExt  v1,  speech_3mic_ns_get_required_mips,                 0x000599a8
def_FuncExt  v3,  speech_3mic_ns_get_wind_state,                    0x000599b4
def_FuncExt  v3,  speech_3mic_ns_get_wind_status,                   0x000599bc
def_FuncExt  v3,  speech_3mic_ns_set_af_state,                      0x000599c8
def_FuncExt  v3,  speech_nn_ns_get_model_data_94l,                  0x0005d8d0
def_FuncExt  v3,  speech_nn_ns_get_model_data_95l_rom_v2,           0x0005d8c8
def_FuncExt  v3,  speech_nn_ns_get_model_data_95s,                  0x0005d8c0
def_FuncExt  v3,  speech_nn_ns_get_model_data_91s,                  0x0005d8b8
def_FuncExt  v3,  arm_fill_q15,                                     0x00063d4c
def_FuncExt  v3,  arm_fill_q31,                                     0x00063dac
def_FuncExt  v3,  arm_fill_f32,                                     0x00063d08
def_FuncExt  v3,  event_detection_create,                           0x00094a48
def_FuncExt  v3,  event_detection_process,                          0x00095700
def_FuncExt  v3,  event_detection_destroy,                          0x00094d78
def_FuncExt  v3,  event_detection_reset_controller,                 0x00095a10
def_FuncExt  v3,  event_detection_set_fir_flag,                     0x00095a24
def_FuncExt  v3,  event_detection_reset_fir_flag,                   0x00095a60
def_FuncExt  v3,  event_detection_set_anc_on_flag,                  0x00095a88
def_FuncExt  v3,  event_detection_set_ff_fir_enable,                0x00095abc
def_FuncExt  v3,  event_detection_reset,                            0x000949c0
def_FuncExt  v3,  event_detection_set_noise_status,                 0x00095ac0
def_FuncExt  v3,  anc_ff_fir_lms_register_set_fir_freq_handler,     0x00092c2c
def_FuncExt  v3,  anc_ff_fir_lms_register_set_anc_fir_cfg_handler,  0x00092c34
def_FuncExt  v3,  anc_ff_fir_lms_register_convergence_handler,      0x00092c3c
def_FuncExt  v3,  anc_ff_fir_lms_create,                            0x00092eb0
def_FuncExt  v3,  anc_ff_fir_lms_destroy,                           0x0009363c
def_FuncExt  v3,  anc_ff_fir_lms_reset,                             0x00092c44
def_FuncExt  v3,  anc_ff_fir_lms_process,                           0x000937ec
def_FuncExt  v3,  anc_ff_fir_lms_set_ff_fir_status,                 0x000947e0
def_FuncExt  v3,  anc_ff_fir_lms_sync_fir_flag,                     0x00094800
def_FuncExt  v3,  anc_ff_fir_lms_reset_ff_FIR,                      0x000947a0
def_FuncExt  v3,  anc_ff_fir_lms_set_virtual_filt,                  0x00094968
def_FuncExt  v3,  anc_ff_fir_lms_set_ff_fir_calib_gain,             0x000948a0
def_FuncExt  v3,  anc_ff_fir_lms_set_adc_gain,                      0x00094900
def_FuncExt  v3,  anc_ff_fir_lms_update_FB_gain,                    0x00092d40
