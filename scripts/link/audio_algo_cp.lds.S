/***************************************************************************
 *
 * Copyright 2015-2026 BES.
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
/*
 * Usage in the main linker script:
 *   #define AUDIO_ALGO_CP_LDS_TEXT
 *   #include "audio_algo_cp.lds.S"
 *   #undef AUDIO_ALGO_CP_LDS_TEXT
 *
 *   #define AUDIO_ALGO_CP_LDS_DATA
 *   #include "audio_algo_cp.lds.S"
 *   #undef AUDIO_ALGO_CP_LDS_DATA
 *
 * Fine-grained overrides:
 *   AUDIO_ALGO_CP_BASS_ENHANCER
 *   AUDIO_ALGO_CP_REVERB
 *   AUDIO_ALGO_CP_VIRTUAL_SURROUND
 *   AUDIO_ALGO_CP_DYNAMIC_BOOST
 *   AUDIO_ALGO_CP_DSP_ACCEL
 *   AUDIO_ALGO_CP_ADJ_EQ_REV
 *   AUDIO_ALGO_CP_DYNAMIC_EQ
 *   AUDIO_ALGO_CP_SW_IIR_EQ
 *   AUDIO_ALGO_CP_HW_FIR_EQ
 *   AUDIO_ALGO_CP_DRC
 *   AUDIO_ALGO_CP_LIMITER
 *   AUDIO_ALGO_CP_HW_IIR_EQ
 *   AUDIO_ALGO_CP_AUDIO_WAVER
 *   AUDIO_ALGO_CP_DOLBY
 *   AUDIO_ALGO_CP_DIRAC
 */

#if 1 // this algos run on cp
#define AUDIO_ALGO_CP_SW_GAIN
#define AUDIO_ALGO_CP_BASS_ENHANCER
#define AUDIO_ALGO_CP_REVERB
#define AUDIO_ALGO_CP_VIRTUAL_SURROUND
#define AUDIO_ALGO_CP_DYNAMIC_BOOST
#define AUDIO_ALGO_CP_DRC
#define AUDIO_ALGO_CP_LIMITER
#endif

#if 0 // this algos do not run on cp
#define AUDIO_ALGO_CP_SW_IIR_EQ
#define AUDIO_ALGO_CP_DSP_ACCEL
#define AUDIO_ALGO_CP_ADJ_EQ_REV
#define AUDIO_ALGO_CP_DYNAMIC_EQ
#endif

#if defined(AUDIO_ALGO_CP_BASS_ENHANCER) || \
    defined(AUDIO_ALGO_CP_SW_GAIN) || \
    defined(AUDIO_ALGO_CP_REVERB) || \
    defined(AUDIO_ALGO_CP_VIRTUAL_SURROUND) || \
    defined(AUDIO_ALGO_CP_DYNAMIC_BOOST) || \
    defined(AUDIO_ALGO_CP_DSP_ACCEL) || \
    defined(AUDIO_ALGO_CP_ADJ_EQ_REV) || \
    defined(AUDIO_ALGO_CP_DYNAMIC_EQ) || \
    defined(AUDIO_ALGO_CP_SW_IIR_EQ) || \
    defined(AUDIO_ALGO_CP_HW_FIR_EQ) || \
    defined(AUDIO_ALGO_CP_DRC) || \
    defined(AUDIO_ALGO_CP_LIMITER) || \
    defined(AUDIO_ALGO_CP_HW_IIR_EQ) || \
    defined(AUDIO_ALGO_CP_AUDIO_WAVER) || \
    defined(AUDIO_ALGO_CP_DOLBY) || \
    defined(AUDIO_ALGO_CP_DIRAC)
#define AUDIO_ALGO_CP_ANY
#endif

#if defined(AUDIO_ALGO_CP_LDS_TEXT)

#ifdef AUDIO_ALGO_CP_ANY
		*:audio_process_cp.o(.text*)
		*:audio_process.o(.text*)
		*:scale_int24.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_SW_GAIN
		*:af_stream_sw_gain.o(.text*)
		*:audio_ramp.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_BASS_ENHANCER
		*:bass_enhancer.o(.text*)
		*:xover_design.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_REVERB
		*:reverb.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_VIRTUAL_SURROUND
		*:stereo_surround.o(.text*)
		*:stereo_surround_cp.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DYNAMIC_BOOST
		*:dynamic_boost.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DSP_ACCEL
		*:app_mcpp*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_ADJ_EQ_REV
		*:adj_eq_rev*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DYNAMIC_EQ
		*:dynamic_eq.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_SW_IIR_EQ
		*:iir_process.o(.text*)
		*:speech_arm_eq.o(.text*)
		*:exp_func_tables.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_HW_FIR_EQ
		*:fir_process.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DRC
		*:drc.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_LIMITER
		*:limiter.o(.text*)
		*:floatlimiter.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_HW_IIR_EQ
		*:hw_iir*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_AUDIO_WAVER
		*:awe*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DOLBY
		*:thirdparty_audio_algo*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_DIRAC
		*:dirac*.o(.text*)
#endif

#ifdef AUDIO_ALGO_CP_ANY
		*:_aeabi_ldivmod.o(.text*)
		*:_udivmoddi4.o(.text*)
#endif

#endif

#if defined(AUDIO_ALGO_CP_LDS_DATA)

#ifdef AUDIO_ALGO_CP_ANY
		*:audio_process_cp.o(.data* .rodata*)
		*:audio_process.o(.data* .rodata*)
		*:scale_int24.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_SW_GAIN
		*:af_stream_sw_gain.o(.data* .rodata*)
		*:audio_ramp.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_BASS_ENHANCER
		*:bass_enhancer.o(.data* .rodata*)
		*:xover_design.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_REVERB
		*:reverb.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_VIRTUAL_SURROUND
		*:stereo_surround.o(.data* .rodata*)
		*:stereo_surround_cp.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DYNAMIC_BOOST
		*:dynamic_boost.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DSP_ACCEL
		*:app_mcpp*.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_ADJ_EQ_REV
		*:adj_eq_rev*.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DYNAMIC_EQ
		*:dynamic_eq.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_SW_IIR_EQ
		*:iir_process.o(.data* .rodata*)
		*:speech_arm_eq.o(.data* .rodata*)
		*:exp_func_tables.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_HW_FIR_EQ
		*:fir_process.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DRC
		*:drc.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_LIMITER
		*:limiter.o(.data* .rodata*)
		*:floatlimiter.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_HW_IIR_EQ
		*:hw_iir*.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_AUDIO_WAVER
		*:awe*.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DOLBY
		*:thirdparty_audio_algo*.o(.data* .rodata*)
#endif

#ifdef AUDIO_ALGO_CP_DIRAC
		*:dirac*.o(.data* .rodata*)
#endif

#endif
