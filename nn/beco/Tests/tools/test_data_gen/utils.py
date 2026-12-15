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
Utility Functions for BECO Test Data Generation

This module provides common utility functions used across all operator test data
generators, including:

- Memory alignment utilities
- Quantization scale and zero-point calculation
- Weight quantization (per-tensor and per-channel)
- Data type conversion helpers

All functions are designed to work with PyTorch tensors and follow the
quantization scheme used in the BECO framework.
"""

import torch
import numpy as np


def aligned(val, exp):
    """
    Align a value up to the specified exponent boundary.

    This is commonly used for memory alignment in embedded systems,
    ensuring data structures meet hardware alignment requirements.

    Args:
        val: Value to align
        exp: Alignment boundary (must be power of 2)

    Returns:
        int: Aligned value (>= original value)

    Example:
        >>> aligned(5, 4)   # Align to 4-byte boundary
        8
        >>> aligned(8, 16)  # Already aligned
        8
    """
    return (val + (exp - 1)) & ~(exp - 1)


def cal_scale_and_zp(data, quant_type="s8"):
    """
    Calculate symmetric quantization scale and zero-point.

    Computes the optimal scale factor and zero-point for quantizing floating-point
    data to the specified integer type, using asymmetric quantization.

    Args:
        data (torch.Tensor): Input tensor to quantize
        quant_type (str): Target quantization type ('s8' or 's16')

    Returns:
        tuple: (scale, zero_point)
            - scale (float): Quantization scale factor
            - zero_point (int): Zero point (only meaningful for s8, always 0 for s16)

    Note:
        For s16 quantization, zero_point is always 0 since we use symmetric
        quantization for 16-bit integers in BECO.
    """
    # Define quantization range based on data type
    if quant_type == "s8":
        q_min, q_max = -128, 127
    else:  # s16
        q_min, q_max = -32768, 32767

    # Calculate scale from data range
    data_range = (torch.max(data) - torch.min(data)).item()
    scale = data_range / (q_max - q_min)

    # Calculate zero-point (asymmetric quantization)
    zero_point = q_max - torch.max(data).item() / scale

    # Clamp zero-point to valid range
    if zero_point < q_min:
        zero_point = q_min
    elif zero_point > q_max:
        zero_point = q_max

    # For s16, force zero-point to 0 (symmetric quantization)
    zero_point = int(zero_point) if quant_type == "s8" else 0

    return scale, zero_point


def cal_scale(data, quant_type="s8"):
    """
    Calculate symmetric quantization scale (for activations/outputs).

    Computes scale factor based on the maximum absolute value in the data,
    suitable for symmetric quantization where zero-point is always 0.

    Args:
        data (torch.Tensor): Input tensor
        quant_type (str): Target quantization type ('s8' or 's16')

    Returns:
        tuple: (scale, 0)
            - scale (float): Symmetric quantization scale
            - 0: Zero-point (always 0 for symmetric quantization)

    Usage:
        Used for output activation quantization where symmetric quantization
        is preferred over asymmetric.
    """
    # Define max absolute value based on data type
    q_max = 127 if quant_type == "s8" else 32767

    # Use max absolute value for symmetric quantization
    max_abs = max(torch.abs(torch.max(data)).item(),
                  torch.abs(torch.min(data)).item())
    scale = max_abs / q_max

    return scale, 0


def quant_weight_pertensor(weight):
    """
    Quantize weights using per-tensor quantization.

    Applies a single scale factor to the entire weight tensor,
    mapping values to the range [-128, 127] for int8 quantization.

    Args:
        weight (torch.Tensor): Floating-point weight tensor

    Returns:
        tuple: (quantized_weight, scale)
            - quantized_weight (torch.IntTensor): Quantized weights (int8 range)
            - scale (float): Scale factor used for quantization

    Example:
        >>> w = torch.randn(64, 32)
        >>> qw, s = quant_weight_pertensor(w)
        >>> print(f"Scale: {s:.4f}, Range: [{qw.min()}, {qw.max()}]")
    """
    # Find global max absolute value
    max_abs = max(torch.abs(torch.max(weight)).item(),
                  torch.abs(torch.min(weight)).item())

    # Calculate scale (map max_abs to 127)
    weight_scale = max_abs / 127

    # Quantize: divide by scale and round to integer
    quantized = torch.round(weight / weight_scale).int()

    return quantized, weight_scale  # weight_scale is already a Python float


def quant_weight_perchannel(weight):
    """
    Quantize weights using per-channel quantization.

    Applies individual scale factors to each output channel (row),
    providing better accuracy when channel magnitudes vary significantly.

    Args:
        weight (torch.Tensor): Weight tensor of shape [out_channels, in_channels]

    Returns:
        tuple: (quantized_weight, scales)
            - quantized_weight (torch.IntTensor): Quantized weights
            - scales (list[float]): Per-channel scale factors

    Note:
        Per-channel quantization typically provides better accuracy than
        per-tensor for convolutional layers, at the cost of more scale
        factors to store.
    """
    scales = []
    quantized = torch.zeros_like(weight)

    # Quantize each channel independently
    for i in range(weight.shape[0]):
        channel = weight[i]

        # Find max absolute value for this channel
        max_abs = max(torch.abs(torch.max(channel)).item(),
                      torch.abs(torch.min(channel)).item())

        # Calculate channel-specific scale
        scale_i = max_abs / 127
        scales.append(scale_i)  # scale_i is already a Python float

        # Quantize this channel
        quantized[i] = torch.round(channel / scale_i).int()

    return quantized, scales

