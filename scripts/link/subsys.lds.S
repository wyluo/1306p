/***************************************************************************
 *
 * Copyright 2015-2020 BES.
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

#include "plat_addr_map.h"

#if defined(SEPARATE_RAM_RAMX) && !defined(SUBSYS_IMAGE_SEGMENT)
#define SUBSYS_IMAGE_SEGMENT
#endif
#if (defined (__ARM_FEATURE_MVE) && (__ARM_FEATURE_MVE > 0U))
#if (defined(MAIN_RAM_USE_TCM) || defined(RAM_NC_BASE)) && !defined(SUBSYS_IMAGE_SEGMENT)
#define SUBSYS_IMAGE_SEGMENT
#endif
#endif

#if defined(__NuttX__)
#include "nuttx/config.h"
#define NUTTX_HEAP_SECTION_SIZE		0x10000
#define HEAP_SECTION_SIZE			0x10
#define STACK_SECTION_SIZE			CONFIG_IDLETHREAD_STACKSIZE
#else
#ifdef NOSTD
#define HEAP_SECTION_SIZE			0x400
#else
#define HEAP_SECTION_SIZE			0x2000
#endif
#define STACK_SECTION_SIZE			0x1100
#endif

#if defined(RAMRET_SIZE) && (RAMRET_SIZE > 0)
#define RAM_DATA_BASE				RAMRET_BASE
#define RAM_DATA_SIZE				RAMRET_SIZE
#define RAMX_CODE_BASE				RAMXRET_BASE
#define RAMX_CODE_SIZE				RAMXRET_SIZE
#else
#define RAM_DATA_BASE				RAM_BASE
#define RAM_DATA_SIZE				RAM_SIZE
#define RAMX_CODE_BASE				RAMX_BASE
#define RAMX_CODE_SIZE				RAMX_SIZE
#endif

#ifdef RAM_REGION_OFFSET
#define RAM_REGION_BASE				(RAM_DATA_BASE + RAM_REGION_OFFSET)
#else
#define RAM_REGION_BASE				RAM_DATA_BASE
#endif
#ifndef RAM_REGION_SIZE
#define RAM_REGION_SIZE				(RAM_DATA_BASE + RAM_DATA_SIZE - RAM_REGION_BASE)
#endif

#ifdef RAMX_REGION_OFFSET
#define RAMX_REGION_BASE			(RAMX_CODE_BASE + RAMX_REGION_OFFSET)
#else
#define RAMX_REGION_BASE			RAMX_CODE_BASE
#endif
#ifndef RAMX_REGION_SIZE
#define RAMX_REGION_SIZE			(RAMX_CODE_BASE + RAMX_CODE_SIZE - RAMX_REGION_BASE)
#endif

#ifndef CP_STACK_SECTION_SIZE
#define CP_STACK_SECTION_SIZE		0x1000
#endif

#ifndef FLASH_BASE
/* Set a fake flash address as the load address */
#define FLASH_BASE					0xF0000000
#define FLASHX_BASE					FLASH_BASE
#define FLASH_NC_BASE				FLASH_BASE
#endif
#ifndef FLASH_SIZE
#define FLASH_SIZE					0x10000000
#endif

#if !defined(OTA_BOOT_SIZE) && defined(OTA_CODE_OFFSET)
#define FLASH_REGION_BASE			(FLASH_BASE + OTA_CODE_OFFSET)
#elif defined(OTA_BOOT_OFFSET)
#define FLASH_REGION_BASE			(FLASH_BASE + OTA_BOOT_OFFSET)
#else
#define FLASH_REGION_BASE			(FLASH_BASE)
#endif

#ifndef FLASH_REGION_SIZE
#define FLASH_REGION_SIZE			(FLASH_SIZE - (FLASH_REGION_BASE - FLASH_BASE))
#endif

#define FLASH_NC_REGION_BASE		FLASH_C_TO_NC(FLASH_REGION_BASE)
#define FLASHX_REGION_BASE			FLASH_TO_FLASHX(FLASH_REGION_BASE)

#define LOAD_REGION					FLASH

#ifdef RAM_NC_BASE
#define REGION_VECTOR				RAM_NC
#else
#define REGION_VECTOR				RAM
#endif

#ifndef MAIN_RAM_USE_TCM
#ifndef NO_OVERLAY
#error "Overlay is NOT supported unless MAIN_RAM_USE_TCM defined"
#endif
#if !(defined(RAMX_BASE) && (RAMX_BASE != RAM_BASE))
#define RAMX						RAM
#endif
#endif // !MAIN_RAM_USE_TCM

#if (FLASH_BASE == FLASHX_BASE)
#define FLASHX						FLASH
#endif
#if (FLASH_BASE == FLASH_NC_BASE)
#define FLASH_NC					FLASH
#endif

/* Linker script to configure memory regions. */
MEMORY
{
	RAM			(rwx)	: ORIGIN = RAM_REGION_BASE,			LENGTH = RAM_REGION_SIZE
#if defined(RAMX_BASE) && (RAMX_BASE != RAM_BASE)
	RAMX		(rx)	: ORIGIN = RAMX_REGION_BASE,		LENGTH = RAMX_REGION_SIZE
#endif
#ifdef RAM_NC_BASE
	RAM_NC		(rw)	: ORIGIN = RAM_NC_BASE,				LENGTH = RAM_NC_SIZE
#endif
#if (FLASH_BASE == FLASHX_BASE)
	FLASH 		(rx)	: ORIGIN = FLASH_REGION_BASE,		LENGTH = FLASH_REGION_SIZE
#else
	FLASH 		(r)		: ORIGIN = FLASH_REGION_BASE,		LENGTH = FLASH_REGION_SIZE
	FLASHX		(rx)	: ORIGIN = FLASHX_REGION_BASE,		LENGTH = FLASH_REGION_SIZE
#endif
#if (FLASH_BASE != FLASH_NC_BASE)
	FLASH_NC	(r)		: ORIGIN = FLASH_NC_REGION_BASE,	LENGTH = FLASH_REGION_SIZE
#endif
#if defined(CP_IN_SAME_EE) && (RAMCP_SIZE > 0)
	RAMCP		(rwx)	: ORIGIN = RAMCP_BASE,				LENGTH = RAMCP_SIZE
	RAMCPX		(rwx)	: ORIGIN = RAMCPX_BASE,				LENGTH = RAMCPX_SIZE
#endif
#if defined(RAM_BUFFER_SIZE) && (RAM_BUFFER_SIZE > 0)
	BUFFER		(rw)	: ORIGIN = RAM_BUFFER_BASE,			LENGTH = RAM_BUFFER_SIZE
#endif
}

/* Library configurations */
#ifndef __NuttX__
GROUP(libgcc.a)
#endif

/* Linker script to place sections and symbol values. Should be used together
 * with other linker script that defines memory regions ROM and RAM.
 * It references following symbols, which must be defined in code:
 *   Reset_Handler : Entry of reset handler
 *
 * It defines following symbols, which code can use without definition:
 *   __exidx_start
 *   __exidx_end
 *   __etext
 *   __data_start__
 *   __data_end__
 *   __bss_start__
 *   __bss_end__
 *   __end__
 *   end
 *   __HeapLimit
 *   __StackLimit
 *   __StackTop
 *   __stack
 *   __free_ram
 *   __buffer_start__
 *   __buffer_end__
 *   __overlay_text_exec_start__
 *   __overlay_data_start__
 */
ENTRY(Reset_Handler)

SECTIONS
{
	.boot_struct (ORIGIN(FLASH)) :
	{
		__flash_start = .;
		KEEP(*(.boot_struct))
		KEEP(*(.img_desc_subsys))
		__segment_table_size = ABSOLUTE(__segment_table_end - __segment_table_start);
		LONG(ABSOLUTE(__segment_table_size));
		__segment_table_start = .;
		KEEP(*(.subsys_segment))
		__segment_table_end = .;

		/*segments defination...*/
#ifdef SUBSYS_IMAGE_SEGMENT
		__code_seg_map_start = .;
		__code_seg_map_offset = ABSOLUTE(. - __flash_start);
		KEEP(*(.code_seg_map))
		__code_seg_map_end = .;
		__code_seg_map_size = ABSOLUTE(__code_seg_map_end - __code_seg_map_start);
#endif

#ifndef NO_OVERLAY
		__code_overlay_map_start = .;
		__code_overlay_map_offset = ABSOLUTE(. - __flash_start);
		KEEP(*(.code_overlay_map))
		__code_overlay_map_end = .;
#endif

		. = ALIGN(4);
	} > FLASH

	__code_start__ = LOADADDR(.boot_struct) + SIZEOF(.boot_struct);
	__code_start_offset = __code_start__ - __flash_start;

	.vector_table (ORIGIN(REGION_VECTOR)) (NOLOAD) :
	{
		KEEP(*(.vector_table))
		. = VECTOR_SECTION_SIZE;
		. = ALIGN(4);
		__vector_table_end__ = .;
	} > REGION_VECTOR

#ifdef RAM_NC_BASE
	__sram_nc_data_start_flash__ = __code_start__;
	__sram_nc_data_start_load_offset__ = __sram_nc_data_start_flash__ - __flash_start;

	.sram_nc_data : AT (__sram_nc_data_start_flash__)
	{
		__sram_nc_data_start__ = .;
		*(.sram_nc_rodata*)
		. = ALIGN(4);
		*(.sram_nc_data*)
		__sram_nc_data_end__ = .;
	} > RAM_NC

	__sram_nc_data_end_flash__ = __sram_nc_data_start_flash__ + SIZEOF(.sram_nc_data);
	__sram_nc_data_size__ = SIZEOF(.sram_nc_data);

	.sram_nc_bss (NOLOAD) : AT (ADDR(.sram_nc_bss))
	{
		__sram_nc_bss_start__ = .;
		*(.sram_nc_bss*)
		*(.sync_flags_sram*)
		. = ALIGN(4);
		__sram_nc_bss_end__ = .;
	} > RAM_NC

	__ram_nc_top = ORIGIN(RAM_NC) + LENGTH(RAM_NC);
	__free_ram_nc = __ram_nc_top - __sram_nc_bss_end__;
#else /* !RAM_NC_BASE */
	__sram_nc_data_end_flash__ = __code_start__;
#endif /* !RAM_NC_BASE */

#if defined(CP_IN_SAME_EE) && (RAMCP_SIZE > 0)
	/* Flash load address. Suffix "_real__" avoids clashing with the RAM
	   staging symbol __cp_text_sram_start_flash__ (see .cp_ram_load_section),
	   which shares the base name and is the source of the 2nd-stage copy. */
	__cp_text_sram_start_flash_real__ = __sram_nc_data_end_flash__;
	__cp_text_start_load_offset__ = __cp_text_sram_start_flash_real__ - __flash_start;

	.cp_text_sram (ORIGIN(RAMCPX)) : AT (__cp_text_sram_start_flash_real__)
	{
		__cp_text_sram_exec_start__ = .;
		*(.cp_text_sram*)
		*:cp_queue.o(.text*)
		. = ALIGN(4);
		__cp_text_sram_exec_end__ = .;
	} > RAMCPX

	__cp_text_sram_start = RAMX_TO_RAM(__cp_text_sram_exec_start__);
	__cp_text_sram_end = RAMX_TO_RAM(__cp_text_sram_exec_end__);

	__cp_text_size__ = SIZEOF(.cp_text_sram);

	.vector_table_cp (ORIGIN(RAMCP)) (NOLOAD) :
	{
		KEEP(*(.vector_table_cp))
		. = VECTOR_SECTION_SIZE;
		. = ALIGN(4);
	} > RAMCP

	__cp_data_sram_start_flash_real__ = __cp_text_sram_start_flash_real__ + SIZEOF(.cp_text_sram);
	__cp_data_start_load_offset__ = __cp_data_sram_start_flash_real__ - __flash_start;

	.cp_data_sram (.) : AT (__cp_data_sram_start_flash_real__)
	{
		__cp_data_sram_start = .;
		*(.cp_data*)
		*:cp_queue.o(.data* .rodata*)
		. = ALIGN(4);
		__cp_data_sram_end = .;
	} > RAMCP

	__cp_sram_end_flash_real__ = __cp_data_sram_start_flash_real__ + SIZEOF(.cp_data_sram);
	__cp_data_size__ = SIZEOF(.cp_data_sram);

#ifdef CP_ALWAYS_ON_DATA
	__cp_always_on_data_sram_start_flash__ = __cp_sram_end_flash_real__;
	__cp_always_on_data_start_load_offset__ = __cp_always_on_data_sram_start_flash__ - __flash_start;

	.cp_always_on_data_sram (.) : AT (__cp_always_on_data_sram_start_flash__)
	{
		__cp_always_on_data_sram_start = .;
		*(.cp_always_on_data*)
		. = ALIGN(4);
		__cp_always_on_data_sram_end = .;
	} > RAMCP

	__cp_always_on_sram_end_flash__ = __cp_always_on_data_sram_start_flash__ + SIZEOF(.cp_always_on_data_sram);
	__cp_always_on_data_size__ = SIZEOF(.cp_always_on_data_sram);
#else
	__cp_always_on_sram_end_flash__ = __cp_sram_end_flash_real__;
#endif

	.cp_bss_sram (.) (NOLOAD) : AT (ADDR(.cp_bss_sram))
	{
		__cp_bss_sram_start = .;
		*(.cp_bss*)
		. = ALIGN(4);
		__cp_bss_sram_end = .;

#ifdef CP_ALWAYS_ON_DATA
		__cp_always_on_bss_sram_start = .;
		*(.cp_always_on_bss*)
		. = ALIGN(4);
		__cp_always_on_bss_sram_end = .;
#endif
	} > RAMCP

	.cp_ramx_last_dummy (NOLOAD) : AT (ADDR(.cp_ramx_last_dummy))
	{
		__cp_ramx_last_dummy_start = .;
	} > RAMCPX

	.cp_ram_last_dummy (NOLOAD) : AT (ADDR(.cp_ram_last_dummy))
	{
		. = ALIGN(8);
		__cp_ram_last_dummy_start = .;
	} > RAMCP

	__cp_stack_top = ORIGIN(RAMCP) + LENGTH(RAMCP);
	__cp_stack_limit = __cp_stack_top - CP_STACK_SECTION_SIZE;

	/* LD v2.24 (GCC 4.9) cannot handle address conversion correctly if involving immediate value.
	   E.g., <absolute_addr> + <immediate_val> + <relative_addr> */
	__free_ramcpx = ORIGIN(RAMCPX) + LENGTH(RAMCPX) - ABSOLUTE(__cp_ramx_last_dummy_start);
	ASSERT(__cp_stack_limit >= __cp_ram_last_dummy_start, "region RAMCP overflowed with stack")
	__free_ramcp = __cp_stack_limit - __cp_ram_last_dummy_start;

#ifdef MEM_POOL_IN_CP_RAM
	__cp_mem_pool_start__ = __cp_ram_last_dummy_start;
	__cp_mem_pool_end__ = __cp_ram_last_dummy_start;
	__mem_pool_start__ = __cp_ram_last_dummy_start;
	__mem_pool_end__ = __cp_stack_limit;
#else
	__cp_mem_pool_start__ = __cp_ram_last_dummy_start;
	__cp_mem_pool_end__ = __cp_stack_limit;
#endif
#else
	__cp_always_on_sram_end_flash__ = __sram_nc_data_end_flash__;
#endif

#if defined(SEPARATE_RAM_RAMX) || defined(MAIN_RAM_USE_TCM)
	__sram_text_start__ = ALIGN(ORIGIN(RAMX), 32);
#else
#ifdef RAM_NC_BASE
	.dummy_sram_text_start (NOLOAD) :
	{
		. = 32;
	} > RAMX
	__sram_text_start__ = ALIGN(., 32);
#else
	__sram_text_start__ = ALIGN(RAM_TO_RAMX(__vector_table_end__), 32);
#endif
#endif
	__sram_text_data_start__ = RAMX_TO_RAM(__sram_text_start__);
	__sram_text_start_load__ = __cp_always_on_sram_end_flash__;
	__sram_text_start_load_offset__ = __sram_text_start_load__ - __flash_start;

	.sram_text (__sram_text_start__) : AT (__sram_text_start_load__)
	{
		_stext = .;
		*(.reset_handler_subsys)
#ifdef NO_OVERLAY
		*(.text*)
#endif
		*(.boot_text_sram*)
		*(.boot_text_flash*)
		*(.sram_text*)
		*(.fast_text_sram*)
		*(.flash_text*)

#ifndef NOSTD
		KEEP(*(.init))
		KEEP(*(.fini))

		/* .ctors */
		*crtbegin.o(.ctors)
		*crtbegin?.o(.ctors)
		*(EXCLUDE_FILE(*crtend?.o *crtend.o) .ctors)
		*(SORT(.ctors.*))
		*(.ctors)

		/* .dtors */
		*crtbegin.o(.dtors)
		*crtbegin?.o(.dtors)
		*(EXCLUDE_FILE(*crtend?.o *crtend.o) .dtors)
		*(SORT(.dtors.*))
		*(.dtors)
#endif
		. = ALIGN(4);
	} > RAMX

	.sram_end (.) : AT (LOADADDR(.sram_text) + SIZEOF(.sram_text))
	{
		. = ALIGN(32);
		__sram_text_end__ = .;
	} > RAMX

	__sram_text_seg_size__ = __sram_text_end__ - __sram_text_start__;

#ifdef NO_OVERLAY

	__text_start__ = __sram_text_end__;
	__text_load_start__ = LOADADDR(.sram_end) + SIZEOF(.sram_end);

#else

	__overlay_text_start__ = RAMX_TO_RAM(.);
	__overlay_text_exec_start__ = .;
	__overlay_load_text_start__ = LOADADDR(.sram_text) + SIZEOF(.sram_text);

	OVERLAY (__overlay_text_exec_start__) : NOCROSSREFS AT (__overlay_load_text_start__)
	{
		.overlay_text0
		{
			LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE)
			*:a2dp_decoder_cc_sbc.o(.text*)
			*:sbc.o(.text*.sbc_is_stream_info_valid)
			*:sbc.o(.text*.sbc_frame_length_get)
			*:sbc.o(.text*.sbc_4bit_crc_calc)
			*:sbc.o(.text*.sbc_bits_for_mono_alloc)
			*:sbc.o(.text*.sbc_bits_for_stereo_alloc)
			*:sbc.o(.text*.sbc_header_process)
			*:sbc.o(.text*.sbc_factors_process)
			*:sbc.o(.text*.sbc_sample_extract)
			*:sbc.o(.text*.sbc_sbsamples_make)
			*:sbc.o(.text*.sbc_joint_process)
			*:sbc.o(.text*.sbc_4band_synth_filter)
			*:sbc.o(.text*.sbc_8band_synth_filter)
			*:sbc.o(.text*.sbc_decoder_state_reset)
			*:sbc.o(.text*.sbc_frame_mute)
			*:sbc.o(.text*.sbc_frames_decode)
			*:sbc.o(.text*.sbc_frames_decode_do)
			*:sbc.o(.text*.sbc_frames_decode_select_channel)
			*:sbc.o(.text*.sbc_frames_decode)
			*:sbc.o(.text*.sbc_samples_quant)
			*:sbc.o(.text*.sbc_decoder_init)
			*:sbc.o(.text*.sbc_encoder_init)
			*:sbc.o(.text*.sbc_frames_encode)
#endif
			*(.overlay_text0)
			. = ALIGN(4);
		}
		.overlay_text1
		{
			LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE) && defined(A2DP_AAC_ON)
			*:a2dp_decoder_cc_aac.o(.text*)
			*:block.o(.text*.*CBlock_GetEscape*)
			*:tpdec_lib.o(.text*.*transportDec_GetBitstream*)
			*:tpdec_lib.o(.text*.*transportDec_GetAuBitsRemaining*)
			*:tpdec_latm.o(.text*.*CLatmDemux_GetValue*)
			*:tpdec_latm.o(.text*.*CLatmDemux_Read*)
			*:tpdec_lib.o(.text*.*transportDec_FillData*)
			*:tpdec_lib.o(.text*.*transportDec_ReadAccessUnit*)
			*:tpdec_lib.o(.text*.*transportDec_readHeader*)
			*:block.o(.text*.*ApplyTools*)
			*:aacdec_pns.o(.text*.*CPns_Apply*)
			*:aacdec_tns.o(.text*.*CTns_Apply*)
			*:aacdec_tns.o(.text*.*CTns_Reset*)
			*:aacdec_pns.o(.text*.*CPns_ResetData*)
			*:pulsedata.o(.text*.*CPulseData_Read*)
#if !defined(AAC_TEXT_PARTIAL_IN_FLASH)
			*:channel.o(.text*.*CChannelElement_Read*)
			*:tpdec_asc.o(.text*.*CProgramConfig_Reset*)
			*:tpdec_lib.o(.text*.*transportDec_CrcCheck*)
			*:block.o(.text*.*CBlock_FrequencyToTime*)
			*:block.o(.text*.*CBlock_ReadSectionData*)
			*:channel.o(.text*.*CChannelElement_Decode*)
			*:tpdec_lib.o(.text*.*transportDec_CrcEndReg*)
			*:aacdecoder.o(.text*.*CAacDecoder_DecodeFrame*)
			*:aac_mdct.o(.text*)
#endif

#if !defined(__SBC_FUNC_IN_ROM_VBEST2000__) && !defined(AAC_TEXT_PARTIAL_IN_FLASH)
			*:block.o(.text*.*CBlock_ReadSpectralData*)
			*:block.o(.text*.*CBlock_ScaleSpectralData*)
			*:aacdec_tns.o(.text*.*CTns_ReadDataPresentFlag*)
			*:tpdec_lib.o(.text*.*transportDec_CrcStartReg*)
			*:block.o(.text*.*CBlock_ReadScaleFactorData*)
			*:tpdec_lib.o(.text*.*transportDec_EndAccessUnit*)
			*:tpdec_latm.o(.text*.*CLatmDemux_GetNrOfSubFrames*)
			*:tpdec_lib.o(.text*.*transportDec_GetAuBitsTotal*)
			*:tpdec_asc.o(.text*.*CProgramConfig_LookupElement*)
			*:tpdec_latm.o(.text*.*CLatmDemux_GetFrameLengthInBits*)
			*:tpdec_latm.o(.text*.*CLatmDemux_ReadPayloadLengthInfo*)
			*:block.o(.text*.*CBlock_InverseQuantizeSpectralData*)
			*:channelinfo.o(.text*.*IcsRead*)
			*:aacdec_tns.o(.text*.*CTns_Read*)
			*:tpdec_lib.o(.text*.*transportDec_AdjustEndOfAccessUnit*)
			*:pulsedata.o(.text*.*CPulseData_Apply*)
			*:tpdec_asc.o(.text*.*AudioSpecificConfig_Init*)
			*:tpdec_asc.o(.text*.*AudioSpecificConfig_Parse*)
			*:tpdec_latm.o(.text*.*CLatmDemux_ReadStreamMuxConfig*)
			*:tpdec_asc.o(.text*.*getSampleRate*)
			*:tpdec_asc.o(.text*.*getAOT*)
			*:aacdecoder.o(.text*.*CAacDecoder_Init*)
			*:tpdec_asc.o(.text*.*CProgramConfig_Init*)
			*:aacdecoder_lib.o(.text*.*aacDecoder_ConfigCallback*)
			*:aacdecoder.o(.text*.*CAacDecoder_ExtPayloadParse*)
			*:stereo.o(.text*.*CJointStereo_Read*)
#endif
			*:aac_com.o(.text*)
			*:aac_enc.o(.text*)
			*:aac_dec.o(.text*)
#endif
			*(.overlay_text1)
			. = ALIGN(4);
		}
		.overlay_text2
		{
			LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE) && defined(A2DP_SCALABLE_ON)
			*:rc_decode.o(.text*)
			*:audio_int32.o(.text*)
			*:ssc_ifft.o(.text*)
			*:vector_quant.o(.text*)
			*:ssc_quant.o(.text*)
			*:ssc_pulsealloc.o(.text*)
			*:audio.o(.text*)
			*:set_sbm.o(.text*)
			*:rc_code.o(.text*)
			*:SBM_pitchBased.o(.text*)
			*:ssc_imdct.o(.text*)
			*:audio_decoder.o(.text*)
			*:SoundBooster_DRC_classic.o(.text*)
			*:ssc_cwrs.o(.text*)
			*:ssc_mode.o(.text*)
			*:ssc_math.o(.text*)
			*:ssc_lap.o(.text*)
			*:SeamlessBufferManagement.o(.text*)
			*:a2dp_decoder_cc_scalable.o(.text*)
#endif
			*(.overlay_text2)
			. = ALIGN(4);
		}
		.overlay_text3
		{
			LONG(0);
			*(.overlay_text3)
			. = ALIGN(4);
		}
		.overlay_text4
		{
			LONG(0);
			*(.overlay_text4)
			. = ALIGN(4);
		}
		.overlay_text5
		{
			LONG(0);
			*(.overlay_text5)
			. = ALIGN(4);
		}
		.overlay_text6
		{
			LONG(0);
			*(.overlay_text6)
			. = ALIGN(4);
		}
		.overlay_text7
		{
			LONG(0);
			*(.overlay_text7)
			. = ALIGN(4);
		}
		.overlay_text8
		{
			LONG(0);
			*(.overlay_text8)
			. = ALIGN(4);
		}
		.overlay_text9
		{
			LONG(0);
			*(.overlay_text9)
			. = ALIGN(4);
		}
		.overlay_text10
		{
			LONG(0);
			*(.overlay_text10)
			. = ALIGN(4);
		}
		.overlay_text11
		{
			LONG(0);
			*(.overlay_text11)
			. = ALIGN(4);
		}
		.overlay_text_last
		{
			LONG(0);
			. = ALIGN(4);
		}
	} > RAMX

	__overlay_text0_load_offset__ = __load_start_overlay_text0 - __flash_start;
	__overlay_text1_load_offset__ = __load_start_overlay_text1 - __flash_start;
	__overlay_text2_load_offset__ = __load_start_overlay_text2 - __flash_start;
	__overlay_text3_load_offset__ = __load_start_overlay_text3 - __flash_start;
	__overlay_text4_load_offset__ = __load_start_overlay_text4 - __flash_start;
	__overlay_text5_load_offset__ = __load_start_overlay_text5 - __flash_start;
	__overlay_text6_load_offset__ = __load_start_overlay_text6 - __flash_start;
	__overlay_text7_load_offset__ = __load_start_overlay_text7 - __flash_start;

	__overlay_text0_size__ = __load_stop_overlay_text0 - __load_start_overlay_text0;
	__overlay_text1_size__ = __load_stop_overlay_text1 - __load_start_overlay_text1;
	__overlay_text2_size__ = __load_stop_overlay_text2 - __load_start_overlay_text2;
	__overlay_text3_size__ = __load_stop_overlay_text3 - __load_start_overlay_text3;
	__overlay_text4_size__ = __load_stop_overlay_text4 - __load_start_overlay_text4;
	__overlay_text5_size__ = __load_stop_overlay_text5 - __load_start_overlay_text5;
	__overlay_text6_size__ = __load_stop_overlay_text6 - __load_start_overlay_text6;
	__overlay_text7_size__ = __load_stop_overlay_text7 - __load_start_overlay_text7;

	.dummy_overlay_text_end (.) (NOLOAD) : AT (ADDR(.dummy_overlay_text_end))
	{
		__overlay_text_exec_end__ = .;
	} > RAMX

	__overlay_text_end__ = RAMX_TO_RAM(__overlay_text_exec_end__);
	__text_start__ = ALIGN(., 32);
	__text_load_start__ = __load_stop_overlay_text_last;

#endif /* !NO_OVERLAY */

	__text_data_start__ = RAMX_TO_RAM(__text_start__);
	__text_start_load_offset__ = __text_load_start__ -  __flash_start;

	.text (__text_start__) : AT (__text_load_start__)
	{
#ifndef NO_OVERLAY
		*(.text*)
#endif
	} > RAMX

	.ARM.extab (.) : AT (LOADADDR(.text) + SIZEOF(.text))
	{
		*(.ARM.extab* .gnu.linkonce.armextab.*)
	} > RAMX

	/* .ARM.exidx contains R_ARM_PREL31 (+-0x40000000) offset to functions, which means
	 * the session location cannot be too far away from the function addresses */
	.ARM.exidx (.) : AT (LOADADDR(.ARM.extab) + SIZEOF(.ARM.extab))
	{
		__exidx_start = .;
		*(.ARM.exidx* .gnu.linkonce.armexidx.*)
		__exidx_end = .;
	} > RAMX

	.ramx_end (.) : AT (LOADADDR(.ARM.exidx) + SIZEOF(.ARM.exidx))
	{
		. = ALIGN(32);
		__ramx_end = .;
	} > RAMX

	/* For MPU config */
	__fast_sram_text_exec_start__ = __text_start__;
	__fast_sram_text_exec_end__ = __ramx_end;

#if defined(SEPARATE_RAM_RAMX) || defined(MAIN_RAM_USE_TCM)
	__text_seg_size__ = __ramx_end - __text_start__;
	__sram_rodata_start__ = ALIGN(__vector_table_end__, 32);
	__sram_rodata_start_load_offset__ = __sram_rodata_start_load__ - __flash_start;
#else
	__sram_rodata_start__ = RAMX_TO_RAM(.);
#endif
	__sram_rodata_start_load__ = LOADADDR(.ramx_end) + SIZEOF(.ramx_end);

#if defined(SUBSYS_IMAGE_SEGMENT)
	__text_seg_size__ = __ramx_end - __text_start__;
	__sram_rodata_start_load_offset__ = __sram_rodata_start_load__ - __flash_start;
#endif
	.sram_rodata (__sram_rodata_start__) : AT (__sram_rodata_start_load__)
	{
		*(.boot_rodata_sram*)
		*(.sram_rodata*)
		*(.boot_rodata_flash*)
		*(.flash_rodata*)
		*(.rodata*)

		. = ALIGN(4);

#ifndef NOSTD
		KEEP(*(.eh_frame*))
#endif
		*(.note.gnu.build-id)
		. = ALIGN(32);
	} > RAM

	__etext = .;
	_etext = .;

	.sram_data (.) : AT (LOADADDR(.sram_rodata) + SIZEOF(.sram_rodata))
	{
		__sram_data_start__ = .;
		_sdata = .;
#ifdef NO_OVERLAY
		*(.data*)
#endif
		*(.boot_data*)
		*(.sram_data*)
		. = ALIGN(4);

#ifndef NOSTD
		*(vtable)

		. = ALIGN(4);
		/* preinit data */
		_sinit = ABSOLUTE(.);
		PROVIDE_HIDDEN (__preinit_array_start = .);
		KEEP(*(.preinit_array))
		PROVIDE_HIDDEN (__preinit_array_end = .);

		. = ALIGN(4);
		/* init data */
		PROVIDE_HIDDEN (__init_array_start = .);
		KEEP(*(SORT(.init_array.*)))
		KEEP(*(.init_array))
		PROVIDE_HIDDEN (__init_array_end = .);
		_einit = ABSOLUTE(.);
		. = ALIGN(4);
		/* finit data */
		PROVIDE_HIDDEN (__fini_array_start = .);
		KEEP(*(SORT(.fini_array.*)))
		KEEP(*(.fini_array))
		PROVIDE_HIDDEN (__fini_array_end = .);


		KEEP(*(.jcr*))
		. = ALIGN(4);
#endif

		__core_bridge_task_cmd_table_start = .;
		KEEP(*(.core_bridge_task_cmd_table))
		__core_bridge_task_cmd_table_end = .;
		. = ALIGN(4);
		__core_bridge_instant_cmd_table_start = .;
		KEEP(*(.core_bridge_instant_cmd_table))
		__core_bridge_instant_cmd_table_end = .;
		. = ALIGN(4);
		__eshell_command_table_start = .;
		KEEP(*(.eshell_command_table))
		__eshell_command_table_end = .;
		. = ALIGN(4);
		__mcpp_algo_descriptor_table_start = .;
		KEEP(*(.mcpp_algo_descriptor_table))
		__mcpp_algo_descriptor_table_end = .;
		/* All data end */
		. = ALIGN(4);
		__sram_data_end__ = .;
		_edata = .;
	} > RAM

#if defined(SUBSYS_IMAGE_SEGMENT)
	__sram_data_seg_size__ = . - __sram_rodata_start__;
#endif

#ifdef NO_OVERLAY

	__data_seg_start_load__ = LOADADDR(.sram_data) + SIZEOF(.sram_data);

#else

	__overlay_data_start__ = .;
	__load_start_overlay_data_start = LOADADDR(.sram_data) + SIZEOF(.sram_data);

	OVERLAY (__overlay_data_start__) : NOCROSSREFS AT (__load_start_overlay_data_start)
	{
		.overlay_data0
		{
            LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE)
			*:a2dp_decoder_cc_sbc.o(.data* .rodata* .bss*)
#endif
			. = ALIGN(4);
		}
		.overlay_data1
		{
			LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE) && defined(A2DP_AAC_ON)
			*:a2dp_decoder_cc_aac.o(.data* .rodata* .bss*)
			*:aac_com.o(.data .rodata*)
			*:aac_dec.o(.data .rodata*)
			*:aac_enc.o(.data .rodata*)
			*:block.o(.data* .rodata*)
			*:tpdec_lib.o(.data* .rodata*)
			*:tpdec_latm.o(.data* .rodata*)
			*:aacdec_pns.o(.data* .rodata*)
			*:aacdec_tns.o(.data* .rodata*)
			*:pulsedata.o(.data* .rodata*)
			*:channel.o(.data* .rodata*)
			*:tpdec_asc.o(.data* .rodata*)
			*:aacdecoder.o(.data* .rodata*)
			*:channelinfo.o(.data* .rodata*)
			*:aacdecoder_lib.o(.data* .rodata*)
			*:stereo.o(.data* .rodata*)
			*:fixpoint_math.o(.data* .rodata*)
			*:FDK_bitbuffer.o(.data* .rodata*)
#endif
			. = ALIGN(4);
		}
		.overlay_data2
		{
			LONG(0);
#if defined(A2DP_DECODER_CROSS_CORE) && defined(A2DP_SCALABLE_ON)
			*:rc_decode.o(.data* .rodata*)
			*:audio_int32.o(.data* .rodata*)
			*:ssc_ifft.o(.data* .rodata*)
			*:vector_quant.o(.data* .rodata*)
			*:ssc_quant.o(.data* .rodata*)
			*:ssc_pulsealloc.o(.data* .rodata*)
			*:audio.o(.data* .rodata*)
			*:set_sbm.o(.data* .rodata*)
			*:rc_code.o(.data* .rodata*)
			*:SBM_pitchBased.o(.data* .rodata*)
			*:ssc_imdct.o(.data* .rodata*)
			*:audio_decoder.o(.data* .rodata*)
			*:SoundBooster_DRC_classic.o(.data* .rodata*)
			*:ssc_cwrs.o(.data* .rodata*)
			*:ssc_mode.o(.data* .rodata*)
			*:ssc_math.o(.data* .rodata*)
			*:ssc_lap.o(.data* .rodata*)
			*:SeamlessBufferManagement.o(.data* .rodata*)
			*:a2dp_decoder_cc_scalable.o(.data* .rodata* .bss*)
#endif
			. = ALIGN(4);
		}
		.overlay_data3
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data4
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data5
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data6
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data7
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data8
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data9
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data10
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data11
		{
			LONG(0);
			. = ALIGN(4);
		}
		.overlay_data_last
		{
			LONG(0);
			. = ALIGN(4);
		}
	} > RAM

	__overlay_data0_load_offset__ = __load_start_overlay_data0 - __flash_start;
	__overlay_data1_load_offset__ = __load_start_overlay_data1 - __flash_start;
	__overlay_data2_load_offset__ = __load_start_overlay_data2 - __flash_start;
	__overlay_data3_load_offset__ = __load_start_overlay_data3 - __flash_start;
	__overlay_data4_load_offset__ = __load_start_overlay_data4 - __flash_start;
	__overlay_data5_load_offset__ = __load_start_overlay_data5 - __flash_start;
	__overlay_data6_load_offset__ = __load_start_overlay_data6 - __flash_start;
	__overlay_data7_load_offset__ = __load_start_overlay_data7 - __flash_start;

	__overlay_data0_size__ = __load_stop_overlay_data0 - __load_start_overlay_data0;
	__overlay_data1_size__ = __load_stop_overlay_data1 - __load_start_overlay_data1;
	__overlay_data2_size__ = __load_stop_overlay_data2 - __load_start_overlay_data2;
	__overlay_data3_size__ = __load_stop_overlay_data3 - __load_start_overlay_data3;
	__overlay_data4_size__ = __load_stop_overlay_data4 - __load_start_overlay_data4;
	__overlay_data5_size__ = __load_stop_overlay_data5 - __load_start_overlay_data5;
	__overlay_data6_size__ = __load_stop_overlay_data6 - __load_start_overlay_data6;
	__overlay_data7_size__ = __load_stop_overlay_data7 - __load_start_overlay_data7;

	.dummy_overlay_data_end (.) (NOLOAD) : AT (ADDR(.dummy_overlay_data_end))
	{
		__overlay_data_end__ = .;
	} > RAM

	__data_seg_start_load__ = __load_stop_overlay_data_last;

#endif /* !NO_OVERLAY */

	__data_start_load_offset__ = __data_seg_start_load__ - __flash_start;

	.data (.) : AT (__data_seg_start_load__)
	{
		__data_start__ = .;
#ifndef NO_OVERLAY
		*(.data*)
#endif
		__data_end__ = .;
	}

	__resource_table_start_load__ = (LOADADDR(.data) + SIZEOF(.data));

	.resource_table (.) :  AT (__resource_table_start_load__)
	{
#ifdef OPENAMP_ENABLE
		. = ALIGN(8);
		__resource_table_start__ = .;
		KEEP(*(.resource_table*))
		__resource_table_end__ = .;
#endif
	}

	.build_info (.) : AT (LOADADDR(.resource_table) + SIZEOF(.resource_table))
	{
		KEEP(*(.build_info))
		. = ALIGN(4);
	} > RAM = 0x00000000

	__boot_struct_build_info = FLASH_C_TO_NC(LOADADDR(.build_info));

#if defined(SUBSYS_IMAGE_SEGMENT)
	__data_seg_size__ = . - __data_start__;
#endif

#ifdef RAM_NC_BASE
	__sram_text_data_size__ = . - __sram_text_data_start__;
#endif

	__flash_code_start_addr = LOADADDR(.build_info) + SIZEOF(.build_info);
	__flash_image_size = __flash_code_start_addr - __flash_start;

	/* The following section be the last loaded section */
	.code_start_addr (__flash_code_start_addr) :
	{
		LONG(FLASH_C_TO_NC(ABSOLUTE(__flash_start)));
	} > FLASH

	__flash_end = .;

#if defined(CP_IN_SAME_EE) && (RAMCP_SIZE > 0)
	/* RAM staging area for the two-stage CP load:
	 *   1) host loader copies flash -> here (via .code_seg_map, exec_addr =
	 *      __cp_text_sram_start_flash__ / __cp_data_sram_start_flash__)
	 *   2) CP core copies here -> RAMCPX/RAMCP (system_cp.c, source symbols
	 *      __cp_text_sram_start_flash__ / __cp_data_sram_start_flash__).
	 * The staging symbols reuse the base flash names, so the real flash load
	 * addresses above use the "_real__" suffix. Always-on data needs no
	 * staging (loaded once at boot), so it keeps the plain "_flash__" name. */
	.cp_ram_load_section (NOLOAD) :
	{
		. = ALIGN(4);
		__cp_text_sram_start_flash__ = .;
		. += __cp_text_size__;
		. = ALIGN(4);
		__cp_data_sram_start_flash__ = .;
		. += __cp_data_size__;
		. = ALIGN(4);
	} > RAM
#endif

	.boot_bss (NOLOAD) :
	{
		. = ALIGN(4);
		__boot_bss_sram_start__ = .;
		*(.boot_bss*)
		. = ALIGN(4);
		__boot_bss_sram_end__ = .;
	} > RAM

	.bss (.) (NOLOAD) :
	{
		. = ALIGN(4);
		__bss_start__ = .;
		_sbss = .;
		*(.bss*)
		*(.boot_bss*)
		*(.sram_bss*)
		*(COMMON)

		. = ALIGN(4);
		__bss_end__ = .;
		_ebss = .;
	} > RAM

#if defined(__NuttX__) && defined(CONFIG_USE_BES_BT_STACK)
	.nuttx_heap (.) (NOLOAD) :
	{
		_nuttx_heap_start = .;
		. = ALIGN(8);
		. += NUTTX_HEAP_SECTION_SIZE;
		. = ALIGN(8);
		_nuttx_heap_end = .;
	} > RAM
#endif

	.heap (.) (NOLOAD) :
	{
		. = ALIGN(8);
		__HeapBase = .;
		__end__ = .;
		end = __end__;
		. += HEAP_SECTION_SIZE;
		. = ALIGN(8);
		__HeapLimit = .;
	} > RAM

	/* .stack_dummy section doesn't contains any symbols. It is only
	 * used for linker to calculate size of stack sections, and assign
	 * values to stack symbols later */
	.stack_dummy (.) (COPY) :
	{
		. = STACK_SECTION_SIZE;
		. = ALIGN(8);
	} > RAM

#if defined(RAM_BUFFER_SIZE) && (RAM_BUFFER_SIZE > 0)
	.buffer (ORIGIN(BUFFER)) (NOLOAD) :
	{
		__buffer_start__ = .;
		*(.buffer_section)
		__buffer_end__ = LENGTH(BUFFER);
	} > BUFFER
#else
	__buffer_start__ = .;
	__buffer_end__ = __buffer_start__;
#endif

	/* Set stack top to end of RAM, and stack limit move down by
	 * size of stack_dummy section */
	__StackTop = ORIGIN(RAM) + LENGTH(RAM);
	__StackLimit = __StackTop - SIZEOF(.stack_dummy);
	PROVIDE(__stack = __StackTop);
	/* Check if data + heap + stack exceeds RAM limit */
	ASSERT(__StackLimit >= __HeapLimit, "region RAM overflowed with stack")
	__free_ram = __StackLimit - __HeapLimit;

	__mem_pool_start__ = __HeapLimit;
	__mem_pool_end__ = __StackLimit;

#if defined(__NuttX__) && !defined(CONFIG_USE_BES_BT_STACK)
	_nuttx_heap_start = __HeapLimit;
	_nuttx_heap_end = __StackLimit - 4;
#endif

#if defined(SEPARATE_RAM_RAMX) || defined(MAIN_RAM_USE_TCM)
	__ramx_top = ORIGIN(RAMX) + LENGTH(RAMX);
	__free_ramx = __ramx_top - __ramx_end;
#endif
	__free_flash = ORIGIN(FLASH) + LENGTH(FLASH) - __flash_end;
}
