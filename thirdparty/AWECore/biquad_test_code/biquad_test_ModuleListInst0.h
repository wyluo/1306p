/*******************************************************************************
*
********************************************************************************
*     biquad_test_ModuleListInst0.h  Created on 09-Jan-2026 11:29:18
********************************************************************************
*
*     Description:  Module list for the target
*
*     Copyright: (c) 2025 DSP Concepts, Inc. All rights reserved.
*                         3235 Kifer Road
*                         Santa Clara, CA 95054-1527
*
*******************************************************************************/
#include "AWECore.h"

#define TOTALNUMBEROFCLASSES 4

extern const UINT32 awe_modBiquadClass;
extern const UINT32 awe_modDeinterleaveClass;
extern const UINT32 awe_modInterleaveClass;
extern const UINT32 awe_modTypeConversionClass;


#define LISTOFCLASSOBJECTS \
&awe_modBiquadClass, \
&awe_modDeinterleaveClass, \
&awe_modInterleaveClass, \
&awe_modTypeConversionClass
