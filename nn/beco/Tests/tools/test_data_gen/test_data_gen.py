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
BECO Test Data Generator - Main Entry Point

This script generates quantized test data for various neural network operators
used in the BECO framework. It supports the following operator types:

Supported Operators:
    - fully_connected: Fully connected layer (with pertensor/perchannel quantization)
    - convolve: Standard convolution (common/depthwise/pointwise)
    - transpose_conv: Transposed convolution (common/depthwise)
    - mat_mult: Matrix multiplication (batch_matmul/mat_mult with s16s16 support)
    - gru: Gated Recurrent Unit (unidirectional/bidirectional)
    - lstm: Long Short-Term Memory (unidirectional/bidirectional)
    - mha: Multi-Head Attention mechanism
    - pooling: Pooling operations (average/max)

Usage Examples:
    # Generate FC test data with per-channel quantization
    python test_data_gen.py --op fully_connected --data_type s16 --quant_type perchannel -t 1

    # Generate convolution test data
    python test_data_gen.py --op convolve --variant convolve_common -d s16 -t 2

    # List all available operators
    python test_data_gen.py --list

Output:
    Generated header files are saved to the specified output directory (default: out/)
"""

import argparse
import os
import sys

# Add project root to path for imports
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from fully_connected.fully_connected import generate_fully_connected
from convolve.convolve_common import generate_convolve_common
from convolve.convolve_depthwise import generate_convolve_depthwise
from convolve.convolve_pointwise import generate_convolve_pointwise
from pooling.avg_pooling import generate_avg_pooling
from pooling.max_pooling import generate_max_pooling
from transpose_conv.transpose_conv import generate_transpose_conv
from transpose_conv.transpose_depthwise_conv import generate_transpose_depthwise_conv
from mat_mult.batch_matmul import generate_batch_matmul
from mat_mult.mat_mult import generate_mat_mult
from gru.gru import generate_gru
from gru.bi_gru import generate_bi_gru
from lstm.lstm import generate_lstm
from lstm.bi_lstm import generate_bi_lstm
from mha.mha import generate_mha


# =============================================================================
# Operator Registry and Generator Mapping
# =============================================================================

# Operator registry: maps operator names to their available variants
# Format: {operator_name: [variant1, variant2, ...]}
OPERATORS = {
    # Linear layers
    'fully_connected': ['fully_connected'],

    # Convolution layers (standard and transposed)
    'convolve': ['convolve_common', 'convolve_depthwise', 'convolve_pointwise'],
    'transpose_conv': ['transpose_conv', 'transpose_depthwise_conv'],

    # Matrix operations
    'mat_mult': ['batch_matmul', 'mat_mult'],

    # Recurrent neural networks
    'gru': ['gru', 'bi_gru'],           # GRU and BiGRU
    'lstm': ['lstm', 'bi_lstm'],        # LSTM and BiLSTM

    # Attention mechanism
    'mha': ['mha'],                     # Multi-Head Attention

    # Pooling operations
    'pooling': ['avg_pooling', 'max_pooling']
}

# Generator function mapping: maps (operator, variant) tuple to generator function
# This allows dynamic dispatch based on command-line arguments
GENERATORS = {
    # Fully Connected
    ('fully_connected', 'fully_connected'): generate_fully_connected,

    # Standard Convolution
    ('convolve', 'convolve_common'): generate_convolve_common,
    ('convolve', 'convolve_depthwise'): generate_convolve_depthwise,
    ('convolve', 'convolve_pointwise'): generate_convolve_pointwise,

    # Transposed Convolution
    ('transpose_conv', 'transpose_conv'): generate_transpose_conv,
    ('transpose_conv', 'transpose_depthwise_conv'): generate_transpose_depthwise_conv,

    # Matrix Multiplication
    ('mat_mult', 'batch_matmul'): generate_batch_matmul,
    ('mat_mult', 'mat_mult'): generate_mat_mult,

    # Recurrent Networks - GRU
    ('gru', 'gru'): generate_gru,
    ('gru', 'bi_gru'): generate_bi_gru,

    # Recurrent Networks - LSTM
    ('lstm', 'lstm'): generate_lstm,
    ('lstm', 'bi_lstm'): generate_bi_lstm,

    # Attention
    ('mha', 'mha'): generate_mha,

    # Pooling
    ('pooling', 'avg_pooling'): generate_avg_pooling,
    ('pooling', 'max_pooling'): generate_max_pooling,
}


def list_operators():
    """
    Print all available operators and their variants.

    This function displays a formatted list of supported operators,
    making it easy for users to see what's available without reading
    the source code.
    """
    print("\n" + "=" * 60)
    print("BECO Test Data Generator - Available Operators")
    print("=" * 60)

    for op, variants in OPERATORS.items():
        # Format operator name with proper spacing
        op_display = f"{op:<20}"
        print(f"  {op_display}: {', '.join(variants)}")

    print("=" * 60)
    print(f"\nUsage Example:")
    print(f"  python {os.path.basename(__file__)} --op convolve --variant convolve_common -d s16 -t 1")
    print()


def build_args(args):
    """
    Build generator function arguments from parsed command-line arguments.

    This function maps the generic CLI arguments to the specific parameters
    required by each operator's generator function. It handles the complexity
    of different operators having different parameter requirements.

    Args:
        args: Parsed argparse namespace containing all CLI arguments

    Returns:
        dict: Keyword arguments suitable for passing to a generator function
    """
    common = dict(
        data_type=args.data_type,
        output_dir=args.output_dir,
        test_name=args.test_name,
        test_id=args.test_id
    )

    if args.operator == 'fully_connected':
        return {**common, 'dim_vec': args.dim_vec, 'dim_col': args.dim_col, 'quant_type': args.quant_type}

    if args.operator == 'transpose_conv':
        base_transpose = {
            **common,
            'input_ch': args.input_ch, 'input_h': args.input_h, 'input_w': args.input_w,
            'kernel_x': args.conv_kernel_x, 'kernel_y': args.conv_kernel_y,
            'stride_x': args.conv_stride_x, 'stride_y': args.conv_stride_y,
            'padding_x': args.conv_padding_x, 'padding_y': args.conv_padding_y,
            'dilation_x': args.dilation_x, 'dilation_y': args.dilation_y,
        }

        # Add output_padding only for regular transpose conv (not depthwise)
        if args.variant == 'transpose_conv':
            base_transpose.update({
                'output_ch': args.output_ch,
                'output_padding_x': args.output_padding_x,
                'output_padding_y': args.output_padding_y,
                'groups': args.groups
            })
        # For depthwise, output_ch defaults to input_ch (handled in function)

        return base_transpose

    if args.operator == 'mat_mult':
        if args.variant == 'batch_matmul':
            return {
                **common,
                'batch_size': args.batch_size,
                'lhs_rows': args.lhs_rows,
                'rhs_rows': args.rhs_rows,
                'rhs_cols': args.rhs_cols
            }
        else:  # mat_mult (Linear-based)
            return {
                **common,
                'batch_size': args.batch_size,
                'dim_vec': args.dim_vec,
                'dim_col': args.dim_col,
                'quant_type': args.quant_type
            }

    if args.operator == 'gru':
        base_gru = {
            **common,
            'frames': args.frames,
            'batch_size': args.gru_batch_size,
            'input_dim': args.input_dim,
            'hidden_dim': args.hidden_dim,
            'num_layers': args.num_layers,
            'quant_type': args.quant_type
        }
        # BiGRU uses bias=True by default, GRU uses bias=False
        if args.variant == 'bi_gru':
            pass  # Use default bias=True in generate_bi_gru
        return base_gru

    if args.operator == 'lstm':
        base_lstm = {
            **common,
            'frames': args.frames,
            'batch_size': args.gru_batch_size,
            'input_dim': args.input_dim,
            'hidden_dim': args.hidden_dim,
            'num_layers': args.num_layers,
            'quant_type': args.quant_type
        }
        # BiLSTM uses bidirectional=True
        if args.variant == 'bi_lstm':
            pass  # Use default bidirectional=True in generate_bi_lstm
        return base_lstm

    if args.operator == 'mha':
        return {
            **common,
            'seq_dim': args.seq_dim,
            'batch_size': args.mha_batch_size,
            'feature_dim': args.feature_dim,
            'num_heads': args.num_heads,
            'use_bias': args.use_bias
        }

    if args.operator == 'convolve':
        output_ch = args.output_ch if args.variant != 'convolve_depthwise' else None
        base_conv = {
            **common,
            'input_ch': args.input_ch, 'input_h': args.input_h, 'input_w': args.input_w,
            'output_ch': output_ch,
        }

        # Add kernel/stride/padding/dilation based on variant
        if args.variant != 'convolve_pointwise':
            base_conv.update({
                'kernel_x': args.conv_kernel_x, 'kernel_y': args.conv_kernel_y,
                'stride_x': args.conv_stride_x, 'stride_y': args.conv_stride_y,
                'padding_x': args.conv_padding_x, 'padding_y': args.conv_padding_y,
                'dilation_x': args.dilation_x, 'dilation_y': args.dilation_y,
            })

        # Add groups for conv_common and pointwise (depthwise uses input_ch as groups)
        if args.variant in ['convolve_common', 'convolve_pointwise']:
            base_conv['groups'] = args.groups

        return base_conv

    # Pooling parameters
    return {
        **common,
        'input_x': args.pool_input_x, 'input_y': args.pool_input_y,
        'channels': args.channels,
        'kernel_x': args.pool_kernel_x, 'kernel_y': args.pool_kernel_y,
        'stride_x': args.pool_stride_x, 'stride_y': args.pool_stride_y,
        'padding_x': args.pool_padding_x, 'padding_y': args.pool_padding_y,
    }


def parse_args():
    """
    Parse and validate command-line arguments.

    Defines all command-line arguments organized by operator type,
    with appropriate defaults, choices, and help text.

    Returns:
        argparse.Namespace: Parsed command-line arguments
    """
    parser = argparse.ArgumentParser(
        description='BECO Test Data Generator - Generate quantized test data for neural network operators',
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
        epilog='Example: python %(prog)s --op fully_connected -d s16 --quant_type perchannel -t 1'
    )

    parser.add_argument('--operator', '-op',
                        choices=list(OPERATORS.keys()),
                        help='Operator type')
    parser.add_argument('--variant', '-v',
                        help='Operator variant (required for multi-variant ops)')
    parser.add_argument('--list', '-l', action='store_true',
                        help='List available operators')
    parser.add_argument('--output_dir', '-o', default='out',
                        help='Output directory')

    # MatMul parameters
    matmul = parser.add_argument_group('Matrix Multiplication parameters')
    matmul.add_argument('--batch_size', type=int, default=2,
                        help='Batch size for batch matmul/mat_mult')
    matmul.add_argument('--lhs_rows', type=int, default=16,
                        help='Number of rows in LHS matrix (for batch_matmul)')
    matmul.add_argument('--rhs_rows', type=int, default=8,
                        help='Number of rows in RHS matrix (columns in LHS) (for batch_matmul)')
    matmul.add_argument('--rhs_cols', type=int, default=8,
                        help='Number of columns in RHS matrix (for batch_matmul)')

    # FC / MatMult parameters (shared for Linear-based operations)
    fc = parser.add_argument_group('Fully Connected / MatMult parameters')
    fc.add_argument('--dim_vec', type=int, default=16,
                    help='Input dimension (for fully_connected and mat_mult)')
    fc.add_argument('--dim_col', type=int, default=8,
                    help='Output dimension (for fully_connected) / Output columns (for mat_mult)')
    fc.add_argument('--quant_type', '-qt', default='pertensor',
                    choices=['pertensor', 'perchannel'],
                    help='Quantization type (for fully_connected and mat_mult)')

    # Convolution parameters
    conv = parser.add_argument_group('Convolution parameters')
    conv.add_argument('--input_ch', type=int, default=16)
    conv.add_argument('--input_h', type=int, default=3)
    conv.add_argument('--input_w', type=int, default=16)
    conv.add_argument('--output_ch', type=int, default=16)
    conv.add_argument('--conv_kernel_x', type=int, default=3)
    conv.add_argument('--conv_kernel_y', type=int, default=3)
    conv.add_argument('--conv_stride_x', type=int, default=1)
    conv.add_argument('--conv_stride_y', type=int, default=1)
    conv.add_argument('--conv_padding_x', type=int, default=1)
    conv.add_argument('--conv_padding_y', type=int, default=0)
    conv.add_argument('--dilation_x', type=int, default=1)
    conv.add_argument('--dilation_y', type=int, default=1)
    conv.add_argument('--groups', type=int, default=1)

    # Transpose convolution specific
    trans_conv = parser.add_argument_group('Transpose Convolution parameters')
    trans_conv.add_argument('--output_padding_x', type=int, default=0,
                            help='Output padding in x direction (for transpose conv, must be < stride or dilation)')
    trans_conv.add_argument('--output_padding_y', type=int, default=0,
                            help='Output padding in y direction (for transpose conv, must be < stride or dilation)')

    # RNN parameters (shared by GRU and LSTM)
    rnn = parser.add_argument_group('RNN parameters (GRU/LSTM)')
    rnn.add_argument('--frames', type=int, default=1,
                     help='Number of time frames for RNN')
    rnn.add_argument('--gru_batch_size', type=int, default=8,
                     help='Batch size for RNN (gru_batch_size for backward compatibility)')
    rnn.add_argument('--input_dim', type=int, default=32,
                     help='Input dimension for RNN')
    rnn.add_argument('--hidden_dim', type=int, default=32,
                     help='Hidden state dimension for RNN')
    rnn.add_argument('--num_layers', type=int, default=2,
                     help='Number of RNN layers')

    # MHA parameters
    mha = parser.add_argument_group('MHA (Multi-Head Attention) parameters')
    mha.add_argument('--seq_dim', type=int, default=8,
                     help='Sequence dimension for MHA')
    mha.add_argument('--mha_batch_size', type=int, default=2,
                     help='Batch size for MHA')
    mha.add_argument('--feature_dim', type=int, default=32,
                     help='Feature/embedding dimension for MHA')
    mha.add_argument('--num_heads', type=int, default=4,
                     help='Number of attention heads for MHA')
    mha.add_argument('--use_bias', action='store_true',
                     help='Use bias in MHA (default: False)')

    # Pooling parameters
    pool = parser.add_argument_group('Pooling parameters')
    pool.add_argument('--pool_input_x', type=int, default=8)
    pool.add_argument('--pool_input_y', type=int, default=8)
    pool.add_argument('--channels', type=int, default=64)
    pool.add_argument('--pool_kernel_x', type=int, default=2)
    pool.add_argument('--pool_kernel_y', type=int, default=2)
    pool.add_argument('--pool_stride_x', type=int, default=2)
    pool.add_argument('--pool_stride_y', type=int, default=2)
    pool.add_argument('--pool_padding_x', type=int, default=0)
    pool.add_argument('--pool_padding_y', type=int, default=0)

    # Common parameters
    parser.add_argument('--data_type', '-d', default='s8',
                        choices=['s8', 's16', 's16s16'],
                        help='Data type (s8, s16, or s16s16 for mat_mult only)')
    parser.add_argument('--test_id', '-t', type=int, default=1,
                        help='Test case ID (01, 02, ...)')
    parser.add_argument('--test_name',
                        help='Custom test case name')

    return parser.parse_args()


def main():
    """
    Main entry point for the BECO Test Data Generator.

    Orchestrates the test data generation process:
    1. Parse command-line arguments
    2. Validate operator and variant selection
    3. Build generator-specific arguments
    4. Execute the appropriate generator function
    5. Report results
    """
    args = parse_args()

    # Handle --list flag: show available operators and exit
    if args.list:
        list_operators()
        return

    # Validate that operator is specified
    if not args.operator:
        print("Error: --operator (or -op) is required")
        print("       Use --list to see all available operators")
        sys.exit(1)

    # Validate variant for operators with multiple variants
    variants = OPERATORS[args.operator]
    if len(variants) > 1 and not args.variant:
        print(f"Error: Operator '{args.operator}' requires --variant")
        print(f"       Available variants: {', '.join(variants)}")
        sys.exit(1)

    # Select variant (use first/default if only one option)
    variant = args.variant or variants[0]

    # Validate variant is valid for this operator
    if variant not in variants:
        print(f"Error: Invalid variant '{variant}' for operator '{args.operator}'")
        print(f"       Valid choices: {', '.join(variants)}")
        sys.exit(1)

    # Look up generator function
    key = (args.operator, variant)
    generator = GENERATORS.get(key)
    if not generator:
        print(f"Error: No generator registered for ({args.operator}, {variant})")
        print("       This is an internal error - please report it")
        sys.exit(1)

    # Ensure output directory exists
    os.makedirs(args.output_dir, exist_ok=True)

    # Display configuration summary
    print("\n" + "=" * 60)
    print("[BECO Test Data Generator]")
    print("=" * 60)
    print(f"  Operator : {args.operator}/{variant}")
    print(f"  Data Type: {args.data_type}")

    # Show operator-specific configuration
    if args.operator in ['fully_connected', 'gru', 'lstm']:
        print(f"  Quant Type: {args.quant_type}")
    if args.operator == 'mha':
        print(f"  Use Bias: {args.use_bias}")

    print(f"  Output Dir: {os.path.abspath(args.output_dir)}/")
    print("=" * 60 + "\n")

    # Execute generator with error handling
    try:
        output_path = generator(**build_args(args))
        print("\n" + "=" * 60)
        print("Success! Test data generated.")
        if output_path:
            print(f"Output file: {output_path}")
        print(f"Location: {os.path.abspath(args.output_dir)}/")
        print("=" * 60)
    except FileNotFoundError as e:
        print(f"\nError: File or directory not found - {e}")
        sys.exit(1)
    except ValueError as e:
        print(f"\nError: Invalid parameter value - {e}")
        sys.exit(1)
    except Exception as e:
        print(f"\nError: Generation failed - {e}")
        import traceback
        traceback.print_exc()
        sys.exit(1)


if __name__ == '__main__':
    main()
