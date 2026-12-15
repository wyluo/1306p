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

#pragma once

#include <stdint.h>
#include <stdlib.h>

#define BECO_INIT()
#define BECO_EXIT(n)

typedef enum
{
    BECO_OK             =  0,        /**< No error */
    BECO_ARGUMENT_ERROR = -1,        /**< One or more arguments are incorrect */
    BECO_LENGTH_ERROR   = -2,        /**< Length of data buffer is incorrect */
    BECO_SIZE_MISMATCH  = -3,        /**< Size of matrices is not compatible with the operation */
    BECO_NANINF         = -4,        /**< Not-a-number (NaN) or infinity is generated */
    BECO_SINGULAR       = -5,        /**< Input matrix is singular and cannot be inverted */
} beco_state;


#ifdef __cplusplus
#define BECO_C_DECLARATIONS_START extern "C" {
#define BECO_C_DECLARATIONS_END   }
#else
#define BECO_C_DECLARATIONS_START
#define BECO_C_DECLARATIONS_END
#endif

#define Q7_SHIFT   7
#define Q15_SHIFT 15

typedef int32_t  q31_t;
typedef int16_t  q15_t;
typedef int8_t   q7_t;

typedef uint32_t p31_t;
typedef uint16_t p15_t;
typedef uint8_t  p7_t;

#define q_round(shift) (shift > 0? (1 << (shift-1)): 0)
#define q7_sat(v)      ((v) > INT8_MAX?  INT8_MAX:  (v) < INT8_MIN?  INT8_MIN: (v))
#define q15_sat(v)     ((v) > INT16_MAX? INT16_MAX: (v) < INT16_MIN? INT16_MIN: (v))
#define p7_sat(v)      ((v) > UINT8_MAX?  UINT8_MAX:  (v) < 0? 0: (v))
#define p15_sat(v)     ((v) > UINT16_MAX? UINT16_MAX: (v) < 0? 0: (v))

#define FLOAT_TO_Q(f, T, N) ((T) roundf(scalbnf(f, N)))

#define P7(f)   FLOAT_TO_Q(f, p7_t, Q7_SHIFT)
#define P15(f)  FLOAT_TO_Q(f, p15_t, Q15_SHIFT)
#define Q7(f)   FLOAT_TO_Q(f, q7_t, Q7_SHIFT)
#define Q15(f)  FLOAT_TO_Q(f, q15_t, Q15_SHIFT)

#define Q7_TO_FLOAT(i)  ((i)*(1.f/(INT8_MAX   + 1)))
#define Q15_TO_FLOAT(i) ((i)*(1.f/(INT16_MAX  + 1)))
#define Q31_TO_FLOAT(i) ((i)*(-1.f/INT32_MIN))  // avoid positive overflow: -1./-2147483648
#define P7_TO_FLOAT(i)  ((i)*(2.f/(UINT8_MAX  + 1)))
#define P15_TO_FLOAT(i) ((i)*(2.f/(UINT16_MAX + 1)))
