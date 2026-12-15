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

#ifndef __ARM_NNFUNCTIONS_EXT_H__
#define __ARM_NNFUNCTIONS_EXT_H__

#include "arm_nn_math_types.h"
#include "arm_nn_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Basic s16(s16 weight) Fully Connected function.
 *        s16 input, s16 kernel, s16 output, int64 bias, per-tensor quantization.
 *
 * @param[in, out] ctx           Function context (unused, kept for API compatibility).
 * @param[in]      fc_params     Fully Connected layer parameters.
 *                               input_offset / filter_offset / output_offset : Not used
 * @param[in]      quant_params  Per-tensor quantization info (multiplier and shift).
 * @param[in]      input_dims    Input tensor dimensions. n = batch size.
 * @param[in]      input_data    Input data pointer. Data type: int16
 * @param[in]      filter_dims   Two dimensional filter dimensions. n = accum_depth (input_cols).
 * @param[in]      filter_data   Filter data pointer. Data type: int16
 * @param[in]      bias_dims     Bias tensor dimensions.
 * @param[in]      bias_data     Bias data pointer. Data type: int64
 * @param[in]      output_dims   Output tensor dimensions. c = output_depth (output_cols).
 * @param[in, out] output_data   Output data pointer. Data type: int16
 * @return     The function returns <code>ARM_CMSIS_NN_SUCCESS</code>
 */
arm_cmsis_nn_status arm_fully_connected_ext_s16s16(const cmsis_nn_context *ctx,
                                                   const cmsis_nn_fc_params *fc_params,
                                                   const cmsis_nn_per_tensor_quant_params *quant_params,
                                                   const cmsis_nn_dims *input_dims,
                                                   const int16_t *input_data,
                                                   const cmsis_nn_dims *filter_dims,
                                                   const int16_t *filter_data,
                                                   const cmsis_nn_dims *bias_dims,
                                                   const int64_t *bias_data,
                                                   const cmsis_nn_dims *output_dims,
                                                   int16_t *output_data);

/**
 * @brief Basic s16 Fully Connected function with per-channel requantization.
 *        s16 input, s8 kernel, s16 output, int64 bias, per-channel quantization.
 *
 * @param[in, out] ctx           Function context (unused, kept for API compatibility).
 * @param[in]      fc_params     Fully Connected layer parameters.
 *                               input_offset / filter_offset / output_offset : Not used
 * @param[in]      quant_params  Per-channel quantization info (multiplier and shift
 *                               arrays, indexed by output channel).
 * @param[in]      input_dims    Input tensor dimensions. n = batch size.
 * @param[in]      input_data    Input data pointer. Data type: int16
 * @param[in]      filter_dims   Two dimensional filter dimensions. n = accum_depth (input_cols).
 * @param[in]      filter_data   Filter data pointer. Data type: int8
 * @param[in]      bias_dims     Bias tensor dimensions.
 * @param[in]      bias_data     Bias data pointer. Data type: int64
 * @param[in]      output_dims   Output tensor dimensions. c = output_depth (output_cols).
 * @param[in, out] output_data   Output data pointer. Data type: int16
 * @return     The function returns <code>ARM_CMSIS_NN_SUCCESS</code>
 */
arm_cmsis_nn_status arm_fully_connected_pc_ext_s16(const cmsis_nn_context *ctx,
                                                   const cmsis_nn_fc_params *fc_params,
                                                   const cmsis_nn_per_channel_quant_params *quant_params,
                                                   const cmsis_nn_dims *input_dims,
                                                   const int16_t *input_data,
                                                   const cmsis_nn_dims *filter_dims,
                                                   const int8_t *filter_data,
                                                   const cmsis_nn_dims *bias_dims,
                                                   const int64_t *bias_data,
                                                   const cmsis_nn_dims *output_dims,
                                                   int16_t *output_data);

/**
 * @brief s16 GRU function built on CMSIS-NN fully connected operator,
 *        per-tensor quantization.
 *
 * @param[in]      input_data           Input data pointer. Data type: int16.
 *                                      Format: [num_times, num_batches, num_inputs]
 * @param[in]      input_weights_0      Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_inputs]
 *                                      input_weights consists of three parts: W_ir, W_iz, W_in
 * @param[in]      input_weights_n      Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_outputs] * (num_layers-1)
 *                                      input_weights consists of three parts: W_ir, W_iz, W_in
 * @param[in]      recurrent_weights    Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_outputs] * num_layers
 *                                      recurrent_weights consists of three parts: W_hr, W_hz, W_hn
 * @param[in]      num_times            GRU time dimension.
 * @param[in]      num_batches          GRU batch dimension.
 * @param[in]      num_inputs           GRU input dimension.
 * @param[in]      num_outputs          GRU output dimension.
 * @param[in]      num_layers           Number of recurrent layers.
 * @param[in]      input_bias           Bias data pointer. Data type: int64.
 *                                      Format: [num_layers, 3*num_outputs]
 *                                      input_bias consists of three parts: b_ir, b_iz, b_in
 * @param[in]      recurrent_bias       Bias data pointer. Data type: int64.
 *                                      Format: [num_layers, 3*num_outputs]
 *                                      recurrent_bias consists of three parts: b_hr, b_hz, b_hn
 * @param[in]      input_multiplier     Input multiplier. Data type: int32. Format: [num_layers]
 * @param[in]      input_shift          Input shift. Data type: int32. Format: [num_layers]
 * @param[in]      recurrent_multiplier Recurrent multiplier. Data type: int32. Format: [num_layers]
 * @param[in]      recurrent_shift      Recurrent shift. Data type: int32. Format: [num_layers]
 * @param[in]      scratch_buffers      Scratch buffers. Size: 2 * 3*num_outputs * sizeof(int16)
 *                                      (see arm_gru_ext_s16_get_buffer_size)
 * @param[in]      hidden_state         Hidden state. Data type: int16.
 *                                      Format: [num_layers, num_batches, num_outputs]
 * @param[out]     output_data          Output data pointer. Data type: int16.
 *                                      Format: [num_times, num_batches, num_outputs]
 * @return     The function returns <code>ARM_CMSIS_NN_SUCCESS</code>
 */
arm_cmsis_nn_status arm_gru_ext_s16(const int16_t *input_data,
                                    const int8_t *input_weights_0,
                                    const int8_t *input_weights_n,
                                    const int8_t *recurrent_weight,
                                    const uint16_t num_times,
                                    const uint16_t num_batches,
                                    const uint16_t num_inputs,
                                    const uint16_t num_outputs,
                                    const uint16_t num_layers,
                                    const int64_t *input_bias,
                                    const int64_t *recurrent_bias,
                                    const int32_t *input_multiplier,
                                    const int32_t *input_shift,
                                    const int32_t *recurrent_multiplier,
                                    const int32_t *recurrent_shift,
                                    int16_t *scratch_buffers,
                                    int16_t *hidden_state,
                                    int16_t *output_data);

int32_t arm_gru_ext_s16_get_buffer_size(const uint16_t num_outputs);

/**
 * @brief s16 GRU function built on CMSIS-NN extension per-channel fully
 *        connected operator, per-channel quantization.
 *
 * @param[in]      input_data           Input data pointer. Data type: int16.
 *                                      Format: [num_times, num_batches, num_inputs]
 * @param[in]      input_weights_0      Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_inputs]
 *                                      input_weights consists of three parts: W_ir, W_iz, W_in
 * @param[in]      input_weights_n      Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_outputs] * (num_layers-1)
 *                                      input_weights consists of three parts: W_ir, W_iz, W_in
 * @param[in]      recurrent_weights    Filter data pointer. Data type: int8.
 *                                      Format: [3*num_outputs, num_outputs] * num_layers
 *                                      recurrent_weights consists of three parts: W_hr, W_hz, W_hn
 * @param[in]      num_times            GRU time dimension.
 * @param[in]      num_batches          GRU batch dimension.
 * @param[in]      num_inputs           GRU input dimension.
 * @param[in]      num_outputs          GRU output dimension.
 * @param[in]      num_layers           Number of recurrent layers.
 * @param[in]      input_bias           Bias data pointer. Data type: int64.
 *                                      Format: [num_layers, 3*num_outputs]
 *                                      input_bias consists of three parts: b_ir, b_iz, b_in
 * @param[in]      recurrent_bias       Bias data pointer. Data type: int64.
 *                                      Format: [num_layers, 3*num_outputs]
 *                                      recurrent_bias consists of three parts: b_hr, b_hz, b_hn
 * @param[in]      input_multiplier     Input multiplier. Data type: int32.
 *                                      Format: [num_layers, 3*num_outputs] (per output channel)
 * @param[in]      input_shift          Input shift. Data type: int32.
 *                                      Format: [num_layers, 3*num_outputs] (per output channel)
 * @param[in]      recurrent_multiplier Recurrent multiplier. Data type: int32.
 *                                      Format: [num_layers, 3*num_outputs] (per output channel)
 * @param[in]      recurrent_shift      Recurrent shift. Data type: int32.
 *                                      Format: [num_layers, 3*num_outputs] (per output channel)
 * @param[in]      scratch_buffers      Scratch buffers. Size: 2 * 3*num_outputs * sizeof(int16)
 *                                      (see arm_gru_ext_s16_get_buffer_size)
 * @param[in]      hidden_state         Hidden state. Data type: int16.
 *                                      Format: [num_layers, num_batches, num_outputs]
 * @param[out]     output_data          Output data pointer. Data type: int16.
 *                                      Format: [num_times, num_batches, num_outputs]
 * @return     The function returns <code>ARM_CMSIS_NN_SUCCESS</code>
 */
arm_cmsis_nn_status arm_gru_pc_ext_s16(const int16_t *input_data,
                                       const int8_t *input_weights_0,
                                       const int8_t *input_weights_n,
                                       const int8_t *recurrent_weight,
                                       const uint16_t num_times,
                                       const uint16_t num_batches,
                                       const uint16_t num_inputs,
                                       const uint16_t num_outputs,
                                       const uint16_t num_layers,
                                       const int64_t *input_bias,
                                       const int64_t *recurrent_bias,
                                       const int32_t *input_multiplier,
                                       const int32_t *input_shift,
                                       const int32_t *recurrent_multiplier,
                                       const int32_t *recurrent_shift,
                                       int16_t *scratch_buffers,
                                       int16_t *hidden_state,
                                       int16_t *output_data);

#ifdef __cplusplus
}
#endif

#endif
