# BECO Test Data Generator

Generate quantized test data (C header format) for BECO framework operators.

## Python Dependencies

```
torch >= 1.9.0
numpy >= 1.19.0
thop >= 0.0.31
```

## Quick Start

```bash
# List all operators
python test_data_gen.py --list

# Generate test data
python test_data_gen.py --op fully_connected -d s16 --quant_type pertensor -t 1

# Batch generate all test cases
./generate_all_test_data.sh
```

## Global Parameters

| Parameter | Description | Default |
|-----------|-------------|---------|
| `-d, --data_type` | Data type: `s8`, `s16`, `s16s16` (mat_mult only) | s8 |
| `-t, --test_id` | Test ID (1-99) | 1 |
| `-o, --output_dir` | Output directory | out |
| `--test_name` | Custom name prefix | - |

---

## Operator Parameters

### 1. Fully Connected (`--op fully_connected`)

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--dim_vec` | 16 | Input dimension |
| `--dim_col` | 8 | Output dimension |
| `--quant_type` | pertensor | Quantization: `pertensor` / `perchannel` |

```bash
python test_data_gen.py --op fully_connected -d s16 --quant_type perchannel --dim_vec 128 --dim_col 64 -t 1
```

### 2. Convolution (`--op convolve -v <VARIANT>`)

**Variants**: `convolve_common`, `convolve_depthwise`, `convolve_pointwise`

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--input_ch` | 16 | Input channels |
| `--input_h` | 3 | Input height |
| `--input_w` | 16 | **Input width** (recommended non-8 aligned: 13,15,17,19,21) |
| `--output_ch` | 16 | Output channels (**must be multiple of 8**) |
| `--conv_kernel_x/y` | 3 | Kernel size (1,3,5,7) |
| `--conv_stride_x/y` | 1 | Stride (1,2) |
| `--conv_padding_x/y` | 1/0 | Padding (0-3) |
| `--dilation_x/y` | 1 | Dilation (1,2) |
| `--groups` | 1 | Groups (depthwise auto-set to input_ch) |

**Pointwise special**: Auto-use kernel=1, no need to specify kernel/stride/padding/dilation

```bash
# Standard convolution
python test_data_gen.py --op convolve -v convolve_common -d s16 -t 1 \
    --input_ch 8 --input_h 4 --input_w 13 --output_ch 16

# Depthwise convolution
python test_data_gen.py --op convolve -v convolve_depthwise -d s16 -t 2 \
    --input_ch 16 --input_h 8 --input_w 17 --conv_kernel_x 5

# Pointwise convolution (1x1)
python test_data_gen.py --op convolve -v convolve_pointwise -d s8 -t 3 \
    --input_ch 32 --input_w 15 --output_ch 64
```

### 3. Transpose Convolution (`--op transpose_conv -v <VARIANT>`)

**Variants**: `transpose_conv`, `transpose_depthwise_conv`

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--input_ch/h/w` | 16/3/16 | Input dimensions (width recommended non-8 aligned) |
| `--output_ch` | 16 | Output channels (common only) |
| `--conv_kernel_x/y` | 3 | Kernel size |
| `--conv_stride_x/y` | 1 | Stride |
| `--output_padding_x/y` | 0 | **Output padding** (< stride) |

```bash
python test_data_gen.py --op transpose_conv -v transpose_conv -d s16 -t 1 \
    --input_ch 4 --input_h 4 --input_w 13 --output_ch 8

# Using output_padding requires stride=2
python test_data_gen.py --op transpose_conv -v transpose_conv -d s16 -t 2 \
    --input_ch 4 --input_h 4 --input_w 15 --output_ch 8 \
    --conv_stride_x 2 --output_padding_x 1
```

### 4. Matrix Multiplication (`--op mat_mult -v <VARIANT>`)

**Variants**: `batch_matmul`, `mat_mult`

#### Batch MatMul

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--batch_size` | 2 | Batch size |
| `--lhs_rows` | 16 | Left matrix rows (M) |
| `--rhs_rows` | 8 | Right matrix rows / Left matrix cols (K) |
| `--rhs_cols` | 8 | Right matrix columns (N) |

#### MatMult (Linear)

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--dim_vec` | 16 | Input dimension |
| `--dim_col` | 8 | Output dimension |
| `--quant_type` | pertensor | `pertensor` / `perchannel` |
| `--data_type` | s8 | Supports `s16s16` dual-S16 mode |

```bash
# Batch MatMul
python test_data_gen.py --op mat_mult -v batch_matmul -d s16 -t 1 \
    --batch_size 4 --lhs_rows 32 --rhs_rows 64 --rhs_cols 16

# Linear + S16S16
python test_data_gen.py --op mat_mult -v mat_mult -d s16s16 --quant_type pertensor -t 2 \
    --dim_vec 256 --dim_col 128
```

### 5. GRU / BiGRU (`--op gru -v <VARIANT>`)

**Variants**: `gru`, `bi_gru`

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--frames` | 10 | Sequence length |
| `--gru_batch_size` | 8 | Batch size |
| `--input_dim` | 32 | Input dimension |
| `--hidden_dim` | 32 | Hidden dimension |
| `--num_layers` | 2 | Number of layers |
| `--quant_type` | pertensor | `pertensor` / `perchannel` |

**Notes**: Fixed output_scale=0.000030517578125; BiGRU output dimension is doubled

```bash
python test_data_gen.py --op gru -v gru -d s16 --quant_type pertensor -t 1 \
    --frames 20 --gru_batch_size 4 --input_dim 64 --hidden_dim 128

python test_data_gen.py --op gru -v bi_gru -d s16 --quant_type perchannel -t 2 \
    --frames 15 --gru_batch_size 2 --input_dim 32 --hidden_dim 64
```

### 6. LSTM / BiLSTM (`--op lstm -v <VARIANT>`)

**Variants**: `lstm`, `bi_lstm`

Same parameters as GRU.

**Notes**: Has cell state compared to GRU; BiLSTM separates forward/backward weights

```bash
python test_data_gen.py --op lstm -v lstm -d s16 --quant_type pertensor -t 1 \
    --frames 25 --gru_batch_size 4 --input_dim 64 --hidden_dim 128
```

### 7. MHA (`--op mha -v mha`)

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--seq_dim` | 8 | Sequence length |
| `--mha_batch_size` | 2 | Batch size |
| `--feature_dim` | 32 | Feature dimension (**must be divisible by num_heads**) |
| `--num_heads` | 4 | Number of attention heads |
| `--use_bias` | False | Use bias or not |

```bash
python test_data_gen.py --op mha -v mha -d s16 --use_bias -t 1 \
    --seq_dim 16 --mha_batch_size 4 --feature_dim 64 --num_heads 8
```

### 8. Pooling (`--op pooling -v <VARIANT>`)

**Variants**: `avg_pooling`, `max_pooling`

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--pool_input_x/y` | 8 | Input width/height (**recommended non-8 aligned**) |
| `--channels` | 64 | Channels |
| `--pool_kernel_x/y` | 2 | Pooling window (1-5) |
| `--pool_stride_x/y` | 2 | Stride (1-3) |
| `--pool_padding_x/y` | 0 | Padding (0-2) |

```bash
python test_data_gen.py --op pooling -v avg_pooling -d s16 -t 1 \
    --pool_input_x 13 --pool_input_y 13 --channels 16

python test_data_gen.py --op pooling -v max_pooling -d s16 -t 2 \
    --pool_input_x 15 --pool_input_y 15 --channels 32 --pool_kernel_x 3 --pool_kernel_y 3
```

---

## Output Format

**Naming convention**: `{operator}_{data_type}[_{quant_type}]_test{id}.h`

Examples:
- `fully_connected_s16_pertensor_test01.h`
- `convolve_common_s8_test02.h`
- `bi_gru_s16_pertensor_test05.h`
- `mha_s8_test03.h`

**File content**:
```c
#pragma once
#include <stdint.h>

// Config macros
#define NAME_BATCH_SIZE 2
#define NAME_INPUT_DIM 32

// Quantization params
#define NAME_MULTIPLIER 1234567890
#define NAME_SHIFT -12

// Weight and input data
const int8_t name_weights[] = { ... };
const int32_t name_bias[] = { ... };
const int16_t name_input[] = { ... };

/* Reference output */
```

---

## Batch Generation

Run `./generate_all_test_data.sh` to generate the complete test suite:

- **Total**: 166 test cases (156 files, ~2.45 MB)
- **Coverage**: S8/S16 × various parameter combinations × 5 different shapes
- **Directory structure**: Organized by `data_type` and `quant_type`

```
Output directories:
  out/conv/                                      30 files (0.54 MB)
  out/fc/                                        20 files (0.08 MB)
  out/gru/                                       15 files (0.39 MB)
  out/lstm/                                      15 files (0.37 MB)
  out/mat_mult/                                  30 files (0.27 MB)
  out/mha/                                       10 files (0.11 MB)
  out/pooling/                                   16 files (0.06 MB)
  out/trans_conv/                                20 files (0.39 MB)

Grand Total: 156 files (2.25 MB)
```
