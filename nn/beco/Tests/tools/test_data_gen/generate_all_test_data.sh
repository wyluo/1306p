#!/bin/bash
# BECO Test Data Generator - Batch Generation Script
# Comprehensive test suite for validating BECO API correctness
# Usage: ./generate_all_test_data.sh

set -e

echo "============================================================"
echo "BECO Test Data Generator - Full Validation Suite"
echo "============================================================"
echo ""

# =============================================================================
# Helper function to generate 5 different shapes for each configuration
# Shapes are designed to be small but cover various edge cases:
#   Shape 1: Small aligned dimensions
#   Shape 2: Small unaligned dimensions (edge case)
#   Shape 3: Medium dimensions
#   Shape 4: Medium unaligned dimensions
#   Shape 5: Larger dimensions
# =============================================================================

run_fc_tests() {
    local data_type=$1
    local quant_type=$2
    local base_dir=$3
    local start_id=$4

    echo "  FC ${data_type} + ${quant_type}..."
    python test_data_gen.py --op fully_connected -d $data_type --quant_type $quant_type \
        --dim_vec 3 --dim_col 5 -t $(($start_id)) -o $base_dir
    python test_data_gen.py --op fully_connected -d $data_type --quant_type $quant_type \
        --dim_vec 8 --dim_col 8 -t $(($start_id+1)) -o $base_dir
    python test_data_gen.py --op fully_connected -d $data_type --quant_type $quant_type \
        --dim_vec 15 --dim_col 32 -t $(($start_id+2)) -o $base_dir
    python test_data_gen.py --op fully_connected -d $data_type --quant_type $quant_type \
        --dim_vec 33 --dim_col 15 -t $(($start_id+3)) -o $base_dir
    python test_data_gen.py --op fully_connected -d $data_type --quant_type $quant_type \
        --dim_vec 8 --dim_col 32 -t $(($start_id+4)) -o $base_dir
}

# =============================================================================
# Section 1: Fully Connected Layer
# =============================================================================
echo "[1/10] Generating Fully Connected test cases..."
echo "  S8 cases:"
run_fc_tests "s8" "pertensor" "out/fc/s8_pertensor" 1
run_fc_tests "s8" "perchannel" "out/fc/s8_perchannel" 6
echo "  S16 cases:"
run_fc_tests "s16" "pertensor" "out/fc/s16_pertensor" 1
run_fc_tests "s16" "perchannel" "out/fc/s16_perchannel" 6
echo "  ✓ FC completed (20 cases total)"
echo ""

# =============================================================================
# Section 2: Convolution - Standard (Common)
# =============================================================================
echo "[2/10] Generating Convolution (Common) test cases..."

run_conv_common_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Conv Common ${data_type}..."
    python test_data_gen.py --op convolve -v convolve_common -d $data_type -t $(($start_id)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 16 --output_ch 8 \
        --conv_kernel_x 3 --conv_kernel_y 3 --conv_stride_x 1 --conv_stride_y 1 \
        --conv_padding_x 1 --conv_padding_y 1 --dilation_x 1 --dilation_y 1 --groups 1
    python test_data_gen.py --op convolve -v convolve_common -d $data_type -t $(($start_id+1)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 15 --output_ch 8 \
        --conv_kernel_x 3 --conv_kernel_y 3 --conv_stride_x 2 --conv_stride_y 2 \
        --conv_padding_x 1 --conv_padding_y 1 --dilation_x 1 --dilation_y 1 --groups 1
    python test_data_gen.py --op convolve -v convolve_common -d $data_type -t $(($start_id+2)) -o $base_dir \
        --input_ch 8 --input_h 8 --input_w 17 --output_ch 16 \
        --conv_kernel_x 3 --conv_kernel_y 3 --conv_stride_x 1 --conv_stride_y 1 \
        --conv_padding_x 0 --conv_padding_y 0 --dilation_x 1 --dilation_y 1 --groups 1
    python test_data_gen.py --op convolve -v convolve_common -d $data_type -t $(($start_id+3)) -o $base_dir \
        --input_ch 8 --input_h 8 --input_w 19 --output_ch 16 --groups 1 \
        --conv_kernel_x 5 --conv_kernel_y 5 --conv_stride_x 2 --conv_stride_y 2 \
        --conv_padding_x 0 --conv_padding_y 0 --dilation_x 1 --dilation_y 1 --groups 1
    python test_data_gen.py --op convolve -v convolve_common -d $data_type -t $(($start_id+4)) -o $base_dir \
        --input_ch 8 --input_h 4 --input_w 21 --output_ch 8 \
        --conv_kernel_x 3 --conv_kernel_y 3 --conv_stride_x 1 --conv_stride_y 1 \
        --conv_padding_x 2 --conv_padding_y 2 --dilation_x 2 --dilation_y 2 --groups 1
}

run_conv_common_tests "s8" "out/conv/common_s8" 1
run_conv_common_tests "s16" "out/conv/common_s16" 1
echo "  ✓ Conv Common completed (10 cases per data type)"
echo ""

# =============================================================================
# Section 3: Convolution - Depthwise Separable
# =============================================================================
echo "[3/10] Generating Convolution (Depthwise) test cases..."

run_depthwise_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Depthwise ${data_type}..."
    python test_data_gen.py --op convolve -v convolve_depthwise -d $data_type -t $(($start_id)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 16

    python test_data_gen.py --op convolve -v convolve_depthwise -d $data_type -t $(($start_id+1)) -o $base_dir \
        --input_ch 4 --input_h 8 --input_w 15 --conv_kernel_x 5 --conv_kernel_y 5

    python test_data_gen.py --op convolve -v convolve_depthwise -d $data_type -t $(($start_id+2)) -o $base_dir \
        --input_ch 8 --input_h 8 --input_w 32 --conv_stride_x 2 --conv_stride_y 2

    python test_data_gen.py --op convolve -v convolve_depthwise -d $data_type -t $(($start_id+3)) -o $base_dir \
        --input_ch 8 --input_h 8 --input_w 19 --conv_kernel_x 5 --conv_kernel_y 5

    python test_data_gen.py --op convolve -v convolve_depthwise -d $data_type -t $(($start_id+4)) -o $base_dir \
        --input_ch 8 --input_h 6 --input_w 21
}

run_depthwise_tests "s8" "out/conv/depthwise_s8" 1
run_depthwise_tests "s16" "out/conv/depthwise_s16" 1
echo "  ✓ Depthwise completed (10 cases per data type)"
echo ""

# =============================================================================
# Section 4: Convolution - Pointwise (1x1 Conv)
# =============================================================================
echo "[4/10] Generating Convolution (Pointwise) test cases..."

run_pointwise_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Pointwise ${data_type}..."

    python test_data_gen.py --op convolve -v convolve_pointwise -d $data_type -t $(($start_id)) -o $base_dir \
        --input_ch 4 --output_ch 8 --input_h 8 --input_w 8
    python test_data_gen.py --op convolve -v convolve_pointwise -d $data_type -t $(($start_id+1)) -o $base_dir \
        --input_ch 7 --output_ch 16 --input_h 1 --input_w 16
    python test_data_gen.py --op convolve -v convolve_pointwise -d $data_type -t $(($start_id+2)) -o $base_dir \
        --input_ch 16 --output_ch 32 --input_h 4 --input_w 15
    python test_data_gen.py --op convolve -v convolve_pointwise -d $data_type -t $(($start_id+3)) -o $base_dir \
        --input_ch 8 --output_ch 40 --input_h 1 --input_w 19
    python test_data_gen.py --op convolve -v convolve_pointwise -d $data_type -t $(($start_id+4)) -o $base_dir \
        --input_ch 22 --output_ch 8 --input_h 3 --input_w 32
}

run_pointwise_tests "s8" "out/conv/pointwise_s8" 1
run_pointwise_tests "s16" "out/conv/pointwise_s16" 1
echo "  ✓ Pointwise completed (10 cases per data type)"
echo ""

# =============================================================================
# Section 5: Transpose Convolution (Standard)
# =============================================================================
echo "[5/10] Generating Transpose Convolution test cases..."

run_transpose_conv_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Transpose Conv ${data_type}..."

    # Shape 1: kernel=3x3, stride=1, width=13 (non-8 aligned), no output padding
    python test_data_gen.py --op transpose_conv -v transpose_conv -d $data_type -t $(($start_id)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 13 --output_ch 8

    # Shape 2: kernel=3x3, stride=2, width=15 (non-8 aligned), with output padding
    python test_data_gen.py --op transpose_conv -v transpose_conv -d $data_type -t $(($start_id+1)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 15 --output_ch 8 \
        --conv_stride_x 2 --conv_stride_y 2 --output_padding_x 1 --output_padding_y 0

    # Shape 3: kernel=5x5, stride=1, width=17 (non-8 aligned)
    python test_data_gen.py --op transpose_conv -v transpose_conv -d $data_type -t $(($start_id+2)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 17 --output_ch 8 \
        --conv_kernel_x 5 --conv_kernel_y 5

    # Shape 4: kernel=3x3, stride=2, width=19 (non-8 aligned), no output padding
    python test_data_gen.py --op transpose_conv -v transpose_conv -d $data_type -t $(($start_id+3)) -o $base_dir \
        --input_ch 8 --input_h 4 --input_w 19 --output_ch 16 \
        --conv_stride_x 2 --conv_stride_y 2

    # Shape 5: kernel=5x5, stride=2, width=21 (non-8 aligned), with output padding
    python test_data_gen.py --op transpose_conv -v transpose_conv -d $data_type -t $(($start_id+4)) -o $base_dir \
        --input_ch 8 --input_h 4 --input_w 21 --output_ch 16 \
        --conv_kernel_x 5 --conv_kernel_y 5 --conv_stride_x 2 --conv_stride_y 2 --output_padding_x 0 --output_padding_y 1
}

run_transpose_conv_tests "s8" "out/trans_conv/common_s8" 1
run_transpose_conv_tests "s16" "out/trans_conv/common_s16" 1
echo "  ✓ Transpose Conv completed (10 cases per data type)"
echo ""

# =============================================================================
# Section 6: Transpose Depthwise Convolution
# =============================================================================
echo "[6/10] Generating Transpose Depthwise Convolution test cases..."

run_transpose_depthwise_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Transpose Depthwise ${data_type}..."

    # Shape 1: kernel=3x3, stride=1, width=13 (non-8 aligned)
    python test_data_gen.py --op transpose_conv -v transpose_depthwise_conv -d $data_type -t $(($start_id)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 13

    # Shape 2: kernel=3x3, stride=2, width=15 (non-8 aligned), with output padding
    python test_data_gen.py --op transpose_conv -v transpose_depthwise_conv -d $data_type -t $(($start_id+1)) -o $base_dir \
        --input_ch 4 --input_h 4 --input_w 15 \
        --conv_stride_x 2 --conv_stride_y 2 --output_padding_x 1 --output_padding_y 1

    # Shape 3: kernel=5x5, stride=1, width=17 (non-8 aligned)
    python test_data_gen.py --op transpose_conv -v transpose_depthwise_conv -d $data_type -t $(($start_id+2)) -o $base_dir \
        --input_ch 4 --input_h 8 --input_w 17 --conv_kernel_x 5 --conv_kernel_y 5

    # Shape 4: kernel=3x3, stride=2, width=19 (non-8 aligned)
    python test_data_gen.py --op transpose_conv -v transpose_depthwise_conv -d $data_type -t $(($start_id+3)) -o $base_dir \
        --input_ch 8 --input_h 4 --input_w 19 \
        --conv_stride_x 2 --conv_stride_y 2

    # Shape 5: Different aspect ratio, width=21 (non-8 aligned)
    python test_data_gen.py --op transpose_conv -v transpose_depthwise_conv -d $data_type -t $(($start_id+4)) -o $base_dir \
        --input_ch 8 --input_h 6 --input_w 21
}

run_transpose_depthwise_tests "s8" "out/trans_conv/depthwise_s8" 1
run_transpose_depthwise_tests "s16" "out/trans_conv/depthwise_s16" 1
echo "  ✓ Transpose Depthwise completed (10 cases per data type)"
echo ""

# =============================================================================
# Section 7: Matrix Multiplication
# =============================================================================
echo "[7/10] Generating Matrix Multiplication test cases..."

run_matmult_batch_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  Batch MatMul ${data_type}..."

    # Shape 1: Small batch
    python test_data_gen.py --op mat_mult -v batch_matmul -d $data_type -t $(($start_id)) -o $base_dir \
        --batch_size 2 --lhs_rows 8 --rhs_rows 16 --rhs_cols 32

    # Shape 2: Medium batch
    python test_data_gen.py --op mat_mult -v batch_matmul -d $data_type -t $(($start_id+1)) -o $base_dir \
        --batch_size 4 --lhs_rows 16 --rhs_rows 5 --rhs_cols 16

    # Shape 3: Unaligned dims
    python test_data_gen.py --op mat_mult -v batch_matmul -d $data_type -t $(($start_id+2)) -o $base_dir \
        --batch_size 3 --lhs_rows 16 --rhs_rows 15 --rhs_cols 8

    # Shape 4: Single batch
    python test_data_gen.py --op mat_mult -v batch_matmul -d $data_type -t $(($start_id+3)) -o $base_dir \
        --batch_size 1 --lhs_rows 8 --rhs_rows 1 --rhs_cols 16

    # Shape 5: Square matrices
    python test_data_gen.py --op mat_mult -v batch_matmul -d $data_type -t $(($start_id+4)) -o $base_dir \
        --batch_size 2 --lhs_rows 16 --rhs_rows 7 --rhs_cols 32
}

run_matmult_linear_tests() {
    local data_type=$1
    local quant_type=$2
    local base_dir=$3
    local start_id=$4

    echo "  Linear MatMul ${data_type} + ${quant_type}..."

    # Shape 1: Small
    python test_data_gen.py --op mat_mult -v mat_mult -d $data_type --quant_type $quant_type -t $(($start_id)) -o $base_dir \
        --batch_size 8 --dim_vec 16 --dim_col 32

    # Shape 2: Unaligned
    python test_data_gen.py --op mat_mult -v mat_mult -d $data_type --quant_type $quant_type -t $(($start_id+1)) -o $base_dir \
        --batch_size 16 --dim_vec 15 --dim_col 24

    # Shape 3: Medium
    python test_data_gen.py --op mat_mult -v mat_mult -d $data_type --quant_type $quant_type -t $(($start_id+2)) -o $base_dir \
        --batch_size 8 --dim_vec 11 --dim_col 64

    # Shape 4: Wide
    python test_data_gen.py --op mat_mult -v mat_mult -d $data_type --quant_type $quant_type -t $(($start_id+3)) -o $base_dir \
        --batch_size 8 --dim_vec 1 --dim_col 128

    # Shape 5: Tall
    python test_data_gen.py --op mat_mult -v mat_mult -d $data_type --quant_type $quant_type -t $(($start_id+4)) -o $base_dir \
        --batch_size 16 --dim_vec 16 --dim_col 16
}

run_matmult_batch_tests "s8" "out/mat_mult/batch_s8" 1
run_matmult_batch_tests "s16" "out/mat_mult/batch_s16" 1
run_matmult_linear_tests "s16" "pertensor" "out/mat_mult/linear_s16_pertensor" 1
run_matmult_linear_tests "s16" "perchannel" "out/mat_mult/linear_s16_perchannel" 6
run_matmult_linear_tests "s16s16" "pertensor" "out/mat_mult/linear_s16s16_pertensor" 1
run_matmult_linear_tests "s8" "pertensor" "out/mat_mult/linear_s8_pertensor" 1
echo "  ✓ MatMult completed (30 cases total)"
echo ""

# =============================================================================
# Section 8: GRU / BiGRU
# =============================================================================
echo "[8/10] Generating GRU/BiGRU test cases..."

run_gru_tests() {
    local variant=$1
    local data_type=$2
    local quant_type=$3
    local base_dir=$4
    local start_id=$5

    echo "  ${variant} ${data_type} + ${quant_type}..."

    # Shape 1: Very small model
    python test_data_gen.py --op gru -v $variant -d $data_type --quant_type $quant_type -t $(($start_id)) -o $base_dir \
        --frames 1 --gru_batch_size 1 --input_dim 8 --hidden_dim 8

    # Shape 2: Small model
    python test_data_gen.py --op gru -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+1)) -o $base_dir \
        --frames 2 --gru_batch_size 4 --input_dim 8 --hidden_dim 16

    # Shape 3: Medium model
    python test_data_gen.py --op gru -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+2)) -o $base_dir \
        --frames 1 --gru_batch_size 5 --input_dim 16 --hidden_dim 32

    # Shape 4: Longer sequence
    python test_data_gen.py --op gru -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+3)) -o $base_dir \
        --frames 10 --gru_batch_size 1 --input_dim 7 --hidden_dim 3

    # Shape 5: Larger batch
    python test_data_gen.py --op gru -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+4)) -o $base_dir \
        --frames 1 --gru_batch_size 12 --input_dim 8 --hidden_dim 11
}

# GRU: both pertensor and perchannel
run_gru_tests "gru" "s16" "pertensor" "out/gru/gru_s16_pertensor" 1
run_gru_tests "gru" "s16" "perchannel" "out/gru/gru_s16_perchannel" 1

# BiGRU: only pertensor
run_gru_tests "bi_gru" "s16" "pertensor" "out/gru/bi_gru_s16_pertensor" 1
echo "  ✓ GRU/BiGRU completed (15 cases total)"
echo ""

# =============================================================================
# Section 9: LSTM / BiLSTM
# =============================================================================
echo "[9/10] Generating LSTM/BiLSTM test cases..."

run_lstm_tests() {
    local variant=$1
    local data_type=$2
    local quant_type=$3
    local base_dir=$4
    local start_id=$5

    echo "  ${variant} ${data_type} + ${quant_type}..."

    # Shape 1: Very small model
    python test_data_gen.py --op lstm -v $variant -d $data_type --quant_type $quant_type -t $(($start_id)) -o $base_dir \
        --frames 1 --gru_batch_size 1 --input_dim 6 --hidden_dim 8

    # Shape 2: Small model
    python test_data_gen.py --op lstm -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+1)) -o $base_dir \
        --frames 1 --gru_batch_size 4 --input_dim 8 --hidden_dim 16

    # Shape 3: Medium model
    python test_data_gen.py --op lstm -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+2)) -o $base_dir \
        --frames 2 --gru_batch_size 3 --input_dim 15 --hidden_dim 17

    # Shape 4: Longer sequence
    python test_data_gen.py --op lstm -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+3)) -o $base_dir \
        --frames 9 --gru_batch_size 1 --input_dim 7 --hidden_dim 8

    # Shape 5: Larger batch
    python test_data_gen.py --op lstm -v $variant -d $data_type --quant_type $quant_type -t $(($start_id+4)) -o $base_dir \
        --frames 1 --gru_batch_size 13 --input_dim 8 --hidden_dim 16
}

# LSTM: both pertensor and perchannel
run_lstm_tests "lstm" "s16" "pertensor" "out/lstm/lstm_s16_pertensor" 1
run_lstm_tests "lstm" "s16" "perchannel" "out/lstm/lstm_s16_perchannel" 1

# BiLSTM: only pertensor
run_lstm_tests "bi_lstm" "s16" "pertensor" "out/lstm/bi_lstm_s16_pertensor" 1
echo "  ✓ LSTM/BiLSTM completed (15 cases total)"
echo ""

# =============================================================================
# Section 10: MHA (Multi-Head Attention) + Pooling
# =============================================================================
echo "[10/10] Generating MHA and Pooling test cases..."

run_mha_tests() {
    local data_type=$1
    local base_dir=$2
    local start_id=$3

    echo "  MHA ${data_type}..."

    # Shape 1: Very small model (with bias)
    python test_data_gen.py --op mha -v mha -d $data_type --use_bias \
        -t $(($start_id)) -o $base_dir \
        --seq_dim 8 --mha_batch_size 1 --feature_dim 16 --num_heads 2

    # Shape 2: Small model (without bias)
    python test_data_gen.py --op mha -v mha -d $data_type \
        -t $(($start_id+1)) -o $base_dir \
        --seq_dim 8 --mha_batch_size 2 --feature_dim 32 --num_heads 4

    # Shape 3: Medium model (with bias)
    python test_data_gen.py --op mha -v mha -d $data_type --use_bias \
        -t $(($start_id+2)) -o $base_dir \
        --seq_dim 16 --mha_batch_size 2 --feature_dim 8 --num_heads 1

    # Shape 4: Longer sequence (without bias)
    python test_data_gen.py --op mha -v mha -d $data_type \
        -t $(($start_id+3)) -o $base_dir \
        --seq_dim 16 --mha_batch_size 1 --feature_dim 8 --num_heads 1

    # Shape 5: More heads (with bias)
    python test_data_gen.py --op mha -v mha -d $data_type --use_bias \
        -t $(($start_id+4)) -o $base_dir \
        --seq_dim 8 --mha_batch_size 2 --feature_dim 8 --num_heads 1
}

run_pooling_tests() {
    local variant=$1
    local data_type=$2
    local base_dir=$3
    local start_id=$4

    echo "  Pooling ${variant} ${data_type}..."

    # Shape 1: Small input, 4x4, kernel=2x2, stride=2
    python test_data_gen.py --op pooling -v $variant -d $data_type -t $(($start_id)) -o $base_dir \
        --channels 8 --pool_input_x 4 --pool_input_y 4

    # Shape 2: Non-square kernel 3x1, width=15 (non-8 aligned), height=1
    python test_data_gen.py --op pooling -v $variant -d $data_type -t $(($start_id+1)) -o $base_dir \
        --channels 8 --pool_input_x 15 --pool_input_y 1 --pool_kernel_x 3 --pool_kernel_y 1 \
        --pool_stride_x 1 --pool_stride_y 1

    # Shape 3: Medium input with padding, width=9 (non-8 aligned), kernel=3x3, stride=1
    python test_data_gen.py --op pooling -v $variant -d $data_type -t $(($start_id+2)) -o $base_dir \
        --channels 8 --pool_input_x 9 --pool_input_y 8 --pool_kernel_x 3 --pool_kernel_y 3 \
        --pool_stride_x 1 --pool_stride_y 1 --pool_padding_x 1 --pool_padding_y 1

    # Shape 4: Global pooling-like, 1x1 input, kernel=1x1
    python test_data_gen.py --op pooling -v $variant -d $data_type -t $(($start_id+3)) -o $base_dir \
        --channels 64 --pool_input_x 1 --pool_input_y 1 --pool_kernel_x 1 --pool_kernel_y 1 --pool_stride_x 1 --pool_stride_y 1
}

# MHA tests (bias and nobias mixed in each data type)
run_mha_tests "s16" "out/mha/s16" 1
run_mha_tests "s8" "out/mha/s8" 1

# Pooling tests
for variant in avg_pooling max_pooling; do
    run_pooling_tests "$variant" "s8" "out/pooling/${variant}_s8" 1
    run_pooling_tests "$variant" "s16" "out/pooling/${variant}_s16" 1
done
echo "  ✓ MHA and Pooling completed (26 cases total)"
echo ""

# =============================================================================
# Summary
# =============================================================================
echo "============================================================"
echo "Test Data Generation Complete!"
echo "============================================================"
echo ""
echo "Summary of generated test cases:"
echo "  [1]  Fully Connected        : 20 cases (S8/S16 × pertensor/perchannel × 5 shapes)"
echo "  [2]  Convolution (Common)   : 10 cases (S8/S16 × 5 shapes with various params)"
echo "  [3]  Convolution (Depthwise): 10 cases (S8/S16 × 5 shapes × kernel 3×3/5×5)"
echo "  [4]  Convolution (Pointwise): 10 cases (S8/S16 × 5 shapes with channel variations)"
echo "  [5]  Transpose Conv         : 10 cases (S8/S16 × 5 shapes with kernel/stride/padding)"
echo "  [6]  Transpose Depthwise    : 10 cases (S8/S16 × 5 shapes)"
echo "  [7]  Matrix Multiplication  : 30 cases (Batch: S8/S16 × 5; Linear: S16/S16S16/S8 × pertensor/perchannel × 5)"
echo "  [8]  GRU / BiGRU            : 15 cases (GRU: S16 × pertensor/perchannel × 5; BiGRU: S16 × pertensor × 5)"
echo "  [9]  LSTM / BiLSTM          : 15 cases (LSTM: S16 × pertensor/perchannel × 5; BiLSTM: S16 × pertensor × 5)"
echo "  [10] MHA + Pooling          : 26 cases (MHA: S8/S16 × 5 shapes with mixed bias; Pooling: Avg/Max × S8/S16 × 4 shapes)"
echo ""
echo "Total: 166 test cases"
echo ""
echo "Output directories:"
total_files=0
total_size=0
for dir in out/*/; do
    if [ -d "$dir" ]; then
        count=$(find "$dir" -name "*.h" 2>/dev/null | wc -l)
        if [ $count -gt 0 ]; then
            size=$(du -sb "$dir" 2>/dev/null | cut -f1)
            size_mb=$(echo "scale=2; $size / 1048576" | bc)
            printf "  %-45s %3d files (%.2f MB)\n" "${dir}" "$count" "$size_mb"
            total_files=$((total_files + count))
            total_size=$((total_size + size))
        fi
    fi
done
total_size_mb=$(echo "scale=2; $total_size / 1048576" | bc)
echo ""
echo "Grand Total: ${total_files} files (${total_size_mb} MB)"
echo ""
echo "============================================================"
echo "All done! Ready for BECO API validation."
echo "============================================================"
