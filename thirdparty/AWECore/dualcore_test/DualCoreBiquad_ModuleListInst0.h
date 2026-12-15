/*******************************************************************************
*
********************************************************************************
*     DualCoreBiquad_ModuleListInst0.h  Created on 04-Aug-2026 17:27:59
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

#define TOTALNUMBEROFCLASSES 5

extern const UINT32 awe_modBiquadClass;
extern const UINT32 awe_modFifoInV3Class;
extern const UINT32 awe_modFifoOutV3Class;
extern const UINT32 awe_modSinkClass;
extern const UINT32 awe_modTypeConversionClass;


#define LISTOFCLASSOBJECTS \
&awe_modBiquadClass, \
&awe_modFifoInV3Class, \
&awe_modFifoOutV3Class, \
&awe_modSinkClass, \
&awe_modTypeConversionClass
