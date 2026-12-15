cmake_minimum_required(VERSION 3.14)
project(beco_simulator)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
# Compiler / simulator backend detection
#   GNU  : use the Verilated BECO coprocessor model (beco-sim_src). The
#          hardware-accelerated op kernels are enabled by the BECO macro.
#   MSVC : the Verilated model is not supported. The BECO macro is left
#          undefined so the op kernels fall back to the pure-loop SW
#          implementations. No simulator core library is built.
# ============================================================================
if("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
    message(STATUS "CMAKE_CXX_COMPILER_ID = ${CMAKE_CXX_COMPILER_ID}")
    message(STATUS "BECO is defined - Verilated HW simulator backend")
    add_definitions(-DBECO)
    set(BECO_SIM_BACKEND "verilated")
else()
    message(STATUS "CMAKE_CXX_COMPILER_ID = ${CMAKE_CXX_COMPILER_ID}")
    message(STATUS "BECO is NOT defined - pure-loop fallback kernels")
    # Disable the beco_init()/beco_exit() system init hook: on a host without
    # the Verilated model those symbols are not provided.
    add_definitions(-DBECO_NO_SYSTEM_INIT)
    set(BECO_SIM_BACKEND "none")
endif()

# --------------------------------------------------------------------------
# Paths
# --------------------------------------------------------------------------
SET(ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../..)

# CMSIS headers
# The real chip cmsis.h is hidden by the stub header under utils/hal
# (listed earlier in the include path). We still need the generic CMSIS
# core headers (cmsis_compiler.h / cmsis_gcc.h ...), hence keep
# platform/cmsis/inc.
SET(CMSIS_INC      ${ROOT_PATH}/platform/cmsis/inc)
SET(CMSIS_NN_INC   ${ROOT_PATH}/nn/cmsis-nn/Include)

# CMSIS-DSP layout varies across the BSPs that include this repo:
#   not split : include/cmsis_dsp exists -> DSP headers live there and the
#               sources are under platform/cmsis/DSP_Lib.
#   split     : include/cmsis_dsp is absent; DSP is its own repo, headers
#               under platform/cmsis/DSP_Lib/Include, sources under
#               platform/cmsis/DSP_Lib/Source.
if(EXISTS "${ROOT_PATH}/include/cmsis_dsp")
    SET(CMSIS_DSP_INC     ${ROOT_PATH}/include/cmsis_dsp)
    SET(CMSIS_DSP_SRC_DIR ${ROOT_PATH}/platform/cmsis/DSP_Lib)
else()
    SET(CMSIS_DSP_INC     ${ROOT_PATH}/platform/cmsis/DSP_Lib/Include
                          ${ROOT_PATH}/platform/cmsis/DSP_Lib/PrivateInclude)
    SET(CMSIS_DSP_SRC_DIR ${ROOT_PATH}/platform/cmsis/DSP_Lib/Source)
endif()

# beco headers
SET(BECO_INC          ${ROOT_PATH}/nn/beco/Include)
SET(BECO_TESTS_INC    ${ROOT_PATH}/nn/beco/Tests)
SET(BECO_SIM_UTIL_INC
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/hal
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/heap)
# Simulation entry directory (provides hwtest.h)
SET(BECO_SIM_TESTS_INC ${CMAKE_CURRENT_SOURCE_DIR}/tests)

# --------------------------------------------------------------------------
# Simulator model library (beco-sim-core)
#   Only available for the GNU (Verilator) backend.
# --------------------------------------------------------------------------
if("${BECO_SIM_BACKEND}" STREQUAL "verilated")
    add_subdirectory(beco-sim_src)
endif()

# --------------------------------------------------------------------------
# beco software library sources
#   - beco_dsp / beco_nn: all beco_dsp sources always take part in the build.
#     beco_nn keeps all of its sources on the GNU backend, but the
#     MVE-requant / NN-support files are excluded on the pure-loop backend
#     (MSVC) where they are not needed.
#   - libbeco: beco.c is excluded (it targets the real chip HAL). On the GNU
#     (Verilator) backend bias / debug / read / rotate / xor_rand64 are built;
#     read_intrinsics.c is already #include'd by read.c, so it is not compiled
#     separately. On the MSVC pure-loop backend only xor_rand64.c is used.
# --------------------------------------------------------------------------
FILE(GLOB_RECURSE BECO_DSP_SRC
     ${ROOT_PATH}/nn/beco/Source/beco_dsp/*.cpp)
FILE(GLOB_RECURSE BECO_NN_SRC
     ${ROOT_PATH}/nn/beco/Source/beco_nn/*.cpp
     ${ROOT_PATH}/nn/beco/Source/beco_nn/*.c)

if(NOT "${BECO_SIM_BACKEND}" STREQUAL "verilated")
    list(FILTER BECO_NN_SRC EXCLUDE REGEX
        "/MVERequantFunctions/|/NNSupportFunctions/")
    FILE(GLOB BECO_NN_MAT_MULT_RESTORE
         ${ROOT_PATH}/nn/beco/Source/beco_nn/NNSupportFunctions/beco_nn_mat_mult_s8.cpp
         ${ROOT_PATH}/nn/beco/Source/beco_nn/NNSupportFunctions/beco_nn_mat_mult_s16.cpp
         ${ROOT_PATH}/nn/beco/Source/beco_nn/NNSupportFunctions/beco_nn_mat_mult_s16_pc.cpp
         ${ROOT_PATH}/nn/beco/Source/beco_nn/NNSupportFunctions/beco_nn_mat_mult_s16s16.cpp)
    list(APPEND BECO_NN_SRC ${BECO_NN_MAT_MULT_RESTORE})
endif()

if("${BECO_SIM_BACKEND}" STREQUAL "verilated")
    SET(BECO_LIBBECO_SRC
        ${ROOT_PATH}/nn/beco/Source/libbeco/bias.cpp
        ${ROOT_PATH}/nn/beco/Source/libbeco/debug.cpp
        ${ROOT_PATH}/nn/beco/Source/libbeco/read.c
        ${ROOT_PATH}/nn/beco/Source/libbeco/rotate.c
        ${ROOT_PATH}/nn/beco/Source/libbeco/xor_rand64.c)
else()
    SET(BECO_LIBBECO_SRC
        ${ROOT_PATH}/nn/beco/Source/libbeco/xor_rand64.c)
endif()

# beco_test entry (C implementation)
SET(BECO_TEST_C ${ROOT_PATH}/nn/beco/Tests/beco_test.c)

# beco per-function test cases (C++ implementations)
FILE(GLOB_RECURSE BECO_TEST_CPP_SRC
    ${ROOT_PATH}/nn/beco/Tests/*.cpp)

# Simulation main entry (test.c, runs beco_test)
SET(BECO_MAIN ${CMAKE_CURRENT_SOURCE_DIR}/tests/test.c)

SET(BECO_SIM_UTIL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/utils/heap/heap_api.c)

# kws_demo test sources (recursive subdirs: mfcc / kws_demo_nn / besnet_layer)
FILE(GLOB_RECURSE BECO_KWS_SRC CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo/*.cpp)
# kws_demo include dirs
SET(BECO_KWS_INC
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo/mfcc
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo/kws_demo_nn
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/kws_demo/besnet_layer/inc)
add_definitions(-DDATA_TYPE_S16)

# --------------------------------------------------------------------------
# Executable
# --------------------------------------------------------------------------
ADD_EXECUTABLE(beco_simulator
    ${BECO_DSP_SRC}
    ${BECO_NN_SRC}
    ${BECO_LIBBECO_SRC}
    ${BECO_TEST_C}
    ${BECO_TEST_CPP_SRC}
    ${BECO_SIM_UTIL_SRC}
    ${BECO_KWS_SRC}
    ${BECO_MAIN})

TARGET_INCLUDE_DIRECTORIES(beco_simulator PRIVATE
    ${BECO_SIM_UTIL_INC}
    ${BECO_SIM_TESTS_INC}
    ${BECO_KWS_INC}
    ${BECO_INC}
    ${BECO_TESTS_INC}
    ${CMSIS_INC}
    ${CMSIS_DSP_INC}
    ${CMSIS_NN_INC})

# Enable DSP / NN functional test cases
add_definitions(-DBECO_DSP_TEST)

# --------------------------------------------------------------------------
# CMSIS reference implementation libraries
#   The beco test cases call the CMSIS-DSP / CMSIS-NN reference
#   implementations as comparison baselines. Build the full sources so
#   that all necessary symbols (and internal table dependencies) are
#   available for future tests.
#   They share the same include paths as beco_simulator.
# --------------------------------------------------------------------------

# CMSIS-NN source library (compile all Source files together so
# internal dependencies / tables are resolved)
FILE(GLOB_RECURSE CMSIS_NN_SRC
     ${ROOT_PATH}/nn/cmsis-nn/Source/*.c)
ADD_LIBRARY(cmsis-nn-src STATIC ${CMSIS_NN_SRC})
TARGET_INCLUDE_DIRECTORIES(cmsis-nn-src PRIVATE
    ${CMSIS_INC}
    ${CMSIS_DSP_INC}
    ${CMSIS_NN_INC})

# CMSIS-DSP source library (compile all Source files together)
FILE(GLOB_RECURSE CMSIS_DSP_SRC
     ${CMSIS_DSP_SRC_DIR}/*.c)
ADD_LIBRARY(cmsis-dsp-src STATIC ${CMSIS_DSP_SRC})
TARGET_INCLUDE_DIRECTORIES(cmsis-dsp-src PRIVATE
    ${CMSIS_INC}
    ${CMSIS_DSP_INC}
    ${CMSIS_DSP_INC}/PrivateInclude)

TARGET_LINK_LIBRARIES(beco_simulator PRIVATE
    cmsis-nn-src
    cmsis-dsp-src)

# Link the Verilated simulator core only on the GNU backend.
# MSVC falls back to the pure-loop kernels and needs no simulator core.
if("${BECO_SIM_BACKEND}" STREQUAL "verilated")
    target_link_libraries(beco_simulator PRIVATE beco-sim-core)
endif()

# ============================================================================
# Windows + MinGW runtime
#   Statically link the GCC C/C++ runtimes (libstdc++ / libgcc).
# ============================================================================
if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(beco_simulator PRIVATE
        -static-libgcc -static-libstdc++)
endif()
