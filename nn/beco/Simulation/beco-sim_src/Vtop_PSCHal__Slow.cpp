// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop_PSCHal.h"
#include "Vtop_PS5lFc.h"

//==========

VL_CTOR_IMP(Vtop_PSCHal) {
    // Reset internal values
    // Reset structure values
    PSxCDs();
}

void Vtop_PSCHal::PSifIT(Vtop_PS5lFc* vlSymsp, bool first) {
    if (false && first) {}  // Prevent unused
    this->__VlSymsp = vlSymsp;
    if (false && this->__VlSymsp) {}  // Prevent unused
}

Vtop_PSCHal::~Vtop_PSCHal() {
}

void Vtop_PSCHal::PSQKR9(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSQKR9\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)(vlTOPp->PSPAAT));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 1U)));
    }
}

void Vtop_PSCHal::PSO63Y(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSO63Y\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 2U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 3U)));
    }
}

void Vtop_PSCHal::PSSL7y(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSSL7y\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 4U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 5U)));
    }
}

void Vtop_PSCHal::PSqmW3(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSqmW3\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 6U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 7U)));
    }
}

void Vtop_PSCHal::PSk3Y0(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSk3Y0\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 8U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 9U)));
    }
}

void Vtop_PSCHal::PSbTfB(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSbTfB\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xaU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xbU)));
    }
}

void Vtop_PSCHal::PSMoAk(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSMoAk\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xcU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xdU)));
    }
}

void Vtop_PSCHal::PSB1vs(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSB1vs\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xeU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xfU)));
    }
}

void Vtop_PSCHal::PSln23(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSln23\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x10U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x11U)));
    }
}

void Vtop_PSCHal::PSGAOU(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSGAOU\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x12U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x13U)));
    }
}

void Vtop_PSCHal::PSsWpA(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSsWpA\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x14U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x15U)));
    }
}

void Vtop_PSCHal::PSAIAT(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSAIAT\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x16U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x17U)));
    }
}

void Vtop_PSCHal::PSjeep(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSjeep\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x18U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x19U)));
    }
}

void Vtop_PSCHal::PSydOc(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSydOc\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1bU)));
    }
}

void Vtop_PSCHal::PSAtzc(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSAtzc\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1dU)));
    }
}

void Vtop_PSCHal::PSoADH(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSoADH\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1fU)));
    }
}

void Vtop_PSCHal::PSdZOo(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSdZOo\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x20U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x21U)));
    }
}

void Vtop_PSCHal::PSTC8m(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSTC8m\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x22U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x23U)));
    }
}

void Vtop_PSCHal::PSRXzH(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSRXzH\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x24U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x25U)));
    }
}

void Vtop_PSCHal::PS8st3(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS8st3\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x26U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x27U)));
    }
}

void Vtop_PSCHal::PSmKbq(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSmKbq\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x28U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x29U)));
    }
}

void Vtop_PSCHal::PSWMTQ(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSWMTQ\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2bU)));
    }
}

void Vtop_PSCHal::PSt1xV(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSt1xV\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2dU)));
    }
}

void Vtop_PSCHal::PSMAYP(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSMAYP\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2fU)));
    }
}

void Vtop_PSCHal::PSyPqy(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSyPqy\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x30U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x31U)));
    }
}

void Vtop_PSCHal::PS9g96(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS9g96\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x32U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x33U)));
    }
}

void Vtop_PSCHal::PSrErL(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSrErL\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x34U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x35U)));
    }
}

void Vtop_PSCHal::PSinoK(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSinoK\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x36U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x37U)));
    }
}

void Vtop_PSCHal::PSk8ek(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSk8ek\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x38U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x39U)));
    }
}

void Vtop_PSCHal::PSaJLq(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSaJLq\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3bU)));
    }
}

void Vtop_PSCHal::PSybtx(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSybtx\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3dU)));
    }
}

void Vtop_PSCHal::PSbFuC(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSbFuC\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3fU)));
    }
}

void Vtop_PSCHal::PSxCDs() {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSxCDs\n"); );
    // Body
    PSy21q = 0;
    PSm25r = 0;
    PSFwbU = 0;
    PS6RFC = 0;
    PSBOMu = 0;
    PSvbmJ = 0;
    PSBVB1 = 0;
    PSlq5s = 0;
    PSpVVt = 0;
    PS0nsT = 0;
    PSJpTD = 0;
    PSDrcB = 0;
}
