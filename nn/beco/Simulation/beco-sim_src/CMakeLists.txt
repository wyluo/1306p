cmake_minimum_required(VERSION 3.14)

# ============================================================================
# beco-sim-core
# Verilated BECO coprocessor RTL simulation model + driver (HW interface impl).
# Composed of beco-sim.cpp (implements MRC/MCR/CDP/MCRR/MRRC_R/BECO_INIT/
# BECO_EXIT), the Vtop*.cpp files and the Verilator runtime verilated.cpp.
# ============================================================================

file(GLOB BECO_SIM_CORE_SRC
     "${CMAKE_CURRENT_SOURCE_DIR}/beco-sim.cpp"
     "${CMAKE_CURRENT_SOURCE_DIR}/Vtop*.cpp"
     "${CMAKE_CURRENT_SOURCE_DIR}/verilator/include/*.cpp")

add_library(beco-sim-core STATIC ${BECO_SIM_CORE_SRC})

# Propagate include dirs to consumers via target link usage
target_include_directories(beco-sim-core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/verilator/include)

# The Verilator model needs a higher C++ standard
set_target_properties(beco-sim-core PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED ON)