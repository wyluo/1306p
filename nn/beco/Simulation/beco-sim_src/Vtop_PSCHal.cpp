// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop_PSCHal.h"
#include "Vtop_PS5lFc.h"

//==========

VL_INLINE_OPT void Vtop_PSCHal::PShsPX(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PShsPX\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSpVVt = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PS0nsT));
    this->PSJpTD = ((IData)(vlTOPp->PSHOUj) & (IData)(this->PSDrcB));
}

VL_INLINE_OPT void Vtop_PSCHal::PSgHXp(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSgHXp\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSBVB1 = ((IData)(vlTOPp->rst_n) ? (IData)(vlTOPp->PS4xrl)
                     : 0U);
    this->PSvbmJ = ((0xffffffff00000000ULL & this->PSvbmJ) 
                    | (IData)((IData)(this->PSBVB1)));
}

VL_INLINE_OPT void Vtop_PSCHal::PSn7mx(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSn7mx\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    this->PSlq5s = ((IData)(vlTOPp->rst_n) ? (IData)(
                                                     (vlTOPp->PS4xrl 
                                                      >> 0x20U))
                     : 0U);
    this->PSvbmJ = ((0xffffffffULL & this->PSvbmJ) 
                    | ((QData)((IData)(this->PSlq5s)) 
                       << 0x20U));
}

VL_INLINE_OPT void Vtop_PSCHal::PSAykH(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSAykH\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)(vlTOPp->PSPAAT));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 1U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSE9rA(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSE9rA\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 2U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 3U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSfWAu(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSfWAu\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 4U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 5U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSgvEq(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSgvEq\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 6U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 7U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSJxcI(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSJxcI\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 8U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 9U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSnzys(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSnzys\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xaU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xbU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSANyC(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSANyC\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xcU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xdU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PScAdh(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PScAdh\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xeU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0xfU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS2vZm(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS2vZm\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x10U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x11U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSiVoU(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSiVoU\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x12U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x13U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSmkNa(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSmkNa\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x14U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x15U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSQsPU(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSQsPU\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x16U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x17U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS3BwG(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS3BwG\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x18U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x19U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSkwcd(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSkwcd\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1bU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSVxxt(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSVxxt\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1dU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSRnHk(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSRnHk\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x1fU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSnrTy(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSnrTy\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x20U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x21U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSQAJC(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSQAJC\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x22U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x23U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PScPAX(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PScPAX\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x24U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x25U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSpBt5(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSpBt5\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x26U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x27U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSebia(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSebia\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x28U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x29U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSEBpH(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSEBpH\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2bU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSqa6q(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSqa6q\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2dU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS61BZ(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS61BZ\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x2fU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSeRkU(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSeRkU\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x30U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x31U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSMSqC(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSMSqC\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x32U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x33U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS4xTV(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS4xTV\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x34U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x35U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSQgyF(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSQgyF\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x36U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x37U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSGhSE(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSGhSE\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x38U)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x39U)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS73nT(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS73nT\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3aU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3bU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PSEN5C(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PSEN5C\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3cU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3dU)));
    }
}

VL_INLINE_OPT void Vtop_PSCHal::PS1hwC(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+              Vtop_PSCHal::PS1hwC\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PS0nsT = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3eU)));
    }
    if ((1U & (~ (IData)(vlTOPp->PSHOUj)))) {
        this->PSDrcB = (1U & (IData)((vlTOPp->PSPAAT 
                                      >> 0x3fU)));
    }
}
