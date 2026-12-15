# **************************************************************************
#
# Copyright 2015-2026 BES.
# All rights reserved. All unpublished rights reserved.
#
# No part of this work may be used or reproduced in any form or by any
# means, or stored in a database or retrieval system, without prior written
# permission of BES.
#
# Use of this work is governed by a license granted by BES.
# This work contains confidential and proprietary information of
# BES. which is protected by copyright, trade secret,
# trademark and other intellectual property rights.
#
# **************************************************************************

"""
MHA (Multi-Head Attention) Test Data Generator for BECO Framework

This module generates quantized test data for Multi-Head Attention layers,
including:

- Input projection weights (Q, K, V) with per-tensor/per-channel quantization
- Input biases (optional)
- Output projection weights and bias
- Quantization parameters (multipliers and shifts) for each computation stage:
    * Q/K/V input projections
    * QK attention score computation
    * Softmax (attention weights)
    * Weighted value aggregation (WV)
    * Output projection
- Reference input/output data for validation

The generated data follows the BECO quantization scheme and can be used
for testing MHA implementations on embedded systems.

Supported Data Types:
    - s8: 8-bit signed integer quantization
    - s16: 16-bit signed integer quantization

Usage:
    from mha.mha import generate_mha

    generate_mha(
        seq_dim=8,           # Sequence length
        batch_size=2,        # Batch size
        feature_dim=32,      # Embedding dimension
        num_heads=4,         # Number of attention heads
        use_bias=True,       # Include bias terms
        data_type="s16",     # Quantization type
        output_dir="out",    # Output directory
        test_id=1            # Test case ID
    )
"""

import os
import torch
import torch.nn.functional as F
from torch import Tensor
from typing import Optional
import numpy as np
from utils import *
from thop import profile


class MHACustom(torch.nn.Module):
    """Custom MHA implementation matching BECO hardware behavior"""
    def __init__(self, embed_dim, num_heads, bias, batch_first=False):
        super(MHACustom, self).__init__()
        self.embed_dim = embed_dim
        self.num_heads = num_heads
        self.head_dim = embed_dim // num_heads
        self.batch_first = batch_first
        self.bias = bias
        assert self.head_dim * num_heads == embed_dim, "embed_dim must be divisible by num_heads"

        # Independent linear layers for Q, K, V
        self.in_proj_q = torch.nn.Linear(embed_dim, embed_dim, bias=bias)
        self.in_proj_k = torch.nn.Linear(embed_dim, embed_dim, bias=bias)
        self.in_proj_v = torch.nn.Linear(embed_dim, embed_dim, bias=bias)
        # Output projection
        self.out_proj = torch.nn.Linear(embed_dim, embed_dim, bias=bias)
        # Scale factor for Q
        self.scale = self.head_dim ** -0.5

    def forward(self,
                query: torch.Tensor,
                key: torch.Tensor,
                value: torch.Tensor,
                mask: Optional[torch.Tensor] = None):
        if not self.batch_first:
            query, key, value = [x.transpose(1, 0) for x in (query, key, value)]

        # Q projection: 手动计算以匹配 BECO 硬件行为（权重已包含 scale）
        q = query @ self.in_proj_q.weight.T
        if self.bias:
            q = q + self.in_proj_q.bias
        # K, V projection: 使用标准 Linear 层
        k = self.in_proj_k(key)
        v = self.in_proj_v(value)

        qk, attn_weights, wv = self.qkv_attention(q, k, v, mask)

        if not self.batch_first:
            wv = wv.transpose(1, 0)

        # Output projection: 使用标准 Linear 层
        attn_output = self.out_proj(wv)

        return q, k, v, qk, wv, attn_output, attn_weights

    def qkv_attention(self, query, key, value, attn_mask=None):
        n_batch, n_seq, n_feature = query.shape
        q = query.reshape(*query.shape[:2], self.num_heads, -1).permute(0, 2, 1, 3)
        k = key.reshape(*key.shape[:2], self.num_heads, -1).permute(0, 2, 3, 1)
        v = value.reshape(*value.shape[:2], self.num_heads, -1).permute(0, 2, 1, 3)

        qk = q @ k
        if attn_mask is not None:
            qk = qk + attn_mask[:n_seq, :n_seq]

        attn_weights = F.softmax(qk, dim=-1)
        wv = attn_weights @ v
        wv = wv.permute(0, 2, 1, 3).reshape(n_batch, -1, n_feature)

        return qk, attn_weights, wv


def copy_params_to_custom(layer, layer_custom, f_dim):
    """Copy parameters from PyTorch MultiheadAttention to custom implementation"""
    layer_custom.in_proj_q.weight.data = layer.in_proj_weight.data[:f_dim, :] * layer_custom.scale
    layer_custom.in_proj_k.weight.data = layer.in_proj_weight.data[f_dim:2*f_dim, :]
    layer_custom.in_proj_v.weight.data = layer.in_proj_weight.data[2*f_dim:, :]
    layer_custom.out_proj.weight.data = layer.out_proj.weight.data

    # Copy bias only if it exists
    if layer_custom.bias:
        layer_custom.in_proj_q.bias.data = layer.in_proj_bias.data[:f_dim] * layer_custom.scale
        layer_custom.in_proj_k.bias.data = layer.in_proj_bias.data[f_dim:2*f_dim]
        layer_custom.in_proj_v.bias.data = layer.in_proj_bias.data[2*f_dim:]
        layer_custom.out_proj.bias.data = layer.out_proj.bias.data


def generate_mha(
    seq_dim=8,
    batch_size=2,
    feature_dim=32,
    num_heads=4,
    use_bias=True,
    data_type="s16",
    output_dir="out",
    test_name=None,
    test_id=1
):
    """
    Generate MHA test data.

    Args:
        seq_dim: Sequence dimension (default: 8)
        batch_size: Batch size (default: 2)
        feature_dim: Feature/embedding dimension (default: 32)
        num_heads: Number of attention heads (default: 4)
        use_bias: Whether to use bias (default: True)
        data_type: Data type - s8 or s16 (default: "s16")
        output_dir: Output directory (default: "out")
        test_name: Custom test name prefix (optional)
        test_id: Test ID for file naming (default: 1)

    Returns:
        str: Path to generated header file
    """
    # Generate dynamic names based on configuration
    if test_name is None:
        capital_name = f"MHA_{data_type.upper()}_TEST{test_id:02d}_"
        lowercase_name = f"mha_{data_type.lower()}_test{test_id:02d}_"
    else:
        capital_name = f"{test_name.upper()}_TEST{test_id:02d}_"
        lowercase_name = f"{test_name.lower()}_test{test_id:02d}_"

    # Create output directory if needed
    os.makedirs(output_dir, exist_ok=True)
    output_file = os.path.join(output_dir, f"{lowercase_name.rstrip('_')}.h")

    print(f"\nGenerating MHA Test Data...")
    print(f"  Seq Dim: {seq_dim}")
    print(f"  Batch Size: {batch_size}")
    print(f"  Feature Dim: {feature_dim}")
    print(f"  Num Heads: {num_heads}")
    print(f"  Use Bias: {use_bias}")
    print(f"  Data Type: {data_type}")

    # Create inputs
    inputs_q = torch.randn(batch_size, seq_dim, feature_dim)
    inputs_k = torch.randn(batch_size, seq_dim, feature_dim)
    inputs_v = torch.randn(batch_size, seq_dim, feature_dim)

    # Create PyTorch MHA model (for parameter initialization)
    model = torch.nn.MultiheadAttention(
        embed_dim=feature_dim,
        num_heads=num_heads,
        bias=use_bias,
        batch_first=True
    )

    # Initialize bias data
    if use_bias:
        model.in_proj_bias = torch.nn.Parameter(torch.randn(feature_dim * 3))
        model.out_proj.bias = torch.nn.Parameter(torch.randn(feature_dim))

    # Create custom MHA model matching BECO hardware behavior
    model_custom = MHACustom(
        embed_dim=feature_dim,
        num_heads=num_heads,
        bias=use_bias,
        batch_first=True
    )

    # Copy parameters from PyTorch model to custom model (with Q scaling!)
    copy_params_to_custom(model, model_custom, feature_dim)

    # Calculate MACs and Params using custom model
    flops, _ = profile(model_custom, inputs=(inputs_q, inputs_k, inputs_v))
    params = sum(p.numel() for p in model_custom.parameters())
    print(f"  Total MACs: {flops / 1e6:.4f} M")
    print(f"  Total Params: {params / 1e6:.4f} M")

    # Calculate outputs using custom model (matching BECO hardware)
    q, k, v, qk, wv, outputs2, attn_weights = model_custom(inputs_q, inputs_k, inputs_v)
    print(f"  Output shape: {outputs2.shape}")
    print(f"  Attention weights shape: {attn_weights.shape}")

    # Open file to save params
    with open(output_file, 'w') as file:

        # 0. Write header information
        file.write("// Generated by mha.py using pytorch as reference.\n\n")
        file.write("#pragma once\n")
        file.write("#include <stdint.h>\n\n")
        file.write(f"#define {capital_name}BATCH_SIZE {batch_size}\n")
        file.write(f"#define {capital_name}SEQ_DIM {seq_dim}\n")
        file.write(f"#define {capital_name}FEATURE_DIM {feature_dim}\n")
        file.write(f"#define {capital_name}NUM_HEADS {num_heads}\n\n")

        # 1. Write input scale and zp
        input_q_scale, input_q_offset = cal_scale(inputs_q, data_type)
        input_k_scale, input_k_offset = cal_scale(inputs_k, data_type)
        input_v_scale, input_v_offset = cal_scale(inputs_v, data_type)

        # 2.1 Write Q, K, V output scale and zp
        output_q_scale, output_q_offset = cal_scale(q.reshape(-1), data_type)
        output_k_scale, output_k_offset = cal_scale(k.reshape(-1), data_type)
        output_v_scale, output_v_offset = cal_scale(v.reshape(-1), data_type)

        # 2.2 Write in_proj quantized weights (from custom model with Q scaling!)
        quanted_q_weight, weight_q_scale = quant_weight_pertensor(model_custom.in_proj_q.weight.data)
        quanted_k_weight, weight_k_scale = quant_weight_pertensor(model_custom.in_proj_k.weight.data)
        quanted_v_weight, weight_v_scale = quant_weight_pertensor(model_custom.in_proj_v.weight.data)

        quanted_q_weight = quanted_q_weight.transpose(1, 0).detach().cpu().numpy()
        quanted_k_weight = quanted_k_weight.transpose(1, 0).detach().cpu().numpy()
        quanted_v_weight = quanted_v_weight.transpose(1, 0).detach().cpu().numpy()

        in_proj_q_weights = []
        in_proj_k_weights = []
        in_proj_v_weights = []
        for i in range(feature_dim):
            for j in range(feature_dim):
                in_proj_q_weights.append(int(quanted_q_weight[i, j]))
                in_proj_k_weights.append(int(quanted_k_weight[i, j]))
                in_proj_v_weights.append(int(quanted_v_weight[i, j]))

        file.write(f"const int8_t {lowercase_name}in_proj_q_weights[] = {{\n")
        file.write(", ".join(map(str, in_proj_q_weights)))
        file.write("\n};\n\n")

        file.write(f"const int8_t {lowercase_name}in_proj_k_weights[] = {{\n")
        file.write(", ".join(map(str, in_proj_k_weights)))
        file.write("\n};\n\n")

        file.write(f"const int8_t {lowercase_name}in_proj_v_weights[] = {{\n")
        file.write(", ".join(map(str, in_proj_v_weights)))
        file.write("\n};\n\n")

        # 2.3 Write in_proj quantized bias (from custom model with Q scaling!)
        if use_bias:
            bias_q_scale = input_q_scale * weight_q_scale
            bias_k_scale = input_k_scale * weight_k_scale
            bias_v_scale = input_v_scale * weight_v_scale

            quanted_q_bias = torch.round(model_custom.in_proj_q.bias.data / bias_q_scale).int()
            quanted_k_bias = torch.round(model_custom.in_proj_k.bias.data / bias_k_scale).int()
            quanted_v_bias = torch.round(model_custom.in_proj_v.bias.data / bias_v_scale).int()

            in_proj_q_bias = [quanted_q_bias[i].item() for i in range(feature_dim)]
            in_proj_k_bias = [quanted_k_bias[i].item() for i in range(feature_dim)]
            in_proj_v_bias = [quanted_v_bias[i].item() for i in range(feature_dim)]

            file.write(f"const int32_t {lowercase_name}in_proj_q_bias[] = {{\n")
            file.write(", ".join(map(str, in_proj_q_bias)))
            file.write("\n};\n\n")

            file.write(f"const int32_t {lowercase_name}in_proj_k_bias[] = {{\n")
            file.write(", ".join(map(str, in_proj_k_bias)))
            file.write("\n};\n\n")

            file.write(f"const int32_t {lowercase_name}in_proj_v_bias[] = {{\n")
            file.write(", ".join(map(str, in_proj_v_bias)))
            file.write("\n};\n\n")
        else:
            file.write(f"const int32_t* {lowercase_name}in_proj_q_bias = NULL;\n")
            file.write(f"const int32_t* {lowercase_name}in_proj_k_bias = NULL;\n")
            file.write(f"const int32_t* {lowercase_name}in_proj_v_bias = NULL;\n\n")

        # 2.4 Write in_proj multiplier and shift
        multiplier_q, shift_q = np.frexp(input_q_scale * weight_q_scale / output_q_scale)
        multiplier_q = int(multiplier_q * (2 ** 31 - 1))

        multiplier_k, shift_k = np.frexp(input_k_scale * weight_k_scale / output_k_scale)
        multiplier_k = int(multiplier_k * (2 ** 31 - 1))

        multiplier_v, shift_v = np.frexp(input_v_scale * weight_v_scale / output_v_scale)
        multiplier_v = int(multiplier_v * (2 ** 31 - 1))

        file.write(f"#define {capital_name}MULTIPLIER_Q {multiplier_q}\n")
        file.write(f"#define {capital_name}SHIFT_Q {shift_q}\n\n")
        file.write(f"#define {capital_name}MULTIPLIER_K {multiplier_k}\n")
        file.write(f"#define {capital_name}SHIFT_K {shift_k}\n\n")
        file.write(f"#define {capital_name}MULTIPLIER_V {multiplier_v}\n")
        file.write(f"#define {capital_name}SHIFT_V {shift_v}\n\n")

        # 3.1 Write QK output scale and zp
        output_qk_scale, output_qk_offset = cal_scale(qk.reshape(-1), data_type)

        # 3.2 Write QK multiplier and shift
        multiplier_qk, shift_qk = np.frexp(output_q_scale * output_k_scale / output_qk_scale)
        multiplier_qk = int(multiplier_qk * (2 ** 31 - 1))

        file.write(f"#define {capital_name}MULTIPLIER_QK {multiplier_qk}\n")
        file.write(f"#define {capital_name}SHIFT_QK {shift_qk}\n\n")

        # 4. Write softmax params
        if data_type == "s8":
            output_attn_weights_scale = 0.0078125
            output_attn_weights_offset = 0
            output_qk_scale_adj = output_qk_scale / 256
        else:
            output_attn_weights_scale = 0.000030517578125
            output_attn_weights_offset = 0
            output_qk_scale_adj = output_qk_scale

        input_scale_beta_rescale = output_qk_scale_adj / (10.0 / 65535.0)
        multiplier_attn, shift_attn = np.frexp(input_scale_beta_rescale)
        multiplier_attn = int(np.round(multiplier_attn * (1 << 31)))

        file.write(f"#define {capital_name}MULTIPLIER_ATTN_WEIGHTS {multiplier_attn}\n")
        file.write(f"#define {capital_name}SHIFT_ATTN_WEIGHTS {shift_attn}\n\n")

        # 5.1 Write WV output scale and zp
        output_wv_scale, output_wv_offset = cal_scale(wv.reshape(-1), data_type)

        # 5.2 Write WV multiplier and shift
        multiplier_wv, shift_wv = np.frexp(output_attn_weights_scale * output_v_scale / output_wv_scale)
        multiplier_wv = int(multiplier_wv * (2 ** 31 - 1))

        file.write(f"#define {capital_name}MULTIPLIER_WV {multiplier_wv}\n")
        file.write(f"#define {capital_name}SHIFT_WV {shift_wv}\n\n")

        # 6.1 Write output scale and zp
        output_scale, output_offset = cal_scale(outputs2, data_type)

        # 6.2 Write out_proj quantized weights (from custom model)
        quanted_out_weight, weight_out_scale = quant_weight_pertensor(model_custom.out_proj.weight.data)
        quanted_out_weight = quanted_out_weight.transpose(1, 0).detach().cpu().numpy()

        out_proj_weights = []
        for i in range(feature_dim):
            for j in range(feature_dim):
                out_proj_weights.append(int(quanted_out_weight[i, j]))

        file.write(f"const int8_t {lowercase_name}out_proj_weights[] = {{\n")
        file.write(", ".join(map(str, out_proj_weights)))
        file.write("\n};\n\n")

        # 6.3 Write out_proj quantized bias (from custom model)
        if use_bias:
            bias_out_scale = output_wv_scale * weight_out_scale
            quanted_out_bias = torch.round(model_custom.out_proj.bias.data / bias_out_scale).int()
            out_proj_bias = [quanted_out_bias[i].item() for i in range(feature_dim)]

            file.write(f"const int32_t {lowercase_name}out_proj_bias[] = {{\n")
            file.write(", ".join(map(str, out_proj_bias)))
            file.write("\n};\n\n")
        else:
            file.write(f"const int32_t* {lowercase_name}out_proj_bias = NULL;\n\n")

        # 6.4 Write out_proj multiplier and shift
        multiplier_out, shift_out = np.frexp(output_wv_scale * weight_out_scale / output_scale)
        multiplier_out = int(multiplier_out * (2 ** 31 - 1))

        file.write(f"#define {capital_name}MULTIPLIER_OUT {multiplier_out}\n")
        file.write(f"#define {capital_name}SHIFT_OUT {shift_out}\n\n")

        # 7. Write input quantized data
        quanted_inputs_q = []
        quanted_inputs_k = []
        quanted_inputs_v = []

        for i in range(batch_size):
            for j in range(seq_dim):
                for k in range(feature_dim):
                    if data_type == "s8":
                        input_qi = torch.clamp(
                            input_q_offset + torch.round(inputs_q[i, j, k] / input_q_scale).int(),
                            -128, 127
                        )
                        input_ki = torch.clamp(
                            input_k_offset + torch.round(inputs_k[i, j, k] / input_k_scale).int(),
                            -128, 127
                        )
                        input_vi = torch.clamp(
                            input_v_offset + torch.round(inputs_v[i, j, k] / input_v_scale).int(),
                            -128, 127
                        )
                    else:
                        input_qi = torch.clamp(
                            input_q_offset + torch.round(inputs_q[i, j, k] / input_q_scale).int(),
                            -32768, 32767
                        )
                        input_ki = torch.clamp(
                            input_k_offset + torch.round(inputs_k[i, j, k] / input_k_scale).int(),
                            -32768, 32767
                        )
                        input_vi = torch.clamp(
                            input_v_offset + torch.round(inputs_v[i, j, k] / input_v_scale).int(),
                            -32768, 32767
                        )
                    quanted_inputs_q.append(input_qi.item())
                    quanted_inputs_k.append(input_ki.item())
                    quanted_inputs_v.append(input_vi.item())

        write_type = "const int8_t" if data_type == "s8" else "const int16_t"

        file.write(f"{write_type} {lowercase_name}input_q[] = {{\n")
        file.write(",".join(map(str, quanted_inputs_q)))
        file.write("\n};\n\n")

        file.write(f"{write_type} {lowercase_name}input_k[] = {{\n")
        file.write(",".join(map(str, quanted_inputs_k)))
        file.write("\n};\n\n")

        file.write(f"{write_type} {lowercase_name}input_v[] = {{\n")
        file.write(",".join(map(str, quanted_inputs_v)))
        file.write("\n};\n\n")

        # 8. Write output quantized data
        quanted_output = []
        for i in range(batch_size):
            for j in range(seq_dim):
                for k in range(feature_dim):
                    if data_type == "s8":
                        output_i = torch.clamp(
                            output_offset + torch.round(outputs2[i, j, k] / output_scale).int(),
                            -128, 127
                        )
                    else:
                        output_i = torch.clamp(
                            output_offset + torch.round(outputs2[i, j, k] / output_scale).int(),
                            -32768, 32767
                        )
                    quanted_output.append(output_i.item())

        file.write("/*\n")
        file.write("output_ref:\n")
        for i in range(batch_size):
            file.write(f"// batch{i}:\n")
            start_idx = i * seq_dim * feature_dim
            end_idx = start_idx + seq_dim * feature_dim
            row_data = ",".join(map(str, quanted_output[start_idx:end_idx]))
            file.write(row_data + ",\n")
        file.write("*/\n")

    print(f"  Output file: {output_file}")
    print("  Done!")

    return output_file


if __name__ == "__main__":
    generate_mha()
