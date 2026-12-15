// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop.h"
#include "Vtop_PS5lFc.h"

//==========

void Vtop::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtop::eval\n"); );
    Vtop_PS5lFc* __restrict vlSymsp = this->__VlSymsp;  // Setup global symbol table
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
#ifdef VL_DEBUG
    // Debug assertions
    PSD0Kj();
#endif  // VL_DEBUG
    // Initialize
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) PS2CfL(vlSymsp);
    // Evaluate till stable
    int __VclockLoop = 0;
    QData __Vchange = 1;
    do {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Clock loop\n"););
        PSNNQB(vlSymsp);
        if (VL_UNLIKELY(++__VclockLoop > 100)) {
            // About to fail, so enable debug to see what's not settling.
            // Note you must run make with OPT=-DVL_DEBUG for debug prints.
            int __Vsaved_debug = Verilated::debug();
            Verilated::debug(1);
            __Vchange = PSzXgP(vlSymsp);
            Verilated::debug(__Vsaved_debug);
            VL_FATAL_MT("PSsQtg", 1, "",
                "Verilated model didn't converge\n"
                "- See DIDNOTCONVERGE in the Verilator manual");
        } else {
            __Vchange = PSzXgP(vlSymsp);
        }
    } while (VL_UNLIKELY(__Vchange));
}

void Vtop::PS2CfL(Vtop_PS5lFc* __restrict vlSymsp) {
    vlSymsp->__Vm_didInit = true;
    PSraei(vlSymsp);
    // Evaluate till stable
    int __VclockLoop = 0;
    QData __Vchange = 1;
    do {
        PSt97R(vlSymsp);
        PSNNQB(vlSymsp);
        if (VL_UNLIKELY(++__VclockLoop > 100)) {
            // About to fail, so enable debug to see what's not settling.
            // Note you must run make with OPT=-DVL_DEBUG for debug prints.
            int __Vsaved_debug = Verilated::debug();
            Verilated::debug(1);
            __Vchange = PSzXgP(vlSymsp);
            Verilated::debug(__Vsaved_debug);
            VL_FATAL_MT("PSsQtg", 1, "",
                "Verilated model didn't DC converge\n"
                "- See DIDNOTCONVERGE in the Verilator manual");
        } else {
            __Vchange = PSzXgP(vlSymsp);
        }
    } while (VL_UNLIKELY(__Vchange));
}

VL_INLINE_OPT void Vtop::PSOk7C(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSOk7C\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    CData PSjpFE;
    CData PSY2ip;
    CData PSqvCC;
    CData PSixTE;
    CData PSLAPs;
    CData PSSl1R;
    CData PSkrqm;
    CData PShdL4;
    IData PSiUpB;
    QData PST7UM;
    // Body
    PSjpFE = vlTOPp->PSXauw;
    PSqvCC = 0U;
    PSixTE = 0U;
    PSLAPs = vlTOPp->PSmXox;
    PSkrqm = 0U;
    PShdL4 = 0U;
    if (vlTOPp->rst_n) {
        if (((IData)(vlTOPp->PS0GMK) ^ (IData)(vlTOPp->PSpwYx))) {
            vlTOPp->PSDupz = vlTOPp->PS0GMK;
        }
    } else {
        vlTOPp->PSDupz = 0U;
    }
    if (vlTOPp->rst_n) {
        if (((IData)(vlTOPp->PS0GMK) ^ (IData)(vlTOPp->PSpwYx))) {
            vlTOPp->PS1Kze = vlTOPp->PSpwYx;
        }
    } else {
        vlTOPp->PS1Kze = 1U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PS0GMK) {
            PSjpFE = (7U & ((IData)(1U) + (IData)(vlTOPp->PSXauw)));
        }
    } else {
        PSjpFE = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PSpwYx) {
            vlTOPp->PSfoh3 = (7U & ((IData)(1U) + (IData)(vlTOPp->PSfoh3)));
        }
    } else {
        vlTOPp->PSfoh3 = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PS0GMK) {
            PSiUpB = ((IData)(vlTOPp->PS0GMK) ? vlTOPp->PSEm2f
                       : 0U);
            PSqvCC = 1U;
            PSY2ip = vlTOPp->PSXauw;
        }
    } else {
        PSixTE = 1U;
    }
    if (vlTOPp->rst_n) {
        if (((IData)(vlTOPp->PSA91X) ^ (IData)(vlTOPp->PS72Op))) {
            vlTOPp->PS8b2k = vlTOPp->PS72Op;
        }
    } else {
        vlTOPp->PS8b2k = 1U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PS72Op) {
            vlTOPp->PSIBIl = (7U & ((IData)(1U) + (IData)(vlTOPp->PSIBIl)));
        }
    } else {
        vlTOPp->PSIBIl = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PSA91X) {
            PSLAPs = (7U & ((IData)(1U) + (IData)(vlTOPp->PSmXox)));
        }
    } else {
        PSLAPs = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PSA91X) {
            PST7UM = vlTOPp->PS9NdB;
            PSkrqm = 1U;
            PSSl1R = vlTOPp->PSmXox;
        }
    } else {
        PShdL4 = 1U;
    }
    if (PSqvCC) {
        vlTOPp->PSufwk[PSY2ip] = PSiUpB;
    }
    if (PSixTE) {
        vlTOPp->PSufwk[0U] = 0U;
        vlTOPp->PSufwk[1U] = 0U;
        vlTOPp->PSufwk[2U] = 0U;
        vlTOPp->PSufwk[3U] = 0U;
        vlTOPp->PSufwk[4U] = 0U;
        vlTOPp->PSufwk[5U] = 0U;
        vlTOPp->PSufwk[6U] = 0U;
        vlTOPp->PSufwk[7U] = 0U;
    }
    vlTOPp->PSXauw = PSjpFE;
    vlTOPp->PSmXox = PSLAPs;
    if (PSkrqm) {
        vlTOPp->PSAfRr[PSSl1R] = PST7UM;
    }
    if (PShdL4) {
        vlTOPp->PSAfRr[0U] = 0ULL;
        vlTOPp->PSAfRr[1U] = 0ULL;
        vlTOPp->PSAfRr[2U] = 0ULL;
        vlTOPp->PSAfRr[3U] = 0ULL;
        vlTOPp->PSAfRr[4U] = 0ULL;
        vlTOPp->PSAfRr[5U] = 0ULL;
        vlTOPp->PSAfRr[6U] = 0ULL;
        vlTOPp->PSAfRr[7U] = 0ULL;
    }
    vlTOPp->PSA55S = ((IData)(vlTOPp->PSfoh3) == (IData)(vlTOPp->PSXauw));
    vlTOPp->PS72Op = ((IData)(vlTOPp->rst_n) & (IData)(vlTOPp->PSpwYx));
    vlTOPp->PSA91X = ((IData)(vlTOPp->rst_n) & (IData)(vlTOPp->PS0GMK));
    vlTOPp->PStyll = ((IData)(vlTOPp->PSA55S) & (IData)(vlTOPp->PS1Kze));
}

VL_INLINE_OPT void Vtop::PSJVDg(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSJVDg\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    if (vlTOPp->bypass_cmd_buffer_i) {
        vlTOPp->PSU5QH = 0U;
        vlTOPp->PSIxPC = 0U;
        vlTOPp->PSTYKg = 0U;
        vlTOPp->PSrHSk = 0U;
        vlTOPp->PSd5Zh = 0U;
        vlTOPp->PSUDpA = 0U;
        vlTOPp->PSapX5 = 0U;
        vlTOPp->PS7C2U = 0U;
    } else {
        vlTOPp->PSU5QH = (1U & (IData)(vlTOPp->CPVALID));
        vlTOPp->PSIxPC = (1U & (IData)(vlTOPp->CPSIZE));
        vlTOPp->PSTYKg = (0xfffU & (IData)(vlTOPp->CPREGS));
        vlTOPp->PSrHSk = (0x1ffU & (IData)(vlTOPp->CPOPC));
        vlTOPp->PSd5Zh = (7U & (IData)(vlTOPp->CPNUM));
        vlTOPp->PSUDpA = (1U & (IData)(vlTOPp->CPMRC));
        vlTOPp->PSapX5 = (1U & (IData)(vlTOPp->CPCDP));
        vlTOPp->PS7C2U = (1U & (IData)(vlTOPp->CPMCR));
    }
    vlTOPp->PSHOUj = ((IData)(vlTOPp->clk) & (IData)(vlTOPp->PSMx7r));
    vlTOPp->PS9NdB = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                       ? 0ULL : vlTOPp->CPWDATA);
    vlTOPp->PSmG0j = (((0U == (IData)(vlTOPp->PSd5Zh)) 
                       & (IData)(vlTOPp->enable_i)) 
                      & ((IData)(vlTOPp->PSapX5) | 
                         ((IData)(vlTOPp->PS7C2U) | (IData)(vlTOPp->PSUDpA))));
    vlTOPp->PSEm2f = (((IData)(vlTOPp->PSapX5) << 0x1bU) 
                      | (((IData)(vlTOPp->PS7C2U) << 0x1aU) 
                         | (((IData)(vlTOPp->PSUDpA) 
                             << 0x19U) | (((IData)(vlTOPp->PSIxPC) 
                                           << 0x18U) 
                                          | (((IData)(vlTOPp->PSd5Zh) 
                                              << 0x15U) 
                                             | (((IData)(vlTOPp->PSTYKg) 
                                                 << 9U) 
                                                | (IData)(vlTOPp->PSrHSk)))))));
    vlTOPp->PSH3bT = ((0x1ffffffU & vlTOPp->PSH3bT) 
                      | ((((IData)(vlTOPp->PSmG0j) 
                           & (~ (IData)(vlTOPp->PSIxPC))) 
                          & (IData)(vlTOPp->PSapX5)) 
                         << 0x19U));
    vlTOPp->PSH3bT = ((0x2ffffffU & vlTOPp->PSH3bT) 
                      | ((((IData)(vlTOPp->PSmG0j) 
                           & (~ (IData)(vlTOPp->PSIxPC))) 
                          & (IData)(vlTOPp->PS7C2U)) 
                         << 0x18U));
    vlTOPp->PSH3bT = ((0x3bfffffU & vlTOPp->PSH3bT) 
                      | ((((IData)(vlTOPp->PSmG0j) 
                           & (IData)(vlTOPp->PSIxPC)) 
                          & (IData)(vlTOPp->PS7C2U)) 
                         << 0x16U));
    vlTOPp->PSH3bT = ((0x37fffffU & vlTOPp->PSH3bT) 
                      | ((((IData)(vlTOPp->PSmG0j) 
                           & (~ (IData)(vlTOPp->PSIxPC))) 
                          & (IData)(vlTOPp->PSUDpA)) 
                         << 0x17U));
    vlTOPp->PSH3bT = ((0x3dfffffU & vlTOPp->PSH3bT) 
                      | ((((IData)(vlTOPp->PSmG0j) 
                           & (IData)(vlTOPp->PSIxPC)) 
                          & (IData)(vlTOPp->PSUDpA)) 
                         << 0x15U));
    vlTOPp->PSH3bT = ((0x3fffe00U & vlTOPp->PSH3bT) 
                      | (IData)(vlTOPp->PSrHSk));
    vlTOPp->PSH3bT = ((0x3e001ffU & vlTOPp->PSH3bT) 
                      | ((IData)(vlTOPp->PSTYKg) << 9U));
    vlTOPp->PSvipm = ((IData)(vlTOPp->PStyll) ? vlTOPp->PSEm2f
                       : vlTOPp->PSufwk[vlTOPp->PSfoh3]);
    vlTOPp->PSt7Op = ((0x1ff7fffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x1fU));
    vlTOPp->PSt7Op = ((0x1ffefffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((1U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x1cU));
    vlTOPp->PSt7Op = ((0x1ff9fffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0x3feU & 
                                           ((((2U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSH3bT 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U)))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x16U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((4U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSH3bT 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U)))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x17U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 0x1dU));
    vlTOPp->PSt7Op = ((0x1fff7ffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((3U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x1bU));
    vlTOPp->PSt7Op = ((0x1ffffffbfffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x15U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0xeU));
    vlTOPp->PSt7Op = ((0x1ffffffffdfULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((1U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x15U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 5U));
    vlTOPp->PSt7Op = ((0x1fff8ffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0x3fcU & 
                                           ((((0U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSH3bT 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U)))) 
                                              << 2U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x16U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 2U))) 
                                          | ((0xfeU 
                                              & ((((0U 
                                                    == 
                                                    (0x7fU 
                                                     & (vlTOPp->PSH3bT 
                                                        >> 1U))) 
                                                   << 1U) 
                                                  & (vlTOPp->PSH3bT 
                                                     >> 0x18U)) 
                                                 & ((~ 
                                                     (vlTOPp->PSH3bT 
                                                      >> 8U)) 
                                                    << 1U))) 
                                             | (((1U 
                                                  == 
                                                  (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                                 & (vlTOPp->PSH3bT 
                                                    >> 0x19U)) 
                                                & (~ 
                                                   (vlTOPp->PSH3bT 
                                                    >> 8U))))))) 
                         << 0x18U));
    vlTOPp->PSt7Op = ((0x1ffffffff3fULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((5U == 
                                               (0x7fU 
                                                & (vlTOPp->PSH3bT 
                                                   >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x16U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 6U));
    vlTOPp->PSt7Op = ((0x1fffffffff7ULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x17U == 
                                            (0x7fU 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 3U));
    vlTOPp->PSt7Op = ((0x1ffff7fffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((2U == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x17U));
    vlTOPp->PSt7Op = ((0x1ffffdfffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x12U == 
                                            (0x7fU 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x15U));
    vlTOPp->PSt7Op = ((0x1ffffbfffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x13U == 
                                            (0x7fU 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x16U));
    vlTOPp->PSt7Op = ((0x1ffffefffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((3U == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x14U));
    vlTOPp->PSt7Op = ((0x1ffffffefffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((4U == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0xcU));
    vlTOPp->PSt7Op = ((0x1f7ffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x15U == 
                                            (0x7fU 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x23U));
    vlTOPp->PSt7Op = ((0x1fffffbffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((8U == (0x78U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x12U));
    vlTOPp->PSt7Op = ((0x1fffffffeffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x28U == 
                                            (0x78U 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 8U));
    vlTOPp->PSt7Op = ((0x1ffffff7fffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((1U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x18U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0xfU));
    vlTOPp->PSt7Op = ((0x1fffffff3ffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0x1feU & 
                                           ((((8U == 
                                               (0x38U 
                                                & ((0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U))))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x17U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x10U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSH3bT 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSH3bT 
                                                            >> 1U))))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x18U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 0xaU));
    vlTOPp->PSt7Op = ((0x1fffffeffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((6U == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x10U));
    vlTOPp->PSt7Op = ((0x1fffff7ffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((7U == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x13U));
    vlTOPp->PSt7Op = ((0x1fffffdffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x11U));
    vlTOPp->PSt7Op = ((0x1ffffffdfffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((1U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0xdU));
    vlTOPp->PSt7Op = ((0x1fffffffdffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((2U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 9U));
    vlTOPp->PSt7Op = ((0x1ffffffffefULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((3U == (0xfU 
                                                   & vlTOPp->PSH3bT)) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 4U));
    vlTOPp->PSt7Op = ((0x13fffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((0x10U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x11U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 0x26U));
    vlTOPp->PSt7Op = ((0xffffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((2U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSH3bT 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x18U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x28U));
    vlTOPp->PSt7Op = ((0x1feffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((((0x14U == 
                                            (0x7fU 
                                             & (vlTOPp->PSH3bT 
                                                >> 1U))) 
                                           & (vlTOPp->PSH3bT 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSH3bT 
                                                >> 8U))))) 
                         << 0x20U));
    vlTOPp->PSt7Op = ((0x1f9ffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0x1feU & 
                                           ((((0x18U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSH3bT 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSH3bT 
                                                            >> 1U))))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x17U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x20U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSH3bT 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSH3bT 
                                                            >> 1U))))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x18U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 0x21U));
    vlTOPp->PSt7Op = ((0x1cfffffffffULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((0x18U 
                                               == (0x78U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSH3bT 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSH3bT 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x20U 
                                               == (0x78U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 1U))) 
                                              & (vlTOPp->PSH3bT 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSH3bT 
                                                   >> 8U)))))) 
                         << 0x24U));
    vlTOPp->PSgzmY = (1U & ((vlTOPp->PSH3bT >> 0x19U) 
                            & (vlTOPp->PSH3bT >> 8U)));
    vlTOPp->PS7fi3 = (1U & ((vlTOPp->PSH3bT >> 0x18U) 
                            & (vlTOPp->PSH3bT >> 8U)));
    if (vlTOPp->bypass_cmd_buffer_i) {
        vlTOPp->PSwU9d = (1U & (IData)(vlTOPp->CPSIZE));
        vlTOPp->PSOksm = (1U & (IData)(vlTOPp->CPCDP));
        vlTOPp->PSzcVn = (1U & (IData)(vlTOPp->CPMCR));
        vlTOPp->PSdwOG = (1U & (IData)(vlTOPp->CPMRC));
    } else {
        vlTOPp->PSwU9d = (1U & (vlTOPp->PSvipm >> 0x18U));
        vlTOPp->PSOksm = (1U & (vlTOPp->PSvipm >> 0x1bU));
        vlTOPp->PSzcVn = (1U & (vlTOPp->PSvipm >> 0x1aU));
        vlTOPp->PSdwOG = (1U & (vlTOPp->PSvipm >> 0x19U));
    }
    vlTOPp->PSt7Op = ((0x1fffffffffeULL & vlTOPp->PSt7Op) 
                      | (IData)((IData)(vlTOPp->PS7fi3)));
    vlTOPp->PS7GjC = ((0xfffffbfU & vlTOPp->PS7GjC) 
                      | ((IData)(vlTOPp->PS7fi3) << 6U));
    vlTOPp->PSsG2o = ((IData)(vlTOPp->PS7fi3) | (IData)(vlTOPp->PSgzmY));
    vlTOPp->PSBX14 = (0x7fU & ((IData)(vlTOPp->PS7fi3)
                                ? ((0x70U & (vlTOPp->PSH3bT 
                                             >> 1U)) 
                                   | (7U & (vlTOPp->PSH3bT 
                                            >> 1U)))
                                : (vlTOPp->PSH3bT >> 1U)));
    vlTOPp->PShSkw = (((0U == (7U & ((IData)(vlTOPp->bypass_cmd_buffer_i)
                                      ? (IData)(vlTOPp->CPNUM)
                                      : (vlTOPp->PSvipm 
                                         >> 0x15U)))) 
                       & (IData)(vlTOPp->enable_i)) 
                      & ((IData)(vlTOPp->PSOksm) | 
                         ((IData)(vlTOPp->PSzcVn) | (IData)(vlTOPp->PSdwOG))));
    vlTOPp->PS7GjC = ((0xffffffU & vlTOPp->PS7GjC) 
                      | ((0x8000000U & ((IData)(vlTOPp->PSBX14) 
                                        << 0x17U)) 
                         | ((((IData)(vlTOPp->PSsG2o) 
                              & (2U == (3U & ((IData)(vlTOPp->PSBX14) 
                                              >> 5U)))) 
                             << 0x1aU) | ((((IData)(vlTOPp->PSsG2o) 
                                            & (1U == 
                                               (3U 
                                                & ((IData)(vlTOPp->PSBX14) 
                                                   >> 5U)))) 
                                           << 0x19U) 
                                          | (((IData)(vlTOPp->PSsG2o) 
                                              & (0U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlTOPp->PSBX14) 
                                                     >> 5U)))) 
                                             << 0x18U)))));
    vlTOPp->PSW7xI = ((IData)(vlTOPp->PSsG2o) & (3U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlTOPp->PSBX14) 
                                                     >> 5U))));
    vlTOPp->PS7GjC = ((0xffffff0U & vlTOPp->PS7GjC) 
                      | ((- (IData)((IData)(vlTOPp->PSW7xI))) 
                         & ((8U & ((IData)(vlTOPp->PSBX14) 
                                   >> 1U)) | (7U & (IData)(vlTOPp->PSBX14)))));
    vlTOPp->PSvvo9 = ((- (IData)((IData)(vlTOPp->PSsG2o))) 
                      & ((0x20U & ((~ (IData)(vlTOPp->PSW7xI)) 
                                   << 5U)) | (0x1fU 
                                              & (IData)(vlTOPp->PSBX14))));
    vlTOPp->PSB6kr = ((- (IData)((IData)(vlTOPp->PSsG2o))) 
                      & ((0x100U & ((~ (IData)(vlTOPp->PSW7xI)) 
                                    << 8U)) | ((0xf8U 
                                                & ((IData)(vlTOPp->PSBX14) 
                                                   << 3U)) 
                                               | ((6U 
                                                   & (vlTOPp->PSH3bT 
                                                      >> 0x12U)) 
                                                  | (0U 
                                                     != 
                                                     (3U 
                                                      & (vlTOPp->PSH3bT 
                                                         >> 0x11U)))))));
    vlTOPp->PS7GjC = ((0xffbffffU & vlTOPp->PS7GjC) 
                      | ((0x39U == (IData)(vlTOPp->PSvvo9)) 
                         << 0x12U));
    vlTOPp->PS7GjC = ((0xfffff7fU & vlTOPp->PS7GjC) 
                      | ((0x160U == (0x178U & (IData)(vlTOPp->PSB6kr))) 
                         << 7U));
    vlTOPp->PS7GjC = ((0xf0fffffU & vlTOPp->PS7GjC) 
                      | (((0x20U == (IData)(vlTOPp->PSvvo9)) 
                          << 0x17U) | (((0x30U == (IData)(vlTOPp->PSvvo9)) 
                                        << 0x16U) | 
                                       ((((0x21U == (IData)(vlTOPp->PSvvo9)) 
                                          | (0x160U 
                                             == (IData)(vlTOPp->PSB6kr))) 
                                         << 0x15U) 
                                        | (((0x31U 
                                             == (IData)(vlTOPp->PSvvo9)) 
                                            | (0x1e0U 
                                               == (IData)(vlTOPp->PSB6kr))) 
                                           << 0x14U)))));
    vlTOPp->PS7GjC = ((0xffcffffU & vlTOPp->PS7GjC) 
                      | (((0x27U == (0x2fU & (IData)(vlTOPp->PSvvo9))) 
                          << 0x11U) | (((0x28U == (0x2fU 
                                                   & (IData)(vlTOPp->PSvvo9))) 
                                        | (0x1e4U == (IData)(vlTOPp->PSB6kr))) 
                                       << 0x10U)));
    vlTOPp->PS7GjC = ((0xff7ffffU & vlTOPp->PS7GjC) 
                      | (((0x29U == (IData)(vlTOPp->PSvvo9)) 
                          | (0x162U == (IData)(vlTOPp->PSB6kr))) 
                         << 0x13U));
    vlTOPp->PS7GjC = ((0xfff00ffU & vlTOPp->PS7GjC) 
                      | (((0x24U == (0x2fU & (IData)(vlTOPp->PSvvo9))) 
                          << 0xfU) | ((((0x25U == (0x2fU 
                                                   & (IData)(vlTOPp->PSvvo9))) 
                                        | (0x1e2U == (IData)(vlTOPp->PSB6kr))) 
                                       << 0xeU) | (
                                                   ((0x2fU 
                                                     == 
                                                     (0x2fU 
                                                      & (IData)(vlTOPp->PSvvo9))) 
                                                    << 0xdU) 
                                                   | ((((0x2eU 
                                                         == 
                                                         (0x2fU 
                                                          & (IData)(vlTOPp->PSvvo9))) 
                                                        | (0x161U 
                                                           == 
                                                           (0x17fU 
                                                            & (IData)(vlTOPp->PSB6kr)))) 
                                                       << 0xcU) 
                                                      | (((0x3dU 
                                                           == (IData)(vlTOPp->PSvvo9)) 
                                                          << 0xbU) 
                                                         | (((0x22U 
                                                              == (IData)(vlTOPp->PSvvo9)) 
                                                             << 0xaU) 
                                                            | (((0x23U 
                                                                 == 
                                                                 (0x2fU 
                                                                  & (IData)(vlTOPp->PSvvo9))) 
                                                                << 9U) 
                                                               | ((0x2dU 
                                                                   == (IData)(vlTOPp->PSvvo9)) 
                                                                  << 8U)))))))));
    vlTOPp->PS7GjC = ((0xfffffcfU & vlTOPp->PS7GjC) 
                      | (0x30U & (((- (IData)((0x160U 
                                               == (0x178U 
                                                   & (IData)(vlTOPp->PSB6kr))))) 
                                   << 4U) & (vlTOPp->PSH3bT 
                                             >> 0xdU))));
    vlTOPp->PSt7Op = ((0x1fffffffffdULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)((1U & (vlTOPp->PS7GjC 
                                                >> 7U)))) 
                         << 1U));
    vlTOPp->PSt7Op = ((0x1fffffffffbULL & vlTOPp->PSt7Op) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSgzmY) 
                                          & (~ (vlTOPp->PS7GjC 
                                                >> 7U))))) 
                         << 2U));
    if (Verilated::assertOn()) {
        if (VL_UNLIKELY((1U & (~ VL_ONEHOT0_Q(vlTOPp->PSt7Op))))) {
            VL_WRITEF("[%0t] %%Error: beco_opcodes.sv:655: Assertion failed in %Ntop.u_beco_cmd_buffer.u_besopcodes_first_stage: 'assert' failed.\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSsE4R", 655, "");
        }
    }
    vlTOPp->PS9sgf = (((IData)(vlTOPp->PSmG0j) & (~ (IData)(
                                                            (0U 
                                                             != vlTOPp->PSt7Op)))) 
                      & (IData)(vlTOPp->PSU5QH));
    vlTOPp->PSBzWM = ((((IData)(vlTOPp->PSU5QH) & (IData)(vlTOPp->PSmG0j)) 
                       & ((IData)(vlTOPp->PSapX5) | (IData)(vlTOPp->PS7C2U))) 
                      & (~ (IData)(vlTOPp->PS9sgf)));
}

VL_INLINE_OPT void Vtop::PSVFcA(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSVFcA\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    CData PSAaAW;
    CData PSNYpu;
    CData PSzdOb;
    CData PScTX6;
    CData PS2aob;
    CData PSPAcu;
    CData PSLQgN;
    CData PSnOiT;
    CData PSOSoY;
    CData PSWp4V;
    CData PSiGwR;
    CData PSbQEH;
    CData PSAibc;
    CData PSgWn8;
    CData PShlas;
    CData PSiNOm;
    CData PSbzpu;
    CData PStM3F;
    CData PSQi30;
    CData PSR0VW;
    WData PSkSji[4];
    WData PSh7GE[4];
    WData PSmbAH[4];
    WData PSBdaH[4];
    WData PSvlIQ[4];
    WData PSvW4m[4];
    WData PSRxKz[4];
    WData PScFyV[4];
    // Body
    vlTOPp->PSNU31 = vlTOPp->PSoIht;
    PSbzpu = 0U;
    PSQi30 = 0U;
    PSR0VW = 0U;
    PSbQEH = 0U;
    PSgWn8 = 0U;
    PShlas = 0U;
    PSLQgN = 0U;
    PSOSoY = 0U;
    PSWp4V = 0U;
    PSNYpu = 0U;
    PScTX6 = 0U;
    PS2aob = 0U;
    if (vlTOPp->rst_n) {
        if (((2U == (7U & (IData)((vlTOPp->PSGgvp >> 0x12U)))) 
             | (2U == (7U & (IData)((vlTOPp->PSGgvp 
                                     >> 0x2aU)))))) {
            vlTOPp->PSdBBF = 1U;
        } else {
            if ((0U != (3U & (IData)((vlTOPp->PSGgvp 
                                      >> 8U))))) {
                vlTOPp->PSdBBF = 0U;
            }
        }
    } else {
        vlTOPp->PSdBBF = 0U;
    }
    if (vlTOPp->rst_n) {
        if (vlTOPp->PSJWTq) {
            vlTOPp->PSw2Xl = vlTOPp->PSxVf8;
        }
    } else {
        vlTOPp->PSw2Xl = 0ULL;
    }
    if (vlTOPp->rst_n) {
        if ((1U == (3U & (IData)(vlTOPp->PSgGSt)))) {
            vlTOPp->PSNU31 = 0U;
        } else {
            if ((2U == (3U & (IData)(vlTOPp->PSgGSt)))) {
                vlTOPp->PSNU31 = (7U & ((IData)(1U) 
                                        + (IData)(vlTOPp->PSoIht)));
            }
        }
    } else {
        vlTOPp->PSNU31 = 0U;
    }
    if (vlTOPp->rst_n) {
        if ((1U == (3U & (IData)(vlTOPp->PSgGSt)))) {
            vlTOPp->PSL7TJ = (7U & ((IData)(1U) + (IData)(vlTOPp->PSL7TJ)));
        } else {
            if ((2U == (3U & (IData)(vlTOPp->PSgGSt)))) {
                vlTOPp->PSL7TJ = 0U;
            }
        }
    } else {
        vlTOPp->PSL7TJ = 0U;
    }
    vlTOPp->PSlaJ4 = ((IData)(vlTOPp->rst_n) & ((IData)(vlTOPp->PSG83Y) 
                                                | (0U 
                                                   != 
                                                   (0x1fU 
                                                    & (IData)(
                                                              (vlTOPp->PSgGSt 
                                                               >> 0x31U))))));
    if (vlTOPp->rst_n) {
        if (((0U != (0x1fU & (IData)((vlTOPp->PSgGSt 
                                      >> 0x31U)))) 
             | (IData)(vlTOPp->PSG83Y))) {
            vlTOPp->PSZS2T = vlTOPp->PSB6AF;
        }
    } else {
        vlTOPp->PSZS2T = 0U;
    }
    if (vlTOPp->rst_n) {
        if ((0U != (7U & (IData)((vlTOPp->PSgGSt >> 0x25U))))) {
            vlTOPp->PS9O7F = vlTOPp->PSP28U;
        }
    } else {
        vlTOPp->PS9O7F = 0ULL;
    }
    vlTOPp->PSmWu0 = ((IData)(vlTOPp->rst_n) ? (((0U 
                                                  != 
                                                  (0x1fU 
                                                   & (IData)(
                                                             (vlTOPp->PSgGSt 
                                                              >> 0x31U)))) 
                                                 | (IData)(vlTOPp->PSG83Y))
                                                 ? vlTOPp->PSZR0z
                                                 : 0U)
                       : 0U);
    if (vlTOPp->rst_n) {
        if ((1U & (~ VL_ONEHOT_I((((0U == vlTOPp->PSctA0
                                    [3U]) << 2U) | 
                                  (((2U == vlTOPp->PSctA0
                                     [3U]) << 1U) | 
                                   (1U == vlTOPp->PSctA0
                                    [3U]))))))) {
            if (VL_UNLIKELY(Verilated::assertOn())) {
                VL_WRITEF("[%0t] %%Error: beco_mac2x2s8.sv:198: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_becomaccalu.g_matrix_maccs[3].u_macc: synthesis parallel_case, but multiple matches found\n",
                          64,VL_TIME_UNITED_Q(1),vlSymsp->name());
                VL_STOP_MT("PSupUu", 198, "");
            }
        }
        if ((1U == vlTOPp->PSctA0[3U])) {
            PSBdaH[0U] = vlTOPp->PSqQO3[0U];
            PSBdaH[1U] = vlTOPp->PSqQO3[1U];
            PSBdaH[2U] = vlTOPp->PSqQO3[2U];
            PSBdaH[3U] = vlTOPp->PSqQO3[3U];
            PSbzpu = 1U;
            PSiNOm = (3U & (vlTOPp->PSkRBo >> 0x16U));
        } else {
            if ((2U == vlTOPp->PSctA0[3U])) {
                PScFyV[0U] = vlTOPp->PSnC35[0U];
                PScFyV[1U] = vlTOPp->PSnC35[1U];
                PScFyV[2U] = vlTOPp->PSnC35[2U];
                PScFyV[3U] = vlTOPp->PSnC35[3U];
                PSQi30 = 1U;
                PStM3F = (3U & (vlTOPp->PSkRBo >> 0x16U));
            }
        }
    } else {
        PSR0VW = 1U;
    }
    if (vlTOPp->rst_n) {
        if ((1U & (~ VL_ONEHOT_I((((0U == vlTOPp->PSctA0
                                    [2U]) << 2U) | 
                                  (((2U == vlTOPp->PSctA0
                                     [2U]) << 1U) | 
                                   (1U == vlTOPp->PSctA0
                                    [2U]))))))) {
            if (VL_UNLIKELY(Verilated::assertOn())) {
                VL_WRITEF("[%0t] %%Error: beco_mac2x2s8.sv:198: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_becomaccalu.g_matrix_maccs[2].u_macc: synthesis parallel_case, but multiple matches found\n",
                          64,VL_TIME_UNITED_Q(1),vlSymsp->name());
                VL_STOP_MT("PSupUu", 198, "");
            }
        }
        if ((1U == vlTOPp->PSctA0[2U])) {
            PSmbAH[0U] = vlTOPp->PSqQO3[0U];
            PSmbAH[1U] = vlTOPp->PSqQO3[1U];
            PSmbAH[2U] = vlTOPp->PSqQO3[2U];
            PSmbAH[3U] = vlTOPp->PSqQO3[3U];
            PSbQEH = 1U;
            PSiGwR = (3U & (vlTOPp->PSkRBo >> 0x16U));
        } else {
            if ((2U == vlTOPp->PSctA0[2U])) {
                PSRxKz[0U] = vlTOPp->PSNdcx[0U];
                PSRxKz[1U] = vlTOPp->PSNdcx[1U];
                PSRxKz[2U] = vlTOPp->PSNdcx[2U];
                PSRxKz[3U] = vlTOPp->PSNdcx[3U];
                PSgWn8 = 1U;
                PSAibc = (3U & (vlTOPp->PSkRBo >> 0x16U));
            }
        }
    } else {
        PShlas = 1U;
    }
    if (vlTOPp->rst_n) {
        if ((1U & (~ VL_ONEHOT_I((((0U == vlTOPp->PSctA0
                                    [1U]) << 2U) | 
                                  (((2U == vlTOPp->PSctA0
                                     [1U]) << 1U) | 
                                   (1U == vlTOPp->PSctA0
                                    [1U]))))))) {
            if (VL_UNLIKELY(Verilated::assertOn())) {
                VL_WRITEF("[%0t] %%Error: beco_mac2x2s8.sv:198: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_becomaccalu.g_matrix_maccs[1].u_macc: synthesis parallel_case, but multiple matches found\n",
                          64,VL_TIME_UNITED_Q(1),vlSymsp->name());
                VL_STOP_MT("PSupUu", 198, "");
            }
        }
        if ((1U == vlTOPp->PSctA0[1U])) {
            PSh7GE[0U] = vlTOPp->PSqQO3[0U];
            PSh7GE[1U] = vlTOPp->PSqQO3[1U];
            PSh7GE[2U] = vlTOPp->PSqQO3[2U];
            PSh7GE[3U] = vlTOPp->PSqQO3[3U];
            PSLQgN = 1U;
            PSPAcu = (3U & (vlTOPp->PSkRBo >> 0x16U));
        } else {
            if ((2U == vlTOPp->PSctA0[1U])) {
                PSvW4m[0U] = vlTOPp->PSzMBW[0U];
                PSvW4m[1U] = vlTOPp->PSzMBW[1U];
                PSvW4m[2U] = vlTOPp->PSzMBW[2U];
                PSvW4m[3U] = vlTOPp->PSzMBW[3U];
                PSOSoY = 1U;
                PSnOiT = (3U & (vlTOPp->PSkRBo >> 0x16U));
            }
        }
    } else {
        PSWp4V = 1U;
    }
    if (vlTOPp->rst_n) {
        if ((1U & (~ VL_ONEHOT_I((((0U == vlTOPp->PSctA0
                                    [0U]) << 2U) | 
                                  (((2U == vlTOPp->PSctA0
                                     [0U]) << 1U) | 
                                   (1U == vlTOPp->PSctA0
                                    [0U]))))))) {
            if (VL_UNLIKELY(Verilated::assertOn())) {
                VL_WRITEF("[%0t] %%Error: beco_mac2x2s8.sv:198: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_becomaccalu.g_matrix_maccs[0].u_macc: synthesis parallel_case, but multiple matches found\n",
                          64,VL_TIME_UNITED_Q(1),vlSymsp->name());
                VL_STOP_MT("PSupUu", 198, "");
            }
        }
        if ((1U == vlTOPp->PSctA0[0U])) {
            PSkSji[0U] = vlTOPp->PSqQO3[0U];
            PSkSji[1U] = vlTOPp->PSqQO3[1U];
            PSkSji[2U] = vlTOPp->PSqQO3[2U];
            PSkSji[3U] = vlTOPp->PSqQO3[3U];
            PSNYpu = 1U;
            PSAaAW = (3U & (vlTOPp->PSkRBo >> 0x16U));
        } else {
            if ((2U == vlTOPp->PSctA0[0U])) {
                PSvlIQ[0U] = vlTOPp->PSDdIe[0U];
                PSvlIQ[1U] = vlTOPp->PSDdIe[1U];
                PSvlIQ[2U] = vlTOPp->PSDdIe[2U];
                PSvlIQ[3U] = vlTOPp->PSDdIe[3U];
                PScTX6 = 1U;
                PSzdOb = (3U & (vlTOPp->PSkRBo >> 0x16U));
            }
        }
    } else {
        PS2aob = 1U;
    }
    if (PSbzpu) {
        vlTOPp->PS5y7A[PSiNOm][0U] = PSBdaH[0U];
        vlTOPp->PS5y7A[PSiNOm][1U] = PSBdaH[1U];
        vlTOPp->PS5y7A[PSiNOm][2U] = PSBdaH[2U];
        vlTOPp->PS5y7A[PSiNOm][3U] = PSBdaH[3U];
    }
    if (PSQi30) {
        vlTOPp->PS5y7A[PStM3F][0U] = PScFyV[0U];
        vlTOPp->PS5y7A[PStM3F][1U] = PScFyV[1U];
        vlTOPp->PS5y7A[PStM3F][2U] = PScFyV[2U];
        vlTOPp->PS5y7A[PStM3F][3U] = PScFyV[3U];
    }
    if (PSR0VW) {
        vlTOPp->PS5y7A[0U][0U] = 0U;
        vlTOPp->PS5y7A[0U][1U] = 0U;
        vlTOPp->PS5y7A[0U][2U] = 0U;
        vlTOPp->PS5y7A[0U][3U] = 0U;
        vlTOPp->PS5y7A[1U][0U] = 0U;
        vlTOPp->PS5y7A[1U][1U] = 0U;
        vlTOPp->PS5y7A[1U][2U] = 0U;
        vlTOPp->PS5y7A[1U][3U] = 0U;
        vlTOPp->PS5y7A[2U][0U] = 0U;
        vlTOPp->PS5y7A[2U][1U] = 0U;
        vlTOPp->PS5y7A[2U][2U] = 0U;
        vlTOPp->PS5y7A[2U][3U] = 0U;
        vlTOPp->PS5y7A[3U][0U] = 0U;
        vlTOPp->PS5y7A[3U][1U] = 0U;
        vlTOPp->PS5y7A[3U][2U] = 0U;
        vlTOPp->PS5y7A[3U][3U] = 0U;
    }
    if (PSbQEH) {
        vlTOPp->PS6kKV[PSiGwR][0U] = PSmbAH[0U];
        vlTOPp->PS6kKV[PSiGwR][1U] = PSmbAH[1U];
        vlTOPp->PS6kKV[PSiGwR][2U] = PSmbAH[2U];
        vlTOPp->PS6kKV[PSiGwR][3U] = PSmbAH[3U];
    }
    if (PSgWn8) {
        vlTOPp->PS6kKV[PSAibc][0U] = PSRxKz[0U];
        vlTOPp->PS6kKV[PSAibc][1U] = PSRxKz[1U];
        vlTOPp->PS6kKV[PSAibc][2U] = PSRxKz[2U];
        vlTOPp->PS6kKV[PSAibc][3U] = PSRxKz[3U];
    }
    if (PShlas) {
        vlTOPp->PS6kKV[0U][0U] = 0U;
        vlTOPp->PS6kKV[0U][1U] = 0U;
        vlTOPp->PS6kKV[0U][2U] = 0U;
        vlTOPp->PS6kKV[0U][3U] = 0U;
        vlTOPp->PS6kKV[1U][0U] = 0U;
        vlTOPp->PS6kKV[1U][1U] = 0U;
        vlTOPp->PS6kKV[1U][2U] = 0U;
        vlTOPp->PS6kKV[1U][3U] = 0U;
        vlTOPp->PS6kKV[2U][0U] = 0U;
        vlTOPp->PS6kKV[2U][1U] = 0U;
        vlTOPp->PS6kKV[2U][2U] = 0U;
        vlTOPp->PS6kKV[2U][3U] = 0U;
        vlTOPp->PS6kKV[3U][0U] = 0U;
        vlTOPp->PS6kKV[3U][1U] = 0U;
        vlTOPp->PS6kKV[3U][2U] = 0U;
        vlTOPp->PS6kKV[3U][3U] = 0U;
    }
    if (PSLQgN) {
        vlTOPp->PSSjDU[PSPAcu][0U] = PSh7GE[0U];
        vlTOPp->PSSjDU[PSPAcu][1U] = PSh7GE[1U];
        vlTOPp->PSSjDU[PSPAcu][2U] = PSh7GE[2U];
        vlTOPp->PSSjDU[PSPAcu][3U] = PSh7GE[3U];
    }
    if (PSOSoY) {
        vlTOPp->PSSjDU[PSnOiT][0U] = PSvW4m[0U];
        vlTOPp->PSSjDU[PSnOiT][1U] = PSvW4m[1U];
        vlTOPp->PSSjDU[PSnOiT][2U] = PSvW4m[2U];
        vlTOPp->PSSjDU[PSnOiT][3U] = PSvW4m[3U];
    }
    if (PSWp4V) {
        vlTOPp->PSSjDU[0U][0U] = 0U;
        vlTOPp->PSSjDU[0U][1U] = 0U;
        vlTOPp->PSSjDU[0U][2U] = 0U;
        vlTOPp->PSSjDU[0U][3U] = 0U;
        vlTOPp->PSSjDU[1U][0U] = 0U;
        vlTOPp->PSSjDU[1U][1U] = 0U;
        vlTOPp->PSSjDU[1U][2U] = 0U;
        vlTOPp->PSSjDU[1U][3U] = 0U;
        vlTOPp->PSSjDU[2U][0U] = 0U;
        vlTOPp->PSSjDU[2U][1U] = 0U;
        vlTOPp->PSSjDU[2U][2U] = 0U;
        vlTOPp->PSSjDU[2U][3U] = 0U;
        vlTOPp->PSSjDU[3U][0U] = 0U;
        vlTOPp->PSSjDU[3U][1U] = 0U;
        vlTOPp->PSSjDU[3U][2U] = 0U;
        vlTOPp->PSSjDU[3U][3U] = 0U;
    }
    if (PSNYpu) {
        vlTOPp->PSBlnK[PSAaAW][0U] = PSkSji[0U];
        vlTOPp->PSBlnK[PSAaAW][1U] = PSkSji[1U];
        vlTOPp->PSBlnK[PSAaAW][2U] = PSkSji[2U];
        vlTOPp->PSBlnK[PSAaAW][3U] = PSkSji[3U];
    }
    if (PScTX6) {
        vlTOPp->PSBlnK[PSzdOb][0U] = PSvlIQ[0U];
        vlTOPp->PSBlnK[PSzdOb][1U] = PSvlIQ[1U];
        vlTOPp->PSBlnK[PSzdOb][2U] = PSvlIQ[2U];
        vlTOPp->PSBlnK[PSzdOb][3U] = PSvlIQ[3U];
    }
    if (PS2aob) {
        vlTOPp->PSBlnK[0U][0U] = 0U;
        vlTOPp->PSBlnK[0U][1U] = 0U;
        vlTOPp->PSBlnK[0U][2U] = 0U;
        vlTOPp->PSBlnK[0U][3U] = 0U;
        vlTOPp->PSBlnK[1U][0U] = 0U;
        vlTOPp->PSBlnK[1U][1U] = 0U;
        vlTOPp->PSBlnK[1U][2U] = 0U;
        vlTOPp->PSBlnK[1U][3U] = 0U;
        vlTOPp->PSBlnK[2U][0U] = 0U;
        vlTOPp->PSBlnK[2U][1U] = 0U;
        vlTOPp->PSBlnK[2U][2U] = 0U;
        vlTOPp->PSBlnK[2U][3U] = 0U;
        vlTOPp->PSBlnK[3U][0U] = 0U;
        vlTOPp->PSBlnK[3U][1U] = 0U;
        vlTOPp->PSBlnK[3U][2U] = 0U;
        vlTOPp->PSBlnK[3U][3U] = 0U;
    }
    vlTOPp->PSJWTq = ((IData)(vlTOPp->rst_n) & ((IData)(vlTOPp->PSsUym) 
                                                & ((vlTOPp->PSBOMt 
                                                    >> 0x18U) 
                                                   | (vlTOPp->PSBOMt 
                                                      >> 0x16U))));
    if ((1U & (~ VL_ONEHOT0_I((((0U == (IData)(vlTOPp->PSL7TJ)) 
                                << 7U) | (((7U == (IData)(vlTOPp->PSL7TJ)) 
                                           << 6U) | 
                                          (((6U == (IData)(vlTOPp->PSL7TJ)) 
                                            << 5U) 
                                           | (((5U 
                                                == (IData)(vlTOPp->PSL7TJ)) 
                                               << 4U) 
                                              | (((4U 
                                                   == (IData)(vlTOPp->PSL7TJ)) 
                                                  << 3U) 
                                                 | (((3U 
                                                      == (IData)(vlTOPp->PSL7TJ)) 
                                                     << 2U) 
                                                    | (((2U 
                                                         == (IData)(vlTOPp->PSL7TJ)) 
                                                        << 1U) 
                                                       | (1U 
                                                          == (IData)(vlTOPp->PSL7TJ))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_fft8.sv:242: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_fft: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSdoij", 242, "");
        }
    }
    if ((1U & (~ VL_ONEHOT0_I((((3U == (3U & (IData)(
                                                     (vlTOPp->PS9O7F 
                                                      >> 0xbU)))) 
                                << 1U) | (2U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PS9O7F 
                                                            >> 0xbU))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_mac_alu.sv:93: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_becomaccalu: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSSmL9", 93, "");
        }
    }
    vlTOPp->PSBfjw = 0U;
    if (((((((((1U == (IData)(vlTOPp->PSL7TJ)) | (2U 
                                                  == (IData)(vlTOPp->PSL7TJ))) 
              | (3U == (IData)(vlTOPp->PSL7TJ))) | 
             (4U == (IData)(vlTOPp->PSL7TJ))) | (5U 
                                                 == (IData)(vlTOPp->PSL7TJ))) 
           | (6U == (IData)(vlTOPp->PSL7TJ))) | (7U 
                                                 == (IData)(vlTOPp->PSL7TJ))) 
         | (0U == (IData)(vlTOPp->PSL7TJ)))) {
        if ((1U != (IData)(vlTOPp->PSL7TJ))) {
            if ((2U != (IData)(vlTOPp->PSL7TJ))) {
                if ((3U == (IData)(vlTOPp->PSL7TJ))) {
                    vlTOPp->PSBfjw = 1U;
                } else {
                    if ((4U != (IData)(vlTOPp->PSL7TJ))) {
                        if ((5U == (IData)(vlTOPp->PSL7TJ))) {
                            vlTOPp->PSBfjw = (1U & (IData)(
                                                           (vlTOPp->PS9O7F 
                                                            >> 0x2bU)));
                        } else {
                            if ((6U == (IData)(vlTOPp->PSL7TJ))) {
                                vlTOPp->PSBfjw = 1U;
                            } else {
                                if ((7U != (IData)(vlTOPp->PSL7TJ))) {
                                    vlTOPp->PSBfjw 
                                        = (1U & (IData)(
                                                        (vlTOPp->PS9O7F 
                                                         >> 0x2bU)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    vlTOPp->PSTdkB = (8U | (((0U == (3U & (IData)(vlTOPp->PS9O7F))) 
                             << 2U) | (((2U != (3U 
                                                & (IData)(vlTOPp->PS9O7F))) 
                                        << 1U) | (0U 
                                                  == 
                                                  (3U 
                                                   & (IData)(vlTOPp->PS9O7F))))));
    vlTOPp->PSUtOV = (1U & ((IData)((vlTOPp->PS9O7F 
                                     >> 9U)) | (IData)(
                                                       (vlTOPp->PS9O7F 
                                                        >> 0x13U))));
    vlTOPp->PSeBQU = ((((3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xfU)))) 
                        | (2U == (3U & (IData)((vlTOPp->PS9O7F 
                                                >> 0xfU))))) 
                       | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                               >> 0xdU))))) 
                      | (2U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xdU)))));
    vlTOPp->PSB7Mx = ((((3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xfU)))) 
                        | (2U == (3U & (IData)((vlTOPp->PS9O7F 
                                                >> 0xfU))))) 
                       | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                               >> 0xdU))))) 
                      | (2U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xdU)))));
    vlTOPp->PSKU8q = ((1U == (3U & (IData)((vlTOPp->PS9O7F 
                                            >> 0xfU)))) 
                      | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xfU)))));
    vlTOPp->PSmicp = ((1U == (3U & (IData)((vlTOPp->PS9O7F 
                                            >> 0xdU)))) 
                      | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xdU)))));
    vlTOPp->PSWBst = (0xffU & (~ (IData)((vlTOPp->PS9O7F 
                                          >> 0x23U))));
    if (vlTOPp->PSmicp) {
        if (vlTOPp->PSKU8q) {
            vlTOPp->PSBOlZ = ((0xffU & (IData)(vlTOPp->PSBOlZ)) 
                              | ((IData)(vlTOPp->PSWBst) 
                                 << 8U));
            vlTOPp->PSBOlZ = ((0xff00U & (IData)(vlTOPp->PSBOlZ)) 
                              | (IData)(vlTOPp->PSWBst));
        } else {
            vlTOPp->PSBOlZ = ((0xffU & (IData)(vlTOPp->PSBOlZ)) 
                              | ((0xcc00U & ((IData)(vlTOPp->PSWBst) 
                                             << 8U)) 
                                 | (0x3300U & ((IData)(vlTOPp->PSWBst) 
                                               << 6U))));
            vlTOPp->PSBOlZ = ((0xff00U & (IData)(vlTOPp->PSBOlZ)) 
                              | ((0x33U & (IData)(vlTOPp->PSWBst)) 
                                 | (0xccU & ((IData)(vlTOPp->PSWBst) 
                                             << 2U))));
        }
    } else {
        if (vlTOPp->PSKU8q) {
            vlTOPp->PSBOlZ = ((0xffU & (IData)(vlTOPp->PSBOlZ)) 
                              | ((0xaa00U & ((IData)(vlTOPp->PSWBst) 
                                             << 8U)) 
                                 | (0x5500U & ((IData)(vlTOPp->PSWBst) 
                                               << 7U))));
            vlTOPp->PSBOlZ = ((0xff00U & (IData)(vlTOPp->PSBOlZ)) 
                              | ((0x55U & (IData)(vlTOPp->PSWBst)) 
                                 | (0xaaU & ((IData)(vlTOPp->PSWBst) 
                                             << 1U))));
        } else {
            vlTOPp->PSBOlZ = ((0xffU & (IData)(vlTOPp->PSBOlZ)) 
                              | ((IData)(vlTOPp->PSWBst) 
                                 << 8U));
            vlTOPp->PSBOlZ = ((0xff00U & (IData)(vlTOPp->PSBOlZ)) 
                              | (IData)(vlTOPp->PSWBst));
        }
    }
    vlTOPp->PSLzKc = ((1U == (3U & (IData)((vlTOPp->PS9O7F 
                                            >> 0xfU)))) 
                      | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xfU)))));
    vlTOPp->PShK44 = ((1U == (3U & (IData)((vlTOPp->PS9O7F 
                                            >> 0xdU)))) 
                      | (3U == (3U & (IData)((vlTOPp->PS9O7F 
                                              >> 0xdU)))));
    vlTOPp->PSC61T = ((IData)(vlTOPp->PSLzKc) | (IData)(vlTOPp->PShK44));
    vlTOPp->PSFzyt = ((IData)(vlTOPp->PSLzKc) & (IData)(vlTOPp->PShK44));
    vlTOPp->PSsOId = ((IData)(vlTOPp->PSLzKc) ? ((IData)(vlTOPp->PShK44)
                                                  ? 
                                                 ((1U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 7U)))
                                                   ? 9U
                                                   : 8U)
                                                  : 
                                                 ((1U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 7U)))
                                                   ? 4U
                                                   : 7U))
                       : ((IData)(vlTOPp->PShK44) ? 
                          ((1U & (IData)((vlTOPp->PS9O7F 
                                          >> 7U))) ? 6U
                            : 3U) : ((1U & (IData)(
                                                   (vlTOPp->PS9O7F 
                                                    >> 7U)))
                                      ? 1U : 0U)));
    if (((IData)((vlTOPp->PS9O7F >> 0x14U)) & (2U == 
                                               (3U 
                                                & (IData)(
                                                          (vlTOPp->PS9O7F 
                                                           >> 0xbU)))))) {
        if ((1U == (((IData)(vlTOPp->PSLzKc) << 2U) 
                    | (((IData)(vlTOPp->PShK44) << 1U) 
                       | (1U & (IData)((vlTOPp->PS9O7F 
                                        >> 7U))))))) {
            vlTOPp->PSsOId = 2U;
        } else {
            if ((3U == (((IData)(vlTOPp->PSLzKc) << 2U) 
                        | (((IData)(vlTOPp->PShK44) 
                            << 1U) | (1U & (IData)(
                                                   (vlTOPp->PS9O7F 
                                                    >> 7U))))))) {
                vlTOPp->PSsOId = 5U;
            }
        }
    }
    vlTOPp->PSqIQ4 = ((1U & ((~ (IData)((vlTOPp->PS9O7F 
                                         >> 0x14U))) 
                             & (~ (IData)(vlTOPp->PSC61T))))
                       ? ((1U & (IData)((vlTOPp->PS9O7F 
                                         >> 8U))) ? 0U
                           : 1U) : (IData)(vlTOPp->PSsOId));
    vlTOPp->PSQ6AV = (1U & ((vlTOPp->PSmWu0 >> 0x18U) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PS7yFp = (1U & ((vlTOPp->PSmWu0 >> 0x19U) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PSlTzP = (1U & ((vlTOPp->PSmWu0 >> 0x1aU) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PShmEc = (1U & ((vlTOPp->PSmWu0 >> 0x18U) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PSL88w = (1U & ((vlTOPp->PSmWu0 >> 0x19U) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PSoMiO = (1U & ((vlTOPp->PSmWu0 >> 0x1aU) 
                            & (vlTOPp->PSmWu0 >> 0xdU)));
    vlTOPp->PSWsuZ = (1U & ((vlTOPp->PSmWu0 >> 9U) 
                            | (vlTOPp->PSmWu0 >> 8U)));
    vlTOPp->PSP2bt = (1U & ((vlTOPp->PSmWu0 >> 9U) 
                            | (vlTOPp->PSmWu0 >> 8U)));
    vlTOPp->PSfPpK = (1U & ((vlTOPp->PSmWu0 >> 0xcU) 
                            | (vlTOPp->PSmWu0 >> 0xbU)));
    vlTOPp->PSC1Ie = (1U & ((vlTOPp->PSmWu0 >> 0xcU) 
                            | (vlTOPp->PSmWu0 >> 0xbU)));
    if (vlTOPp->rst_n) {
        if (((0U != (0x1fU & (IData)((vlTOPp->PSgGSt 
                                      >> 0x31U)))) 
             | (IData)(vlTOPp->PSG83Y))) {
            vlTOPp->PSkRBo = vlTOPp->PSQZcC;
        }
    } else {
        vlTOPp->PSkRBo = 0U;
    }
    vlTOPp->PSzeQd = ((~ (IData)(vlTOPp->PSUtOV)) & (IData)(vlTOPp->PSeBQU));
    vlTOPp->PSermv = (1U & ((~ (IData)((vlTOPp->PS9O7F 
                                        >> 9U))) & 
                            ((IData)((vlTOPp->PS9O7F 
                                      >> 0x13U)) | (IData)(vlTOPp->PSeBQU))));
    if ((1U & (~ VL_ONEHOT_I((((9U == (IData)(vlTOPp->PSqIQ4)) 
                               << 9U) | (((8U == (IData)(vlTOPp->PSqIQ4)) 
                                          << 8U) | 
                                         (((7U == (IData)(vlTOPp->PSqIQ4)) 
                                           << 7U) | 
                                          (((6U == (IData)(vlTOPp->PSqIQ4)) 
                                            << 6U) 
                                           | (((4U 
                                                == (IData)(vlTOPp->PSqIQ4)) 
                                               << 5U) 
                                              | (((5U 
                                                   == (IData)(vlTOPp->PSqIQ4)) 
                                                  << 4U) 
                                                 | (((3U 
                                                      == (IData)(vlTOPp->PSqIQ4)) 
                                                     << 3U) 
                                                    | (((1U 
                                                         == (IData)(vlTOPp->PSqIQ4)) 
                                                        << 2U) 
                                                       | (((2U 
                                                            == (IData)(vlTOPp->PSqIQ4)) 
                                                           << 1U) 
                                                          | (0U 
                                                             == (IData)(vlTOPp->PSqIQ4))))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_sum_pack.sv:545: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_psum.b_select_add_lanes_cp: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSyWAC", 545, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((9U == (IData)(vlTOPp->PSsOId)) 
                               << 9U) | (((8U == (IData)(vlTOPp->PSsOId)) 
                                          << 8U) | 
                                         (((7U == (IData)(vlTOPp->PSsOId)) 
                                           << 7U) | 
                                          (((4U == (IData)(vlTOPp->PSsOId)) 
                                            << 6U) 
                                           | (((6U 
                                                == (IData)(vlTOPp->PSsOId)) 
                                               << 5U) 
                                              | (((5U 
                                                   == (IData)(vlTOPp->PSsOId)) 
                                                  << 4U) 
                                                 | (((3U 
                                                      == (IData)(vlTOPp->PSsOId)) 
                                                     << 3U) 
                                                    | (((1U 
                                                         == (IData)(vlTOPp->PSsOId)) 
                                                        << 2U) 
                                                       | (((2U 
                                                            == (IData)(vlTOPp->PSsOId)) 
                                                           << 1U) 
                                                          | (0U 
                                                             == (IData)(vlTOPp->PSsOId))))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_sum_pack.sv:568: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_psum.b_select_add_lanes_cp: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSyWAC", 568, "");
        }
    }
    vlTOPp->PSTrjy = (((1U & (- (IData)((IData)(vlTOPp->PSQ6AV)))) 
                       | (3U & (- (IData)((IData)(vlTOPp->PS7yFp))))) 
                      | (5U & (- (IData)((IData)(vlTOPp->PSlTzP)))));
    vlTOPp->PSli5Y = (((1U & (- (IData)((IData)(vlTOPp->PShmEc)))) 
                       | (3U & (- (IData)((IData)(vlTOPp->PSL88w))))) 
                      | (5U & (- (IData)((IData)(vlTOPp->PSoMiO)))));
    vlTOPp->PSomLH = (1U & (((vlTOPp->PSmWu0 >> 0xaU) 
                             | (vlTOPp->PSmWu0 >> 9U)) 
                            | (IData)(vlTOPp->PSfPpK)));
    vlTOPp->PSBrBp = (1U & (((vlTOPp->PSmWu0 >> 0xaU) 
                             | (vlTOPp->PSmWu0 >> 9U)) 
                            | (IData)(vlTOPp->PSC1Ie)));
    vlTOPp->PSGVKP = (1U & (((- (IData)((IData)(vlTOPp->PSomLH))) 
                             >> 2U) & (vlTOPp->PSmWu0 
                                       >> 0x18U)));
    vlTOPp->PSTM3P = ((IData)(vlTOPp->PSomLH) & (vlTOPp->PSmWu0 
                                                 >> 0x1aU));
    vlTOPp->PSt13v = (1U & (((- (IData)((IData)(vlTOPp->PSBrBp))) 
                             >> 2U) & (vlTOPp->PSmWu0 
                                       >> 0x18U)));
    vlTOPp->PSYIIf = ((IData)(vlTOPp->PSBrBp) & (vlTOPp->PSmWu0 
                                                 >> 0x1aU));
    vlTOPp->PSeK6w = ((2U & ((0x1ffeU & (((((1U != 
                                             (3U & (IData)(vlTOPp->PS9O7F))) 
                                            & (IData)(vlTOPp->PSFzyt)) 
                                           << 1U) & 
                                          (vlTOPp->PSkRBo 
                                           >> 0x13U)) 
                                         | ((((IData)(vlTOPp->PSC61T) 
                                              & (~ (IData)(vlTOPp->PSFzyt))) 
                                             << 1U) 
                                            & (vlTOPp->PSkRBo 
                                               >> 0x13U)))) 
                             | (0x3ffeU & (((~ (IData)(vlTOPp->PSC61T)) 
                                            << 1U) 
                                           & (vlTOPp->PSkRBo 
                                              >> 0x12U))))) 
                      | (1U & (((~ (IData)(vlTOPp->PSC61T)) 
                                & (vlTOPp->PSkRBo >> 0x12U)) 
                               | (((IData)(vlTOPp->PSC61T) 
                                   & (~ (IData)(vlTOPp->PSFzyt))) 
                                  & (vlTOPp->PSkRBo 
                                     >> 0x13U)))));
    vlTOPp->PS3Cf0 = (3U & ((2U == (IData)(vlTOPp->PSsOId))
                             ? ((2U & (vlTOPp->PSkRBo 
                                       >> 0x13U)) | 
                                (1U & (vlTOPp->PSkRBo 
                                       >> 0x15U))) : 
                            (vlTOPp->PSkRBo >> 0x14U)));
    if (((((((((0U == (IData)(vlTOPp->PSqIQ4)) | ((2U 
                                                   == (IData)(vlTOPp->PSqIQ4)) 
                                                  | (1U 
                                                     == (IData)(vlTOPp->PSqIQ4)))) 
              | (3U == (IData)(vlTOPp->PSqIQ4))) | 
             (5U == (IData)(vlTOPp->PSqIQ4))) | (4U 
                                                 == (IData)(vlTOPp->PSqIQ4))) 
           | (6U == (IData)(vlTOPp->PSqIQ4))) | (7U 
                                                 == (IData)(vlTOPp->PSqIQ4))) 
         | (8U == (IData)(vlTOPp->PSqIQ4)))) {
        vlTOPp->PSTWo8 = ((0U == (IData)(vlTOPp->PSqIQ4))
                           ? 5U : (((2U == (IData)(vlTOPp->PSqIQ4)) 
                                    | (1U == (IData)(vlTOPp->PSqIQ4)))
                                    ? 5U : ((3U == (IData)(vlTOPp->PSqIQ4))
                                             ? 5U : 
                                            ((5U == (IData)(vlTOPp->PSqIQ4))
                                              ? 0xeU
                                              : ((4U 
                                                  == (IData)(vlTOPp->PSqIQ4))
                                                  ? 5U
                                                  : 
                                                 ((6U 
                                                   == (IData)(vlTOPp->PSqIQ4))
                                                   ? 0U
                                                   : 
                                                  ((7U 
                                                    == (IData)(vlTOPp->PSqIQ4))
                                                    ? 0U
                                                    : 5U)))))));
    } else {
        if ((9U == (IData)(vlTOPp->PSqIQ4))) {
            vlTOPp->PSTWo8 = 5U;
        }
    }
    if (((((((((0U == (IData)(vlTOPp->PSsOId)) | ((2U 
                                                   == (IData)(vlTOPp->PSsOId)) 
                                                  | (1U 
                                                     == (IData)(vlTOPp->PSsOId)))) 
              | (3U == (IData)(vlTOPp->PSsOId))) | 
             (5U == (IData)(vlTOPp->PSsOId))) | (6U 
                                                 == (IData)(vlTOPp->PSsOId))) 
           | (4U == (IData)(vlTOPp->PSsOId))) | (7U 
                                                 == (IData)(vlTOPp->PSsOId))) 
         | (8U == (IData)(vlTOPp->PSsOId)))) {
        vlTOPp->PSNMVQ = ((0U == (IData)(vlTOPp->PSsOId))
                           ? 0xe4U : (((2U == (IData)(vlTOPp->PSsOId)) 
                                       | (1U == (IData)(vlTOPp->PSsOId)))
                                       ? 0xd8U : ((3U 
                                                   == (IData)(vlTOPp->PSsOId))
                                                   ? 0xe4U
                                                   : 
                                                  ((5U 
                                                    == (IData)(vlTOPp->PSsOId))
                                                    ? 0x66U
                                                    : 
                                                   ((6U 
                                                     == (IData)(vlTOPp->PSsOId))
                                                     ? 0xd8U
                                                     : 
                                                    ((4U 
                                                      == (IData)(vlTOPp->PSsOId))
                                                      ? 0xd8U
                                                      : 0xe4U))))));
    } else {
        if ((9U == (IData)(vlTOPp->PSsOId))) {
            vlTOPp->PSNMVQ = 0xd8U;
        }
    }
    vlTOPp->PSBBDt = (3U & ((2U & (IData)(vlTOPp->PS3Cf0))
                             ? ((IData)(vlTOPp->PSTWo8) 
                                >> 2U) : (IData)(vlTOPp->PSTWo8)));
    vlTOPp->PSbBp6 = (3U & (((2U & (IData)(vlTOPp->PS3Cf0))
                              ? ((IData)(vlTOPp->PSNMVQ) 
                                 >> 4U) : (IData)(vlTOPp->PSNMVQ)) 
                            >> 2U));
    vlTOPp->PS7TJU = (3U & ((2U & (IData)(vlTOPp->PS3Cf0))
                             ? ((IData)(vlTOPp->PSNMVQ) 
                                >> 4U) : (IData)(vlTOPp->PSNMVQ)));
    vlTOPp->PSeRLx = ((8U & (IData)(vlTOPp->PSqIQ4))
                       ? ((4U & (IData)(vlTOPp->PSqIQ4))
                           ? 0U : ((2U & (IData)(vlTOPp->PSqIQ4))
                                    ? 0U : 1U)) : (
                                                   (4U 
                                                    & (IData)(vlTOPp->PSqIQ4))
                                                    ? 
                                                   ((2U 
                                                     & (IData)(vlTOPp->PSqIQ4))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(vlTOPp->PSqIQ4))
                                                      ? 2U
                                                      : 3U)
                                                     : 
                                                    ((1U 
                                                      & (IData)(vlTOPp->PSqIQ4))
                                                      ? 3U
                                                      : 2U))
                                                    : 
                                                   ((2U 
                                                     & (IData)(vlTOPp->PSqIQ4))
                                                     ? 
                                                    ((1U 
                                                      & (IData)(vlTOPp->PSqIQ4))
                                                      ? 3U
                                                      : 
                                                     ((1U 
                                                       & (IData)(vlTOPp->PS3Cf0))
                                                       ? 6U
                                                       : 5U))
                                                     : 
                                                    ((1U 
                                                      & (IData)(vlTOPp->PSqIQ4))
                                                      ? 
                                                     ((1U 
                                                       & (IData)(vlTOPp->PS3Cf0))
                                                       ? 6U
                                                       : 5U)
                                                      : 
                                                     ((1U 
                                                       & (IData)(vlTOPp->PS3Cf0))
                                                       ? 7U
                                                       : 4U)))));
    vlTOPp->PSl9qC = ((0xcU & (((1U & (vlTOPp->PSkRBo 
                                       >> 6U)) + (1U 
                                                  & (vlTOPp->PSZS2T 
                                                     >> 0xeU))) 
                               << 2U)) | (3U & (vlTOPp->PSZS2T 
                                                >> 0xcU)));
    vlTOPp->PSil0q = (((IData)(vlTOPp->PSeRLx) << 1U) 
                      | (IData)(vlTOPp->PSdBBF));
    vlTOPp->PSdexP = vlTOPp->PSXzAI[vlTOPp->PSil0q];
    vlTOPp->PSCNEK = vlTOPp->PS6rRy[vlTOPp->PSil0q];
    vlTOPp->PSdeqH = vlTOPp->PScAqX[vlTOPp->PSil0q];
    vlTOPp->PSMNgS = vlTOPp->PSiPQd[vlTOPp->PSil0q];
    vlTOPp->PSpx9w = (((IData)(vlTOPp->PSeRLx) << 1U) 
                      | (IData)(vlTOPp->PSdBBF));
    vlTOPp->PSr4Yb = vlTOPp->PSdd7t[vlTOPp->PSpx9w];
    vlTOPp->PSuaB6 = vlTOPp->PSU6do[vlTOPp->PSpx9w];
    vlTOPp->PSnipo = vlTOPp->PSpD9E[vlTOPp->PSpx9w];
    vlTOPp->PS9kUw = vlTOPp->PSyTzH[vlTOPp->PSpx9w];
    vlTOPp->PSB0Zg = (((IData)(vlTOPp->PSeRLx) << 1U) 
                      | (IData)(vlTOPp->PSdBBF));
    vlTOPp->PSbiBT = vlTOPp->PSyXtZ[vlTOPp->PSB0Zg];
    vlTOPp->PScA6b = vlTOPp->PSK1fX[vlTOPp->PSB0Zg];
    vlTOPp->PShx8v = vlTOPp->PSmznw[vlTOPp->PSB0Zg];
    vlTOPp->PSiyhc = vlTOPp->PSCgfa[vlTOPp->PSB0Zg];
    vlTOPp->PSnYJw = (((IData)(vlTOPp->PSeRLx) << 1U) 
                      | (IData)(vlTOPp->PSdBBF));
    vlTOPp->PS7wBP = vlTOPp->PSaixf[vlTOPp->PSnYJw];
    vlTOPp->PSdXQ4 = vlTOPp->PSkXZB[vlTOPp->PSnYJw];
    vlTOPp->PSMLQP = vlTOPp->PSyCGH[vlTOPp->PSnYJw];
    vlTOPp->PS1Cew = vlTOPp->PSkXk4[vlTOPp->PSnYJw];
}

VL_INLINE_OPT void Vtop::PSmjMp(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSmjMp\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    WData PSuAjl[14];
    WData PSx6tN[6];
    // Body
    if (((IData)(vlTOPp->PSlVO1) & (2U == (3U & (IData)(vlTOPp->PSgGSt))))) {
        vlTOPp->PSeDJ3 = (0x3ffffffffULL & VL_SHIFTRS_QQI(62,62,32, 
                                                          (0x3fffffffffffffffULL 
                                                           & VL_MULS_QQQ(62,62,62, 0xb504f33ULL, 
                                                                         (0x3fffffffffffffffULL 
                                                                          & VL_EXTENDS_QI(62,31, 
                                                                                (0x7fffffffU 
                                                                                & (((3U 
                                                                                == (IData)(vlTOPp->PSoIht)) 
                                                                                | (6U 
                                                                                == (IData)(vlTOPp->PSoIht)))
                                                                                 ? (IData)(vlTOPp->PSXWDp)
                                                                                 : 
                                                                                (((4U 
                                                                                == (IData)(vlTOPp->PSoIht)) 
                                                                                | (5U 
                                                                                == (IData)(vlTOPp->PSoIht)))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSXWDp 
                                                                                >> 0x1fU))
                                                                                 : 0U))))))), 0x19U));
    }
    if (((2U == (3U & (IData)(vlTOPp->PSgGSt))) & (0U 
                                                   == (IData)(vlTOPp->PSoIht)))) {
        vlTOPp->PSswwk = vlTOPp->PSpBpA;
    }
    if ((1U == (3U & (IData)(vlTOPp->PSgGSt)))) {
        PSuAjl[1U] = ((0xf0000000U & (vlTOPp->PSky5C[0U] 
                                      << 0x1cU)) | (IData)(
                                                           (vlTOPp->PSpBpA 
                                                            >> 0x20U)));
        PSuAjl[2U] = ((0xfffffffU & (vlTOPp->PSky5C[0U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[1U] 
                                                   << 0x1cU)));
        PSuAjl[3U] = ((0xfffffffU & (vlTOPp->PSky5C[1U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[2U] 
                                                   << 0x1cU)));
        PSuAjl[4U] = ((0xfffffffU & (vlTOPp->PSky5C[2U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[3U] 
                                                   << 0x1cU)));
        PSuAjl[5U] = ((0xfffffffU & (vlTOPp->PSky5C[3U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[4U] 
                                                   << 0x1cU)));
        PSuAjl[6U] = ((0xfffffffU & (vlTOPp->PSky5C[4U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[5U] 
                                                   << 0x1cU)));
        PSuAjl[7U] = ((0xfffffffU & (vlTOPp->PSky5C[5U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[6U] 
                                                   << 0x1cU)));
        PSuAjl[8U] = ((0xfffffffU & (vlTOPp->PSky5C[6U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[7U] 
                                                   << 0x1cU)));
        PSuAjl[9U] = ((0xfffffffU & (vlTOPp->PSky5C[7U] 
                                     >> 4U)) | (0xf0000000U 
                                                & (vlTOPp->PSky5C[8U] 
                                                   << 0x1cU)));
        PSuAjl[0xaU] = ((0xfffffffU & (vlTOPp->PSky5C[8U] 
                                       >> 4U)) | (0xf0000000U 
                                                  & (vlTOPp->PSky5C[9U] 
                                                     << 0x1cU)));
        PSuAjl[0xbU] = ((0xfffffffU & (vlTOPp->PSky5C[9U] 
                                       >> 4U)) | (0xf0000000U 
                                                  & (vlTOPp->PSky5C[0xaU] 
                                                     << 0x1cU)));
        PSuAjl[0xcU] = ((0xfffffffU & (vlTOPp->PSky5C[0xaU] 
                                       >> 4U)) | (0xf0000000U 
                                                  & (vlTOPp->PSky5C[0xbU] 
                                                     << 0x1cU)));
        PSuAjl[0xdU] = (0xfU & (vlTOPp->PSky5C[0xbU] 
                                >> 4U));
        vlTOPp->PSky5C[0U] = (IData)(vlTOPp->PSpBpA);
        vlTOPp->PSky5C[1U] = PSuAjl[1U];
        vlTOPp->PSky5C[2U] = PSuAjl[2U];
        vlTOPp->PSky5C[3U] = PSuAjl[3U];
        vlTOPp->PSky5C[4U] = PSuAjl[4U];
        vlTOPp->PSky5C[5U] = PSuAjl[5U];
        vlTOPp->PSky5C[6U] = PSuAjl[6U];
        vlTOPp->PSky5C[7U] = PSuAjl[7U];
        vlTOPp->PSky5C[8U] = PSuAjl[8U];
        vlTOPp->PSky5C[9U] = PSuAjl[9U];
        vlTOPp->PSky5C[0xaU] = PSuAjl[0xaU];
        vlTOPp->PSky5C[0xbU] = PSuAjl[0xbU];
        vlTOPp->PSky5C[0xcU] = PSuAjl[0xcU];
        vlTOPp->PSky5C[0xdU] = PSuAjl[0xdU];
    }
    if ((1U == (3U & (IData)(vlTOPp->PSgGSt)))) {
        PSx6tN[1U] = ((0xfc000000U & (vlTOPp->PSMWMF[0U] 
                                      << 0x1aU)) | (IData)(
                                                           (vlTOPp->PSfDoL 
                                                            >> 0x20U)));
        PSx6tN[2U] = ((0x3ffffffU & (vlTOPp->PSMWMF[0U] 
                                     >> 6U)) | (0xfc000000U 
                                                & (vlTOPp->PSMWMF[1U] 
                                                   << 0x1aU)));
        PSx6tN[3U] = ((0x3ffffffU & (vlTOPp->PSMWMF[1U] 
                                     >> 6U)) | (0xfc000000U 
                                                & (vlTOPp->PSMWMF[2U] 
                                                   << 0x1aU)));
        PSx6tN[4U] = ((0x3ffffffU & (vlTOPp->PSMWMF[2U] 
                                     >> 6U)) | (0xfc000000U 
                                                & (vlTOPp->PSMWMF[3U] 
                                                   << 0x1aU)));
        PSx6tN[5U] = (0x3fffU & (vlTOPp->PSMWMF[3U] 
                                 >> 6U));
        vlTOPp->PSMWMF[0U] = (IData)(vlTOPp->PSfDoL);
        vlTOPp->PSMWMF[1U] = PSx6tN[1U];
        vlTOPp->PSMWMF[2U] = PSx6tN[2U];
        vlTOPp->PSMWMF[3U] = PSx6tN[3U];
        vlTOPp->PSMWMF[4U] = PSx6tN[4U];
        vlTOPp->PSMWMF[5U] = PSx6tN[5U];
    }
    vlTOPp->PSk1Jl[0U] = (IData)(vlTOPp->PSswwk);
    vlTOPp->PSk1Jl[1U] = ((0xf0000000U & (vlTOPp->PSky5C[0U] 
                                          << 0x1cU)) 
                          | (IData)((vlTOPp->PSswwk 
                                     >> 0x20U)));
    vlTOPp->PSk1Jl[2U] = ((0xfffffffU & (vlTOPp->PSky5C[0U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[1U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[3U] = ((0xfffffffU & (vlTOPp->PSky5C[1U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[2U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[4U] = ((0xfffffffU & (vlTOPp->PSky5C[2U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[3U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[5U] = ((0xfffffffU & (vlTOPp->PSky5C[3U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[4U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[6U] = ((0xfffffffU & (vlTOPp->PSky5C[4U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[5U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[7U] = ((0xfffffffU & (vlTOPp->PSky5C[5U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[6U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[8U] = ((0xfffffffU & (vlTOPp->PSky5C[6U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[7U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[9U] = ((0xfffffffU & (vlTOPp->PSky5C[7U] 
                                         >> 4U)) | 
                          (0xf0000000U & (vlTOPp->PSky5C[8U] 
                                          << 0x1cU)));
    vlTOPp->PSk1Jl[0xaU] = ((0xfffffffU & (vlTOPp->PSky5C[8U] 
                                           >> 4U)) 
                            | (0xf0000000U & (vlTOPp->PSky5C[9U] 
                                              << 0x1cU)));
    vlTOPp->PSk1Jl[0xbU] = ((0xfffffffU & (vlTOPp->PSky5C[9U] 
                                           >> 4U)) 
                            | (0xf0000000U & (vlTOPp->PSky5C[0xaU] 
                                              << 0x1cU)));
    vlTOPp->PSk1Jl[0xcU] = ((0xfffffffU & (vlTOPp->PSky5C[0xaU] 
                                           >> 4U)) 
                            | (0xf0000000U & (vlTOPp->PSky5C[0xbU] 
                                              << 0x1cU)));
    vlTOPp->PSk1Jl[0xdU] = ((0xfffffffU & (vlTOPp->PSky5C[0xbU] 
                                           >> 4U)) 
                            | (0xf0000000U & (vlTOPp->PSky5C[0xcU] 
                                              << 0x1cU)));
    vlTOPp->PSk1Jl[0xeU] = ((0xfffffffU & (vlTOPp->PSky5C[0xcU] 
                                           >> 4U)) 
                            | (0xf0000000U & (vlTOPp->PSky5C[0xdU] 
                                              << 0x1cU)));
}

VL_INLINE_OPT void Vtop::PSJbko(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSJbko\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSxVf8 = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                       ? vlTOPp->CPWDATA : ((((IData)(vlTOPp->PSIBIl) 
                                              == (IData)(vlTOPp->PSmXox)) 
                                             & (IData)(vlTOPp->PS8b2k))
                                             ? vlTOPp->PS9NdB
                                             : vlTOPp->PSAfRr
                                            [vlTOPp->PSIBIl]));
    vlTOPp->PSBOMt = ((0x1ffffffU & vlTOPp->PSBOMt) 
                      | ((((IData)(vlTOPp->PShSkw) 
                           & (~ (IData)(vlTOPp->PSwU9d))) 
                          & (IData)(vlTOPp->PSOksm)) 
                         << 0x19U));
    vlTOPp->PSBOMt = ((0x2ffffffU & vlTOPp->PSBOMt) 
                      | ((((IData)(vlTOPp->PShSkw) 
                           & (~ (IData)(vlTOPp->PSwU9d))) 
                          & (IData)(vlTOPp->PSzcVn)) 
                         << 0x18U));
    vlTOPp->PSBOMt = ((0x3bfffffU & vlTOPp->PSBOMt) 
                      | ((((IData)(vlTOPp->PShSkw) 
                           & (IData)(vlTOPp->PSwU9d)) 
                          & (IData)(vlTOPp->PSzcVn)) 
                         << 0x16U));
    vlTOPp->PSBOMt = ((0x37fffffU & vlTOPp->PSBOMt) 
                      | ((((IData)(vlTOPp->PShSkw) 
                           & (~ (IData)(vlTOPp->PSwU9d))) 
                          & (IData)(vlTOPp->PSdwOG)) 
                         << 0x17U));
    vlTOPp->PSBOMt = ((0x3dfffffU & vlTOPp->PSBOMt) 
                      | ((((IData)(vlTOPp->PShSkw) 
                           & (IData)(vlTOPp->PSwU9d)) 
                          & (IData)(vlTOPp->PSdwOG)) 
                         << 0x15U));
    vlTOPp->PSBOMt = ((0x3fffe00U & vlTOPp->PSBOMt) 
                      | (0x1ffU & ((IData)(vlTOPp->bypass_cmd_buffer_i)
                                    ? (IData)(vlTOPp->CPOPC)
                                    : vlTOPp->PSvipm)));
    vlTOPp->PSBOMt = ((0x3e001ffU & vlTOPp->PSBOMt) 
                      | (0x1ffe00U & (((IData)(vlTOPp->bypass_cmd_buffer_i)
                                        ? (IData)(vlTOPp->CPREGS)
                                        : (vlTOPp->PSvipm 
                                           >> 9U)) 
                                      << 9U)));
    vlTOPp->PSuviw = ((IData)(vlTOPp->PSJWTq) ? vlTOPp->PSxVf8
                       : vlTOPp->PSw2Xl);
    vlTOPp->PScGh3 = ((0x7f000U & (vlTOPp->PSBOMt << 0xbU)) 
                      | (0xfffU & (vlTOPp->PSBOMt >> 9U)));
    vlTOPp->PSDftA = ((0x1ff7fffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x1fU));
    vlTOPp->PSDftA = ((0x1ffefffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((1U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x1cU));
    vlTOPp->PSDftA = ((0x1ff9fffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0x3feU & 
                                           ((((2U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSBOMt 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U)))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x16U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((4U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSBOMt 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U)))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x17U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 0x1dU));
    vlTOPp->PSDftA = ((0x1fff7ffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((3U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x17U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x1bU));
    vlTOPp->PSDftA = ((0x1ffffffbfffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x15U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0xeU));
    vlTOPp->PSDftA = ((0x1ffffffffdfULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((1U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x15U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 5U));
    vlTOPp->PSDftA = ((0x1fff8ffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0x3fcU & 
                                           ((((0U == 
                                               ((0x38U 
                                                 & (vlTOPp->PSBOMt 
                                                    >> 2U)) 
                                                | (7U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U)))) 
                                              << 2U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x16U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 2U))) 
                                          | ((0xfeU 
                                              & ((((0U 
                                                    == 
                                                    (0x7fU 
                                                     & (vlTOPp->PSBOMt 
                                                        >> 1U))) 
                                                   << 1U) 
                                                  & (vlTOPp->PSBOMt 
                                                     >> 0x18U)) 
                                                 & ((~ 
                                                     (vlTOPp->PSBOMt 
                                                      >> 8U)) 
                                                    << 1U))) 
                                             | (((1U 
                                                  == 
                                                  (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                                 & (vlTOPp->PSBOMt 
                                                    >> 0x19U)) 
                                                & (~ 
                                                   (vlTOPp->PSBOMt 
                                                    >> 8U))))))) 
                         << 0x18U));
    vlTOPp->PSDftA = ((0x1ffffffff3fULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((5U == 
                                               (0x7fU 
                                                & (vlTOPp->PSBOMt 
                                                   >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x16U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 6U));
    vlTOPp->PSDftA = ((0x1fffffffff7ULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x17U == 
                                            (0x7fU 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 3U));
    vlTOPp->PSDftA = ((0x1ffff7fffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((2U == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x17U));
    vlTOPp->PSDftA = ((0x1ffffdfffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x12U == 
                                            (0x7fU 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x15U));
    vlTOPp->PSDftA = ((0x1ffffbfffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x13U == 
                                            (0x7fU 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x16U));
    vlTOPp->PSDftA = ((0x1ffffefffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((3U == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x14U));
    vlTOPp->PSDftA = ((0x1ffffffefffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((4U == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0xcU));
    vlTOPp->PSDftA = ((0x1f7ffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x15U == 
                                            (0x7fU 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x23U));
    vlTOPp->PSDftA = ((0x1fffffbffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((8U == (0x78U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x12U));
    vlTOPp->PSDftA = ((0x1fffffffeffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x28U == 
                                            (0x78U 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 8U));
    vlTOPp->PSDftA = ((0x1ffffff7fffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((1U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x18U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0xfU));
    vlTOPp->PSDftA = ((0x1fffffff3ffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0x1feU & 
                                           ((((8U == 
                                               (0x38U 
                                                & ((0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U))))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x17U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x10U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSBOMt 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSBOMt 
                                                            >> 1U))))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x18U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 0xaU));
    vlTOPp->PSDftA = ((0x1fffffeffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((6U == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x10U));
    vlTOPp->PSDftA = ((0x1fffff7ffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((7U == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x13U));
    vlTOPp->PSDftA = ((0x1fffffdffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x11U));
    vlTOPp->PSDftA = ((0x1ffffffdfffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((1U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0xdU));
    vlTOPp->PSDftA = ((0x1fffffffdffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((2U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 9U));
    vlTOPp->PSDftA = ((0x1ffffffffefULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((3U == (0xfU 
                                                   & vlTOPp->PSBOMt)) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x16U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 4U));
    vlTOPp->PSDftA = ((0x13fffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((0x10U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x11U 
                                               == (0x7fU 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 0x26U));
    vlTOPp->PSDftA = ((0xffffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((2U == (
                                                   (0x38U 
                                                    & (vlTOPp->PSBOMt 
                                                       >> 2U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 1U)))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x18U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x28U));
    vlTOPp->PSDftA = ((0x1feffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((((0x14U == 
                                            (0x7fU 
                                             & (vlTOPp->PSBOMt 
                                                >> 1U))) 
                                           & (vlTOPp->PSBOMt 
                                              >> 0x19U)) 
                                          & (~ (vlTOPp->PSBOMt 
                                                >> 8U))))) 
                         << 0x20U));
    vlTOPp->PSDftA = ((0x1f9ffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0x1feU & 
                                           ((((0x18U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSBOMt 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSBOMt 
                                                            >> 1U))))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x17U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x20U 
                                               == (0x38U 
                                                   & ((0x38U 
                                                       & (vlTOPp->PSBOMt 
                                                          >> 2U)) 
                                                      | (7U 
                                                         & (vlTOPp->PSBOMt 
                                                            >> 1U))))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x18U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 0x21U));
    vlTOPp->PSDftA = ((0x1cfffffffffULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((0xfeU & 
                                           ((((0x18U 
                                               == (0x78U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                              << 1U) 
                                             & (vlTOPp->PSBOMt 
                                                >> 0x18U)) 
                                            & ((~ (vlTOPp->PSBOMt 
                                                   >> 8U)) 
                                               << 1U))) 
                                          | (((0x20U 
                                               == (0x78U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 1U))) 
                                              & (vlTOPp->PSBOMt 
                                                 >> 0x19U)) 
                                             & (~ (vlTOPp->PSBOMt 
                                                   >> 8U)))))) 
                         << 0x24U));
    vlTOPp->PSgb70 = (1U & ((vlTOPp->PSBOMt >> 0x19U) 
                            & (vlTOPp->PSBOMt >> 8U)));
    vlTOPp->PS2Q17 = (1U & ((vlTOPp->PSBOMt >> 0x18U) 
                            & (vlTOPp->PSBOMt >> 8U)));
    vlTOPp->PShVxw = ((0x1f80000U & vlTOPp->PShVxw) 
                      | vlTOPp->PScGh3);
    vlTOPp->PSDftA = ((0x1fffffffffeULL & vlTOPp->PSDftA) 
                      | (IData)((IData)(vlTOPp->PS2Q17)));
    vlTOPp->PSZR0z = ((0xfffffbfU & vlTOPp->PSZR0z) 
                      | ((IData)(vlTOPp->PS2Q17) << 6U));
    vlTOPp->PSOfWn = ((IData)(vlTOPp->PS2Q17) | (IData)(vlTOPp->PSgb70));
    vlTOPp->PSMyB7 = (0x7fU & ((IData)(vlTOPp->PS2Q17)
                                ? ((0x70U & (vlTOPp->PSBOMt 
                                             >> 1U)) 
                                   | (7U & (vlTOPp->PSBOMt 
                                            >> 1U)))
                                : (vlTOPp->PSBOMt >> 1U)));
    vlTOPp->PSZR0z = ((0xffffffU & vlTOPp->PSZR0z) 
                      | ((0x8000000U & ((IData)(vlTOPp->PSMyB7) 
                                        << 0x17U)) 
                         | ((((IData)(vlTOPp->PSOfWn) 
                              & (2U == (3U & ((IData)(vlTOPp->PSMyB7) 
                                              >> 5U)))) 
                             << 0x1aU) | ((((IData)(vlTOPp->PSOfWn) 
                                            & (1U == 
                                               (3U 
                                                & ((IData)(vlTOPp->PSMyB7) 
                                                   >> 5U)))) 
                                           << 0x19U) 
                                          | (((IData)(vlTOPp->PSOfWn) 
                                              & (0U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlTOPp->PSMyB7) 
                                                     >> 5U)))) 
                                             << 0x18U)))));
    vlTOPp->PSIhM9 = ((IData)(vlTOPp->PSOfWn) & (3U 
                                                 == 
                                                 (3U 
                                                  & ((IData)(vlTOPp->PSMyB7) 
                                                     >> 5U))));
    vlTOPp->PSZR0z = ((0xffffff0U & vlTOPp->PSZR0z) 
                      | ((- (IData)((IData)(vlTOPp->PSIhM9))) 
                         & ((8U & ((IData)(vlTOPp->PSMyB7) 
                                   >> 1U)) | (7U & (IData)(vlTOPp->PSMyB7)))));
    vlTOPp->PSULuG = ((- (IData)((IData)(vlTOPp->PSOfWn))) 
                      & ((0x20U & ((~ (IData)(vlTOPp->PSIhM9)) 
                                   << 5U)) | (0x1fU 
                                              & (IData)(vlTOPp->PSMyB7))));
    vlTOPp->PSkRDq = ((- (IData)((IData)(vlTOPp->PSOfWn))) 
                      & ((0x100U & ((~ (IData)(vlTOPp->PSIhM9)) 
                                    << 8U)) | ((0xf8U 
                                                & ((IData)(vlTOPp->PSMyB7) 
                                                   << 3U)) 
                                               | ((6U 
                                                   & (vlTOPp->PSBOMt 
                                                      >> 0x12U)) 
                                                  | (0U 
                                                     != 
                                                     (3U 
                                                      & (vlTOPp->PSBOMt 
                                                         >> 0x11U)))))));
    vlTOPp->PSZR0z = ((0xffbffffU & vlTOPp->PSZR0z) 
                      | ((0x39U == (IData)(vlTOPp->PSULuG)) 
                         << 0x12U));
    vlTOPp->PSZR0z = ((0xfffff7fU & vlTOPp->PSZR0z) 
                      | ((0x160U == (0x178U & (IData)(vlTOPp->PSkRDq))) 
                         << 7U));
    vlTOPp->PSZR0z = ((0xf0fffffU & vlTOPp->PSZR0z) 
                      | (((0x20U == (IData)(vlTOPp->PSULuG)) 
                          << 0x17U) | (((0x30U == (IData)(vlTOPp->PSULuG)) 
                                        << 0x16U) | 
                                       ((((0x21U == (IData)(vlTOPp->PSULuG)) 
                                          | (0x160U 
                                             == (IData)(vlTOPp->PSkRDq))) 
                                         << 0x15U) 
                                        | (((0x31U 
                                             == (IData)(vlTOPp->PSULuG)) 
                                            | (0x1e0U 
                                               == (IData)(vlTOPp->PSkRDq))) 
                                           << 0x14U)))));
    vlTOPp->PSZR0z = ((0xffcffffU & vlTOPp->PSZR0z) 
                      | (((0x27U == (0x2fU & (IData)(vlTOPp->PSULuG))) 
                          << 0x11U) | (((0x28U == (0x2fU 
                                                   & (IData)(vlTOPp->PSULuG))) 
                                        | (0x1e4U == (IData)(vlTOPp->PSkRDq))) 
                                       << 0x10U)));
    vlTOPp->PSZR0z = ((0xff7ffffU & vlTOPp->PSZR0z) 
                      | (((0x29U == (IData)(vlTOPp->PSULuG)) 
                          | (0x162U == (IData)(vlTOPp->PSkRDq))) 
                         << 0x13U));
    vlTOPp->PSZR0z = ((0xfff00ffU & vlTOPp->PSZR0z) 
                      | (((0x24U == (0x2fU & (IData)(vlTOPp->PSULuG))) 
                          << 0xfU) | ((((0x25U == (0x2fU 
                                                   & (IData)(vlTOPp->PSULuG))) 
                                        | (0x1e2U == (IData)(vlTOPp->PSkRDq))) 
                                       << 0xeU) | (
                                                   ((0x2fU 
                                                     == 
                                                     (0x2fU 
                                                      & (IData)(vlTOPp->PSULuG))) 
                                                    << 0xdU) 
                                                   | ((((0x2eU 
                                                         == 
                                                         (0x2fU 
                                                          & (IData)(vlTOPp->PSULuG))) 
                                                        | (0x161U 
                                                           == 
                                                           (0x17fU 
                                                            & (IData)(vlTOPp->PSkRDq)))) 
                                                       << 0xcU) 
                                                      | (((0x3dU 
                                                           == (IData)(vlTOPp->PSULuG)) 
                                                          << 0xbU) 
                                                         | (((0x22U 
                                                              == (IData)(vlTOPp->PSULuG)) 
                                                             << 0xaU) 
                                                            | (((0x23U 
                                                                 == 
                                                                 (0x2fU 
                                                                  & (IData)(vlTOPp->PSULuG))) 
                                                                << 9U) 
                                                               | ((0x2dU 
                                                                   == (IData)(vlTOPp->PSULuG)) 
                                                                  << 8U)))))))));
    vlTOPp->PSZR0z = ((0xfffffcfU & vlTOPp->PSZR0z) 
                      | (0x30U & (((- (IData)((0x160U 
                                               == (0x178U 
                                                   & (IData)(vlTOPp->PSkRDq))))) 
                                   << 4U) & (vlTOPp->PSBOMt 
                                             >> 0xdU))));
    vlTOPp->PSDftA = ((0x1fffffffffdULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)((1U & (vlTOPp->PSZR0z 
                                                >> 7U)))) 
                         << 1U));
    vlTOPp->PSDftA = ((0x1fffffffffbULL & vlTOPp->PSDftA) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSgb70) 
                                          & (~ (vlTOPp->PSZR0z 
                                                >> 7U))))) 
                         << 2U));
    if (Verilated::assertOn()) {
        if (VL_UNLIKELY((1U & (~ VL_ONEHOT0_Q(vlTOPp->PSDftA))))) {
            VL_WRITEF("[%0t] %%Error: beco_opcodes.sv:655: Assertion failed in %Ntop.bescoproc.u_beco_decode.u_besopcodes: 'assert' failed.\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSsE4R", 655, "");
        }
    }
    vlTOPp->CPERROR = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                        ? ((IData)(vlTOPp->PShSkw) 
                           & (~ (IData)((0U != vlTOPp->PSDftA))))
                        : ((IData)(vlTOPp->PS9sgf) 
                           & (IData)(vlTOPp->PStyll)));
}

VL_INLINE_OPT void Vtop::PSzhwN(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSzhwN\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSoIht = vlTOPp->PSNU31;
    if ((1U & (~ VL_ONEHOT_I((((7U == (IData)(vlTOPp->PSoIht)) 
                               << 7U) | (((6U == (IData)(vlTOPp->PSoIht)) 
                                          << 6U) | 
                                         (((5U == (IData)(vlTOPp->PSoIht)) 
                                           << 5U) | 
                                          (((4U == (IData)(vlTOPp->PSoIht)) 
                                            << 4U) 
                                           | (((3U 
                                                == (IData)(vlTOPp->PSoIht)) 
                                               << 3U) 
                                              | (((2U 
                                                   == (IData)(vlTOPp->PSoIht)) 
                                                  << 2U) 
                                                 | (((1U 
                                                      == (IData)(vlTOPp->PSoIht)) 
                                                     << 1U) 
                                                    | (0U 
                                                       == (IData)(vlTOPp->PSoIht))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_fft8.sv:417: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_fft: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSdoij", 417, "");
        }
    }
    if (((((((((0U == (IData)(vlTOPp->PSoIht)) | (1U 
                                                  == (IData)(vlTOPp->PSoIht))) 
              | (2U == (IData)(vlTOPp->PSoIht))) | 
             (3U == (IData)(vlTOPp->PSoIht))) | (4U 
                                                 == (IData)(vlTOPp->PSoIht))) 
           | (5U == (IData)(vlTOPp->PSoIht))) | (6U 
                                                 == (IData)(vlTOPp->PSoIht))) 
         | (7U == (IData)(vlTOPp->PSoIht)))) {
        vlTOPp->PSfArV = (0x3fffffffU & ((0U == (IData)(vlTOPp->PSoIht))
                                          ? (vlTOPp->PSk1Jl[0xeU] 
                                             >> 2U)
                                          : ((1U == (IData)(vlTOPp->PSoIht))
                                              ? ((vlTOPp->PSk1Jl[0xeU] 
                                                  << 0x1cU) 
                                                 | (vlTOPp->PSk1Jl[0xdU] 
                                                    >> 4U))
                                              : ((2U 
                                                  == (IData)(vlTOPp->PSoIht))
                                                  ? 
                                                 ((vlTOPp->PSk1Jl[8U] 
                                                   << 0x10U) 
                                                  | (vlTOPp->PSk1Jl[7U] 
                                                     >> 0x10U))
                                                  : 
                                                 ((3U 
                                                   == (IData)(vlTOPp->PSoIht))
                                                   ? 
                                                  ((vlTOPp->PSk1Jl[9U] 
                                                    << 0x12U) 
                                                   | (vlTOPp->PSk1Jl[8U] 
                                                      >> 0xeU))
                                                   : 
                                                  ((4U 
                                                    == (IData)(vlTOPp->PSoIht))
                                                    ? 
                                                   ((vlTOPp->PSk1Jl[0xcU] 
                                                     << 0x18U) 
                                                    | (vlTOPp->PSk1Jl[0xbU] 
                                                       >> 8U))
                                                    : 
                                                   ((5U 
                                                     == (IData)(vlTOPp->PSoIht))
                                                     ? 
                                                    ((vlTOPp->PSk1Jl[0xdU] 
                                                      << 0x1aU) 
                                                     | (vlTOPp->PSk1Jl[0xcU] 
                                                        >> 6U))
                                                     : 
                                                    ((6U 
                                                      == (IData)(vlTOPp->PSoIht))
                                                      ? 
                                                     ((vlTOPp->PSk1Jl[0xbU] 
                                                       << 0x16U) 
                                                      | (vlTOPp->PSk1Jl[0xaU] 
                                                         >> 0xaU))
                                                      : 
                                                     ((vlTOPp->PSk1Jl[0xaU] 
                                                       << 0x14U) 
                                                      | (vlTOPp->PSk1Jl[9U] 
                                                         >> 0xcU))))))))));
    }
    if (((((((((0U == (IData)(vlTOPp->PSoIht)) | (1U 
                                                  == (IData)(vlTOPp->PSoIht))) 
              | (2U == (IData)(vlTOPp->PSoIht))) | 
             (3U == (IData)(vlTOPp->PSoIht))) | (4U 
                                                 == (IData)(vlTOPp->PSoIht))) 
           | (5U == (IData)(vlTOPp->PSoIht))) | (6U 
                                                 == (IData)(vlTOPp->PSoIht))) 
         | (7U == (IData)(vlTOPp->PSoIht)))) {
        vlTOPp->PS2DnQ = (0x7fffffffU & ((0U == (IData)(vlTOPp->PSoIht))
                                          ? VL_EXTENDS_II(31,30, 
                                                          (0x3fffffffU 
                                                           & ((vlTOPp->PSk1Jl[7U] 
                                                               << 0xeU) 
                                                              | (vlTOPp->PSk1Jl[6U] 
                                                                 >> 0x12U))))
                                          : ((1U == (IData)(vlTOPp->PSoIht))
                                              ? VL_EXTENDS_II(31,30, 
                                                              (0x3fffffffU 
                                                               & vlTOPp->PSk1Jl[0U]))
                                              : ((2U 
                                                  == (IData)(vlTOPp->PSoIht))
                                                  ? 
                                                 VL_EXTENDS_II(31,30, 
                                                               (0x3fffffffU 
                                                                & ((vlTOPp->PSk1Jl[6U] 
                                                                    << 0xcU) 
                                                                   | (vlTOPp->PSk1Jl[5U] 
                                                                      >> 0x14U))))
                                                  : 
                                                 ((3U 
                                                   == (IData)(vlTOPp->PSoIht))
                                                   ? 
                                                  VL_EXTENDS_II(31,30, 
                                                                (0x3fffffffU 
                                                                 & ((vlTOPp->PSk1Jl[1U] 
                                                                     << 2U) 
                                                                    | (vlTOPp->PSk1Jl[0U] 
                                                                       >> 0x1eU))))
                                                   : 
                                                  ((4U 
                                                    == (IData)(vlTOPp->PSoIht))
                                                    ? (IData)(
                                                              (vlTOPp->PSeDJ3 
                                                               >> 3U))
                                                    : 
                                                   ((5U 
                                                     == (IData)(vlTOPp->PSoIht))
                                                     ? (IData)(
                                                               (vlTOPp->PSeDJ3 
                                                                >> 3U))
                                                     : 
                                                    ((6U 
                                                      == (IData)(vlTOPp->PSoIht))
                                                      ? (IData)(
                                                                (vlTOPp->PSeDJ3 
                                                                 >> 3U))
                                                      : (IData)(
                                                                (vlTOPp->PSeDJ3 
                                                                 >> 3U))))))))));
    }
    vlTOPp->PSgGSt = ((IData)(vlTOPp->rst_n) ? (((IData)(vlTOPp->PS0Bpl) 
                                                 | (IData)(vlTOPp->PSG83Y))
                                                 ? vlTOPp->PSGgvp
                                                 : 0ULL)
                       : 0ULL);
    vlTOPp->PSsCWQ = ((0xffffffff00000000ULL & vlTOPp->PSsCWQ) 
                      | (IData)((IData)((VL_EXTENDS_II(32,30, vlTOPp->PSfArV) 
                                         - VL_EXTENDS_II(32,31, vlTOPp->PS2DnQ)))));
    vlTOPp->PSsCWQ = ((0xffffffffULL & vlTOPp->PSsCWQ) 
                      | ((QData)((IData)((VL_EXTENDS_II(32,30, vlTOPp->PSfArV) 
                                          + VL_EXTENDS_II(32,31, vlTOPp->PS2DnQ)))) 
                         << 0x20U));
    vlTOPp->PSgStw[0U] = (IData)((vlTOPp->PSsCWQ >> 0x20U));
    vlTOPp->PSgStw[1U] = (IData)(vlTOPp->PSsCWQ);
    if ((1U & (~ VL_ONEHOT_I((((6U == (7U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0x2aU)))) 
                               << 6U) | (((5U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x2aU)))) 
                                          << 5U) | 
                                         (((3U == (7U 
                                                   & (IData)(
                                                             (vlTOPp->PSgGSt 
                                                              >> 0x2aU)))) 
                                           << 4U) | 
                                          (((2U == 
                                             (7U & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x2aU)))) 
                                            << 3U) 
                                           | (((1U 
                                                == 
                                                (7U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x2aU)))) 
                                               << 2U) 
                                              | (((4U 
                                                   == 
                                                   (7U 
                                                    & (IData)(
                                                              (vlTOPp->PSgGSt 
                                                               >> 0x2aU)))) 
                                                  << 1U) 
                                                 | (0U 
                                                    == 
                                                    (7U 
                                                     & (IData)(
                                                               (vlTOPp->PSgGSt 
                                                                >> 0x2aU)))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:197: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 197, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0x28U)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x28U)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x28U)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:220: Assertion failed in %Ntop.bescoproc.u_beco_execute.b_config_src: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 220, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((6U == (7U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0x25U)))) 
                               << 6U) | (((4U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x25U)))) 
                                          << 5U) | 
                                         (((5U == (7U 
                                                   & (IData)(
                                                             (vlTOPp->PSgGSt 
                                                              >> 0x25U)))) 
                                           << 4U) | 
                                          (((3U == 
                                             (7U & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x25U)))) 
                                            << 3U) 
                                           | (((2U 
                                                == 
                                                (7U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x25U)))) 
                                               << 2U) 
                                              | (((1U 
                                                   == 
                                                   (7U 
                                                    & (IData)(
                                                              (vlTOPp->PSgGSt 
                                                               >> 0x25U)))) 
                                                  << 1U) 
                                                 | (0U 
                                                    == 
                                                    (7U 
                                                     & (IData)(
                                                               (vlTOPp->PSgGSt 
                                                                >> 0x25U)))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:237: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 237, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((1U == (7U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0x22U)))) 
                               << 4U) | (((3U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x22U)))) 
                                          << 3U) | 
                                         (((2U == (7U 
                                                   & (IData)(
                                                             (vlTOPp->PSgGSt 
                                                              >> 0x22U)))) 
                                           << 2U) | 
                                          (((4U == 
                                             (7U & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x22U)))) 
                                            << 1U) 
                                           | (0U == 
                                              (7U & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x22U)))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:284: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 284, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0xcU)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0xcU)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0xcU)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:298: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 298, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((4U == (7U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 0x12U)))) 
                               << 4U) | (((3U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x12U)))) 
                                          << 3U) | 
                                         (((2U == (7U 
                                                   & (IData)(
                                                             (vlTOPp->PSgGSt 
                                                              >> 0x12U)))) 
                                           << 2U) | 
                                          (((1U == 
                                             (7U & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 0x12U)))) 
                                            << 1U) 
                                           | (0U == 
                                              (7U & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x12U)))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:348: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 348, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 8U)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 8U)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 8U)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:368: Assertion failed in %Ntop.bescoproc.u_beco_execute: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 368, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 6U)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 6U)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 6U)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:388: Assertion failed in %Ntop.bescoproc.u_beco_execute.unnamedblk1: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 388, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSgGSt 
                                                     >> 2U)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 2U)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSgGSt 
                                                            >> 2U)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_execute.sv:431: Assertion failed in %Ntop.bescoproc.u_beco_execute.unnamedblk3: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PS9BMJ", 431, "");
        }
    }
    vlTOPp->PS0Bpl = (0U != (0x1fU & (IData)((vlTOPp->PSgGSt 
                                              >> 0x31U))));
    vlTOPp->PSlVO1 = (((3U == (IData)(vlTOPp->PSoIht)) 
                       | (5U == (IData)(vlTOPp->PSoIht))) 
                      | ((4U == (IData)(vlTOPp->PSoIht)) 
                         | (6U == (IData)(vlTOPp->PSoIht))));
    if ((2U != (3U & (IData)(vlTOPp->PSgGSt)))) {
        vlTOPp->PSlVO1 = 0U;
    }
    vlTOPp->PSAJv8 = (0xfffffffffffffffULL & (((3U 
                                                == (IData)(vlTOPp->PSoIht)) 
                                               | (5U 
                                                  == (IData)(vlTOPp->PSoIht)))
                                               ? (((QData)((IData)(
                                                                   (0x3fffffffU 
                                                                    & ((vlTOPp->PSk1Jl[2U] 
                                                                        << 4U) 
                                                                       | (vlTOPp->PSk1Jl[1U] 
                                                                          >> 0x1cU))))) 
                                                   << 0x1eU) 
                                                  | (QData)((IData)(
                                                                    (0x3fffffffU 
                                                                     & ((vlTOPp->PSk1Jl[5U] 
                                                                         << 0xaU) 
                                                                        | (vlTOPp->PSk1Jl[4U] 
                                                                           >> 0x16U))))))
                                               : ((
                                                   (4U 
                                                    == (IData)(vlTOPp->PSoIht)) 
                                                   | (6U 
                                                      == (IData)(vlTOPp->PSoIht)))
                                                   ? 
                                                  (((QData)((IData)(
                                                                    vlTOPp->PSk1Jl[4U])) 
                                                    << 0x26U) 
                                                   | (((QData)((IData)(
                                                                       vlTOPp->PSk1Jl[3U])) 
                                                       << 6U) 
                                                      | ((QData)((IData)(
                                                                         vlTOPp->PSk1Jl[2U])) 
                                                         >> 0x1aU)))
                                                   : 0ULL)));
    if ((2U != (3U & (IData)(vlTOPp->PSgGSt)))) {
        vlTOPp->PSAJv8 = 0ULL;
    }
    if ((0U == (7U & (IData)((vlTOPp->PSgGSt >> 0x22U))))) {
        vlTOPp->PSAWXO = 0U;
    } else {
        if (((4U == (7U & (IData)((vlTOPp->PSgGSt >> 0x22U)))) 
             | (2U == (7U & (IData)((vlTOPp->PSgGSt 
                                     >> 0x22U)))))) {
            vlTOPp->PSAWXO = ((0x1000U & vlTOPp->PSkRBo)
                               ? 2U : 1U);
        } else {
            if (((3U == (7U & (IData)((vlTOPp->PSgGSt 
                                       >> 0x22U)))) 
                 | (1U == (7U & (IData)((vlTOPp->PSgGSt 
                                         >> 0x22U)))))) {
                vlTOPp->PSAWXO = 3U;
            }
        }
    }
    if ((0U == (3U & (IData)((vlTOPp->PSgGSt >> 0xcU))))) {
        vlTOPp->PSBGIU = 0U;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSgGSt >> 0xcU))))) {
            vlTOPp->PSBGIU = (0xfU & (~ (IData)((vlTOPp->PS9O7F 
                                                 >> 0x1fU))));
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSgGSt 
                                      >> 0xcU))))) {
                vlTOPp->PSBGIU = (0xfU & ((IData)(1U) 
                                          << (3U & 
                                              (vlTOPp->PSZS2T 
                                               >> 0x13U))));
            }
        }
    }
    if ((0U == (3U & (IData)((vlTOPp->PSgGSt >> 8U))))) {
        vlTOPp->PS22kr = 0U;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSgGSt >> 8U))))) {
            vlTOPp->PS22kr = 1U;
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSgGSt 
                                      >> 8U))))) {
                vlTOPp->PS22kr = 2U;
            }
        }
    }
    vlTOPp->PSuO3M = ((2U & (IData)(vlTOPp->PSuO3M)) 
                      | (0U != (3U & (IData)((vlTOPp->PSgGSt 
                                              >> 0x20U)))));
    vlTOPp->PSuO3M = ((1U & (IData)(vlTOPp->PSuO3M)) 
                      | ((0U != (3U & (IData)((vlTOPp->PSgGSt 
                                               >> 0x1eU)))) 
                         << 1U));
    vlTOPp->PSoC62[0U] = vlTOPp->PSgStw[0U];
    vlTOPp->PSoC62[1U] = vlTOPp->PSgStw[1U];
    vlTOPp->PSXWDp = ((0x7fffffffULL & vlTOPp->PSXWDp) 
                      | ((QData)((IData)((0x7fffffffU 
                                          & (VL_EXTENDS_II(31,30, 
                                                           (0x3fffffffU 
                                                            & (IData)(
                                                                      (vlTOPp->PSAJv8 
                                                                       >> 0x1eU)))) 
                                             + VL_EXTENDS_II(31,30, 
                                                             (0x3fffffffU 
                                                              & (IData)(vlTOPp->PSAJv8))))))) 
                         << 0x1fU));
    vlTOPp->PSXWDp = ((0x3fffffff80000000ULL & vlTOPp->PSXWDp) 
                      | (IData)((IData)((0x7fffffffU 
                                         & ((1U & (IData)(
                                                          (vlTOPp->PS9O7F 
                                                           >> 0x2bU)))
                                             ? (VL_EXTENDS_II(31,30, 
                                                              (0x3fffffffU 
                                                               & (IData)(vlTOPp->PSAJv8))) 
                                                - VL_EXTENDS_II(31,30, 
                                                                (0x3fffffffU 
                                                                 & (IData)(
                                                                           (vlTOPp->PSAJv8 
                                                                            >> 0x1eU)))))
                                             : (VL_EXTENDS_II(31,30, 
                                                              (0x3fffffffU 
                                                               & (IData)(
                                                                         (vlTOPp->PSAJv8 
                                                                          >> 0x1eU)))) 
                                                - VL_EXTENDS_II(31,30, 
                                                                (0x3fffffffU 
                                                                 & (IData)(vlTOPp->PSAJv8)))))))));
    vlTOPp->PSPAAT = 0ULL;
    vlTOPp->PSPAAT = (((~ (3ULL << (0x3eU & (vlTOPp->PSkRBo 
                                             >> 0xcU)))) 
                       & vlTOPp->PSPAAT) | ((QData)((IData)(vlTOPp->PSAWXO)) 
                                            << (0x3eU 
                                                & (vlTOPp->PSkRBo 
                                                   >> 0xcU))));
    vlTOPp->PSctA0[0U] = ((1U & (IData)(vlTOPp->PSBGIU))
                           ? (IData)(vlTOPp->PS22kr)
                           : 0U);
    vlTOPp->PSctA0[1U] = ((2U & (IData)(vlTOPp->PSBGIU))
                           ? (IData)(vlTOPp->PS22kr)
                           : 0U);
    vlTOPp->PSctA0[2U] = ((4U & (IData)(vlTOPp->PSBGIU))
                           ? (IData)(vlTOPp->PS22kr)
                           : 0U);
    vlTOPp->PSctA0[3U] = ((8U & (IData)(vlTOPp->PSBGIU))
                           ? (IData)(vlTOPp->PS22kr)
                           : 0U);
}

VL_INLINE_OPT void Vtop::PSkAEj(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSkAEj\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0U] = (IData)(vlSymsp->PSMOLR.PSvbmJ);
    vlTOPp->PSO7wY[1U] = (IData)((vlSymsp->PSMOLR.PSvbmJ 
                                  >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSJxgF(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSJxgF\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[2U] = (IData)(vlSymsp->PSh5M6.PSvbmJ);
    vlTOPp->PSO7wY[3U] = (IData)((vlSymsp->PSh5M6.PSvbmJ 
                                  >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSs8RA(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSs8RA\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[4U] = (IData)(vlSymsp->PSipBu.PSvbmJ);
    vlTOPp->PSO7wY[5U] = (IData)((vlSymsp->PSipBu.PSvbmJ 
                                  >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSEhD8(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSEhD8\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[6U] = (IData)(vlSymsp->PS9A0C.PSvbmJ);
    vlTOPp->PSO7wY[7U] = (IData)((vlSymsp->PS9A0C.PSvbmJ 
                                  >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSJ4Ys(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSJ4Ys\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[8U] = (IData)(vlSymsp->PSKUTN.PSvbmJ);
    vlTOPp->PSO7wY[9U] = (IData)((vlSymsp->PSKUTN.PSvbmJ 
                                  >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSdFfi(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSdFfi\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0xaU] = (IData)(vlSymsp->PSlPXd.PSvbmJ);
    vlTOPp->PSO7wY[0xbU] = (IData)((vlSymsp->PSlPXd.PSvbmJ 
                                    >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS91bc(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS91bc\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0xcU] = (IData)(vlSymsp->PSrZE3.PSvbmJ);
    vlTOPp->PSO7wY[0xdU] = (IData)((vlSymsp->PSrZE3.PSvbmJ 
                                    >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSRqkR(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSRqkR\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0xeU] = (IData)(vlSymsp->PSGqwl.PSvbmJ);
    vlTOPp->PSO7wY[0xfU] = (IData)((vlSymsp->PSGqwl.PSvbmJ 
                                    >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSp7sA(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSp7sA\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x10U] = (IData)(vlSymsp->PSXlOI.PSvbmJ);
    vlTOPp->PSO7wY[0x11U] = (IData)((vlSymsp->PSXlOI.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSsVG2(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSsVG2\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x12U] = (IData)(vlSymsp->PSHmqa.PSvbmJ);
    vlTOPp->PSO7wY[0x13U] = (IData)((vlSymsp->PSHmqa.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSLIuq(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSLIuq\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x14U] = (IData)(vlSymsp->PSIIRT.PSvbmJ);
    vlTOPp->PSO7wY[0x15U] = (IData)((vlSymsp->PSIIRT.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSR59k(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSR59k\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x16U] = (IData)(vlSymsp->PSWBps.PSvbmJ);
    vlTOPp->PSO7wY[0x17U] = (IData)((vlSymsp->PSWBps.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSmX1W(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSmX1W\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x18U] = (IData)(vlSymsp->PSptkW.PSvbmJ);
    vlTOPp->PSO7wY[0x19U] = (IData)((vlSymsp->PSptkW.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSqvMd(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSqvMd\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x1aU] = (IData)(vlSymsp->PSxdPV.PSvbmJ);
    vlTOPp->PSO7wY[0x1bU] = (IData)((vlSymsp->PSxdPV.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSA3vx(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSA3vx\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x1cU] = (IData)(vlSymsp->PSokkh.PSvbmJ);
    vlTOPp->PSO7wY[0x1dU] = (IData)((vlSymsp->PSokkh.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSBl1m(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSBl1m\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x1eU] = (IData)(vlSymsp->PSzz5Q.PSvbmJ);
    vlTOPp->PSO7wY[0x1fU] = (IData)((vlSymsp->PSzz5Q.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSZjKU(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSZjKU\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x20U] = (IData)(vlSymsp->PSP9VY.PSvbmJ);
    vlTOPp->PSO7wY[0x21U] = (IData)((vlSymsp->PSP9VY.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS0fwj(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS0fwj\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x22U] = (IData)(vlSymsp->PSfj2d.PSvbmJ);
    vlTOPp->PSO7wY[0x23U] = (IData)((vlSymsp->PSfj2d.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSmzR0(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSmzR0\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x24U] = (IData)(vlSymsp->PSlWl7.PSvbmJ);
    vlTOPp->PSO7wY[0x25U] = (IData)((vlSymsp->PSlWl7.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSqlBn(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSqlBn\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x26U] = (IData)(vlSymsp->PSYyJz.PSvbmJ);
    vlTOPp->PSO7wY[0x27U] = (IData)((vlSymsp->PSYyJz.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSdHYu(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSdHYu\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x28U] = (IData)(vlSymsp->PS6B4n.PSvbmJ);
    vlTOPp->PSO7wY[0x29U] = (IData)((vlSymsp->PS6B4n.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSme08(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSme08\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x2aU] = (IData)(vlSymsp->PSoX5X.PSvbmJ);
    vlTOPp->PSO7wY[0x2bU] = (IData)((vlSymsp->PSoX5X.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS4XNW(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS4XNW\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x2cU] = (IData)(vlSymsp->PSkhA0.PSvbmJ);
    vlTOPp->PSO7wY[0x2dU] = (IData)((vlSymsp->PSkhA0.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSlBO6(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSlBO6\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x2eU] = (IData)(vlSymsp->PSboah.PSvbmJ);
    vlTOPp->PSO7wY[0x2fU] = (IData)((vlSymsp->PSboah.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS3knT(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS3knT\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x30U] = (IData)(vlSymsp->PStfIO.PSvbmJ);
    vlTOPp->PSO7wY[0x31U] = (IData)((vlSymsp->PStfIO.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSn3Ej(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSn3Ej\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x32U] = (IData)(vlSymsp->PSwFyp.PSvbmJ);
    vlTOPp->PSO7wY[0x33U] = (IData)((vlSymsp->PSwFyp.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSXoRk(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSXoRk\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x34U] = (IData)(vlSymsp->PSnV9R.PSvbmJ);
    vlTOPp->PSO7wY[0x35U] = (IData)((vlSymsp->PSnV9R.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSTSBM(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSTSBM\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x36U] = (IData)(vlSymsp->PS73QR.PSvbmJ);
    vlTOPp->PSO7wY[0x37U] = (IData)((vlSymsp->PS73QR.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSuCAk(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSuCAk\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x38U] = (IData)(vlSymsp->PSSGUQ.PSvbmJ);
    vlTOPp->PSO7wY[0x39U] = (IData)((vlSymsp->PSSGUQ.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS2oiH(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS2oiH\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x3aU] = (IData)(vlSymsp->PSLy7O.PSvbmJ);
    vlTOPp->PSO7wY[0x3bU] = (IData)((vlSymsp->PSLy7O.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSi3K5(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSi3K5\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x3cU] = (IData)(vlSymsp->PSQ39n.PSvbmJ);
    vlTOPp->PSO7wY[0x3dU] = (IData)((vlSymsp->PSQ39n.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PSzZmk(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSzZmk\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSO7wY[0x3eU] = (IData)(vlSymsp->PSg0C8.PSvbmJ);
    vlTOPp->PSO7wY[0x3fU] = (IData)((vlSymsp->PSg0C8.PSvbmJ 
                                     >> 0x20U));
}

VL_INLINE_OPT void Vtop::PS5WX8(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PS5WX8\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSG83Y = (((IData)(vlTOPp->bypass_cmd_buffer_i)
                        ? (IData)(vlTOPp->CPVALID) : 
                       ((~ (IData)(vlTOPp->PStyll)) 
                        | (((IData)(vlTOPp->PSU5QH) 
                            & (IData)(vlTOPp->PSmG0j)) 
                           & (~ (IData)(vlTOPp->PS9sgf))))) 
                      & (IData)(vlTOPp->PShSkw));
    vlTOPp->PSn0AZ = ((IData)(vlTOPp->PShSkw) & (0U 
                                                 == 
                                                 (0x1fU 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 0x31U)))));
    vlTOPp->PSA4B8 = ((1U == (3U & (IData)(vlTOPp->PSgGSt)))
                       ? vlTOPp->PSuviw : 0ULL);
    if ((0U == (3U & (IData)((vlTOPp->PSgGSt >> 0x28U))))) {
        vlTOPp->PSZ7tL = 0U;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSgGSt >> 0x28U))))) {
            vlTOPp->PSZ7tL = (0xfffU & vlTOPp->PSZS2T);
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSgGSt 
                                      >> 0x28U))))) {
                vlTOPp->PSZ7tL = (0x1fffffU & (IData)(vlTOPp->PSuviw));
            }
        }
    }
    vlTOPp->PS2R1Z = (0x1fU & (IData)((vlTOPp->PSgGSt 
                                       >> 0x31U)));
    vlTOPp->PSBAmP = vlTOPp->PSDftA;
    vlTOPp->PSK50q = ((((((((((((((((((((((((((((((
                                                   ((((((((((((((((((((((((((((((((0xe40000000000ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1fU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z)))))))) 
                                                                                | (0xec0000000000ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1bU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                                | (0xf00000000000ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1cU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                                | (0x1340100000000ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xeU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                               | (0x800400100000ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xdU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                              | (0x1380000000002ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 5U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                             | (0x800000000001ULL 
                                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 4U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                            | (0x41c000000000ULL 
                                                                               & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 3U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                           | (0xc22000000000ULL 
                                                                              & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1aU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                          | (0x414000000000ULL 
                                                                             & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x19U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                         | (0x416000000000ULL 
                                                                            & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x18U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                        | (0x418000000000ULL 
                                                                           & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 7U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                       | (0x41a000000000ULL 
                                                                          & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 6U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                      | (0x1080000004400ULL 
                                                                         & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1eU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                     | (0x1080000004800ULL 
                                                                        & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x1dU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                    | (0x600800084400ULL 
                                                                       & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x14U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                   | (0x600800084800ULL 
                                                                      & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xcU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                  | (0xa00000005250ULL 
                                                                     & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x11U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                 | (0x2001400052b0ULL 
                                                                    & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x10U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                                | (0x1600040005270ULL 
                                                                   & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 9U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                               | (0x1400040005270ULL 
                                                                  & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xfU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                              | (0x1400240425260ULL 
                                                                 & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xbU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                             | (0x1400640465260ULL 
                                                                & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0xaU))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                            | (0x200140005108ULL 
                                                               & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x16U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                           | (0x200140005104ULL 
                                                              & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x17U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                          | (0x200140006108ULL 
                                                             & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x15U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                         | (0x540050000ULL 
                                                            & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 2U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                        | (0x500050000ULL 
                                                           & (- (QData)((IData)(
                                                                                (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 1U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                       | (0x1800600050000ULL 
                                                          & (- (QData)((IData)(
                                                                               (1U 
                                                                                & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(vlTOPp->PSBAmP)
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                      | (0x9000c0000ULL 
                                                         & (- (QData)((IData)(
                                                                              (1U 
                                                                               & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x13U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                     | (0x540070000ULL 
                                                        & (- (QData)((IData)(
                                                                             (1U 
                                                                              & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 8U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                    | (0x540060000ULL 
                                                       & (- (QData)((IData)(
                                                                            (1U 
                                                                             & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                 ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x12U))
                                                                                 : 
                                                                                (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                   | (0x2000540060000ULL 
                                                      & (- (QData)((IData)(
                                                                           (1U 
                                                                            & ((0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))
                                                                                ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x25U))
                                                                                : 
                                                                               (0U 
                                                                                == (IData)(vlTOPp->PS2R1Z))))))))) 
                                                  | (0x4000f92460000ULL 
                                                     & (- (QData)((IData)(
                                                                          ((0U 
                                                                            != (IData)(vlTOPp->PS2R1Z)) 
                                                                           & (1U 
                                                                              == (IData)(vlTOPp->PS2R1Z)))))))) 
                                                 | (0x6000f92460000ULL 
                                                    & (- (QData)((IData)(
                                                                         ((0U 
                                                                           != (IData)(vlTOPp->PS2R1Z)) 
                                                                          & (2U 
                                                                             == (IData)(vlTOPp->PS2R1Z)))))))) 
                                                | (0x6000540060000ULL 
                                                   & (- (QData)((IData)(
                                                                        (1U 
                                                                         & ((0U 
                                                                             == (IData)(vlTOPp->PS2R1Z))
                                                                             ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x24U))
                                                                             : 
                                                                            (0U 
                                                                             == (IData)(vlTOPp->PS2R1Z))))))))) 
                                               | (0x8000f92460000ULL 
                                                  & (- (QData)((IData)(
                                                                       ((0U 
                                                                         != (IData)(vlTOPp->PS2R1Z)) 
                                                                        & (3U 
                                                                           == (IData)(vlTOPp->PS2R1Z)))))))) 
                                              | (0xf92460000ULL 
                                                 & (- (QData)((IData)(
                                                                      ((0U 
                                                                        != (IData)(vlTOPp->PS2R1Z)) 
                                                                       & (4U 
                                                                          == (IData)(vlTOPp->PS2R1Z)))))))) 
                                             | (0xa600800084800ULL 
                                                & (- (QData)((IData)(
                                                                     (1U 
                                                                      & ((0U 
                                                                          == (IData)(vlTOPp->PS2R1Z))
                                                                          ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x23U))
                                                                          : 
                                                                         (0U 
                                                                          == (IData)(vlTOPp->PS2R1Z))))))))) 
                                            | (0x601008088800ULL 
                                               & (- (QData)((IData)(
                                                                    ((0U 
                                                                      != (IData)(vlTOPp->PS2R1Z)) 
                                                                     & (5U 
                                                                        == (IData)(vlTOPp->PS2R1Z)))))))) 
                                           | (0xc600800084400ULL 
                                              & (- (QData)((IData)(
                                                                   (1U 
                                                                    & ((0U 
                                                                        == (IData)(vlTOPp->PS2R1Z))
                                                                        ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x26U))
                                                                        : 
                                                                       (0U 
                                                                        == (IData)(vlTOPp->PS2R1Z))))))))) 
                                          | (0x60100808c400ULL 
                                             & (- (QData)((IData)(
                                                                  ((0U 
                                                                    != (IData)(vlTOPp->PS2R1Z)) 
                                                                   & (6U 
                                                                      == (IData)(vlTOPp->PS2R1Z)))))))) 
                                         | (0xe2001400052b0ULL 
                                            & (- (QData)((IData)(
                                                                 (1U 
                                                                  & ((0U 
                                                                      == (IData)(vlTOPp->PS2R1Z))
                                                                      ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x20U))
                                                                      : 
                                                                     (0U 
                                                                      == (IData)(vlTOPp->PS2R1Z))))))))) 
                                        | (0x1020038060d2b0ULL 
                                           & (- (QData)((IData)(
                                                                ((0U 
                                                                  != (IData)(vlTOPp->PS2R1Z)) 
                                                                 & (7U 
                                                                    == (IData)(vlTOPp->PS2R1Z)))))))) 
                                       | (0x1220038060d2b0ULL 
                                          & (- (QData)((IData)(
                                                               ((0U 
                                                                 != (IData)(vlTOPp->PS2R1Z)) 
                                                                & (8U 
                                                                   == (IData)(vlTOPp->PS2R1Z)))))))) 
                                      | (0x20038060d2b0ULL 
                                         & (- (QData)((IData)(
                                                              ((0U 
                                                                != (IData)(vlTOPp->PS2R1Z)) 
                                                               & (9U 
                                                                  == (IData)(vlTOPp->PS2R1Z)))))))) 
                                     | (0x15400240425260ULL 
                                        & (- (QData)((IData)(
                                                             (1U 
                                                              & ((0U 
                                                                  == (IData)(vlTOPp->PS2R1Z))
                                                                  ? (IData)(
                                                                            (vlTOPp->PSBAmP 
                                                                             >> 0x22U))
                                                                  : 
                                                                 (0U 
                                                                  == (IData)(vlTOPp->PS2R1Z))))))))) 
                                    | (0x1740038362d260ULL 
                                       & (- (QData)((IData)(
                                                            ((0U 
                                                              != (IData)(vlTOPp->PS2R1Z)) 
                                                             & (0xaU 
                                                                == (IData)(vlTOPp->PS2R1Z)))))))) 
                                   | (0x1940038362d260ULL 
                                      & (- (QData)((IData)(
                                                           ((0U 
                                                             != (IData)(vlTOPp->PS2R1Z)) 
                                                            & (0xbU 
                                                               == (IData)(vlTOPp->PS2R1Z)))))))) 
                                  | (0x140038362d260ULL 
                                     & (- (QData)((IData)(
                                                          ((0U 
                                                            != (IData)(vlTOPp->PS2R1Z)) 
                                                           & (0xcU 
                                                              == (IData)(vlTOPp->PS2R1Z)))))))) 
                                 | (0x1b400640465260ULL 
                                    & (- (QData)((IData)(
                                                         (1U 
                                                          & ((0U 
                                                              == (IData)(vlTOPp->PS2R1Z))
                                                              ? (IData)(
                                                                        (vlTOPp->PSBAmP 
                                                                         >> 0x21U))
                                                              : 
                                                             (0U 
                                                              == (IData)(vlTOPp->PS2R1Z))))))))) 
                                | (0x1d400f9266d260ULL 
                                   & (- (QData)((IData)(
                                                        ((0U 
                                                          != (IData)(vlTOPp->PS2R1Z)) 
                                                         & (0xdU 
                                                            == (IData)(vlTOPp->PS2R1Z)))))))) 
                               | (0x1f400f9266d260ULL 
                                  & (- (QData)((IData)(
                                                       ((0U 
                                                         != (IData)(vlTOPp->PS2R1Z)) 
                                                        & (0xeU 
                                                           == (IData)(vlTOPp->PS2R1Z)))))))) 
                              | (0x1400f9266d260ULL 
                                 & (- (QData)((IData)(
                                                      ((0U 
                                                        != (IData)(vlTOPp->PS2R1Z)) 
                                                       & (0xfU 
                                                          == (IData)(vlTOPp->PS2R1Z)))))))) 
                             | (0x21400040005270ULL 
                                & (- (QData)((IData)(
                                                     (1U 
                                                      & ((0U 
                                                          == (IData)(vlTOPp->PS2R1Z))
                                                          ? (IData)(
                                                                    (vlTOPp->PSBAmP 
                                                                     >> 0x28U))
                                                          : 
                                                         (0U 
                                                          == (IData)(vlTOPp->PS2R1Z))))))))) 
                            | (0x2340008060d270ULL 
                               & (- (QData)((IData)(
                                                    ((0U 
                                                      != (IData)(vlTOPp->PS2R1Z)) 
                                                     & (0x10U 
                                                        == (IData)(vlTOPp->PS2R1Z)))))))) 
                           | (0x2540008060d270ULL & 
                              (- (QData)((IData)(((0U 
                                                   != (IData)(vlTOPp->PS2R1Z)) 
                                                  & (0x11U 
                                                     == (IData)(vlTOPp->PS2R1Z)))))))) 
                          | (0x140008060d270ULL & (- (QData)((IData)(
                                                                     ((0U 
                                                                       != (IData)(vlTOPp->PS2R1Z)) 
                                                                      & (0x12U 
                                                                         == (IData)(vlTOPp->PS2R1Z)))))))) 
                         | (0x262001448052b0ULL & (- (QData)((IData)(
                                                                     (1U 
                                                                      & ((0U 
                                                                          == (IData)(vlTOPp->PS2R1Z))
                                                                          ? (IData)(
                                                                                (vlTOPp->PSBAmP 
                                                                                >> 0x27U))
                                                                          : 
                                                                         (0U 
                                                                          == (IData)(vlTOPp->PS2R1Z))))))))) 
                        | (0x2820038420d2b0ULL & (- (QData)((IData)(
                                                                    ((0U 
                                                                      != (IData)(vlTOPp->PS2R1Z)) 
                                                                     & (0x13U 
                                                                        == (IData)(vlTOPp->PS2R1Z)))))))) 
                       | (0x2a20038180d2b0ULL & (- (QData)((IData)(
                                                                   ((0U 
                                                                     != (IData)(vlTOPp->PS2R1Z)) 
                                                                    & (0x14U 
                                                                       == (IData)(vlTOPp->PS2R1Z)))))))) 
                      | (0x20038020d2b0ULL & (- (QData)((IData)(
                                                                ((0U 
                                                                  != (IData)(vlTOPp->PS2R1Z)) 
                                                                 & (0x15U 
                                                                    == (IData)(vlTOPp->PS2R1Z))))))));
    vlTOPp->PSGgvp = vlTOPp->PSK50q;
    if ((1U & (~ (IData)(vlTOPp->clk)))) {
        vlTOPp->PSMx7r = (((IData)(vlTOPp->auto_enable_i)
                            ? ((IData)(vlTOPp->PSlaJ4) 
                               | (IData)(vlTOPp->PSG83Y))
                            : (IData)(vlTOPp->enable_i)) 
                          | (IData)(vlTOPp->scan_mode));
    }
    vlTOPp->PSsUym = ((0U == (0x1fU & (IData)((vlTOPp->PSgGSt 
                                               >> 0x31U)))) 
                      & (IData)(vlTOPp->PSG83Y));
    vlTOPp->PSLiXb = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                       ? 0U : (1U & (IData)(vlTOPp->PSn0AZ)));
    vlTOPp->PSfDoL = ((0x1fffffffULL & vlTOPp->PSfDoL) 
                      | ((QData)((IData)((0x1fffffffU 
                                          & (VL_EXTENDS_II(29,28, 
                                                           (0xfffffffU 
                                                            & (IData)(vlTOPp->PSA4B8))) 
                                             + VL_EXTENDS_II(29,28, 
                                                             (0xfffffffU 
                                                              & (IData)(
                                                                        (vlTOPp->PSA4B8 
                                                                         >> 0x20U)))))))) 
                         << 0x1dU));
    vlTOPp->PSfDoL = ((0x3ffffffe0000000ULL & vlTOPp->PSfDoL) 
                      | (IData)((IData)((0x1fffffffU 
                                         & (((IData)(
                                                     (vlTOPp->PS9O7F 
                                                      >> 0x2bU)) 
                                             & ((((1U 
                                                   == (IData)(vlTOPp->PSL7TJ)) 
                                                  | (2U 
                                                     == (IData)(vlTOPp->PSL7TJ))) 
                                                 | (4U 
                                                    == (IData)(vlTOPp->PSL7TJ))) 
                                                | (7U 
                                                   == (IData)(vlTOPp->PSL7TJ))))
                                             ? (VL_EXTENDS_II(29,28, 
                                                              (0xfffffffU 
                                                               & (IData)(
                                                                         (vlTOPp->PSA4B8 
                                                                          >> 0x20U)))) 
                                                - VL_EXTENDS_II(29,28, 
                                                                (0xfffffffU 
                                                                 & (IData)(vlTOPp->PSA4B8))))
                                             : (VL_EXTENDS_II(29,28, 
                                                              (0xfffffffU 
                                                               & (IData)(vlTOPp->PSA4B8))) 
                                                - VL_EXTENDS_II(29,28, 
                                                                (0xfffffffU 
                                                                 & (IData)(
                                                                           (vlTOPp->PSA4B8 
                                                                            >> 0x20U))))))))));
    vlTOPp->PSP28U = vlTOPp->PS9O7F;
    if ((0U != (7U & (IData)((vlTOPp->PSgGSt >> 0x25U))))) {
        if ((1U == (7U & (IData)((vlTOPp->PSgGSt >> 0x25U))))) {
            vlTOPp->PSP28U = ((0xfffffe00000ULL & vlTOPp->PSP28U) 
                              | (IData)((IData)(vlTOPp->PSZ7tL)));
        } else {
            if ((2U == (7U & (IData)((vlTOPp->PSgGSt 
                                      >> 0x25U))))) {
                vlTOPp->PSP28U = ((0xffffffffc00ULL 
                                   & vlTOPp->PSP28U) 
                                  | (IData)((IData)(
                                                    (0x3ffU 
                                                     & vlTOPp->PSZ7tL))));
                vlTOPp->PSP28U = ((0xfffffefffffULL 
                                   & vlTOPp->PSP28U) 
                                  | ((QData)((IData)(
                                                     (1U 
                                                      & (vlTOPp->PSZ7tL 
                                                         >> 0xbU)))) 
                                     << 0x14U));
                vlTOPp->PSP28U = ((0xffffff7ffffULL 
                                   & vlTOPp->PSP28U) 
                                  | ((QData)((IData)(
                                                     (1U 
                                                      & (vlTOPp->PSZ7tL 
                                                         >> 0xaU)))) 
                                     << 0x13U));
            } else {
                if ((3U == (7U & (IData)((vlTOPp->PSgGSt 
                                          >> 0x25U))))) {
                    vlTOPp->PSP28U = ((0xffffff803ffULL 
                                       & vlTOPp->PSP28U) 
                                      | ((QData)((IData)(
                                                         (0x1ffU 
                                                          & vlTOPp->PSZ7tL))) 
                                         << 0xaU));
                } else {
                    if ((5U == (7U & (IData)((vlTOPp->PSgGSt 
                                              >> 0x25U))))) {
                        vlTOPp->PSP28U = ((0x8007fffffffULL 
                                           & vlTOPp->PSP28U) 
                                          | ((QData)((IData)(
                                                             (0xfffU 
                                                              & vlTOPp->PSZ7tL))) 
                                             << 0x1fU));
                    } else {
                        if ((4U == (7U & (IData)((vlTOPp->PSgGSt 
                                                  >> 0x25U))))) {
                            vlTOPp->PSP28U = ((0xfff83ffffffULL 
                                               & vlTOPp->PSP28U) 
                                              | ((QData)((IData)(
                                                                 (0x1fU 
                                                                  & vlTOPp->PSZ7tL))) 
                                                 << 0x1aU));
                            vlTOPp->PSP28U = ((0xffffc1fffffULL 
                                               & vlTOPp->PSP28U) 
                                              | ((QData)((IData)(
                                                                 (0x1fU 
                                                                  & (vlTOPp->PSZ7tL 
                                                                     >> 6U)))) 
                                                 << 0x15U));
                        } else {
                            if ((6U == (7U & (IData)(
                                                     (vlTOPp->PSgGSt 
                                                      >> 0x25U))))) {
                                vlTOPp->PSP28U = ((0x7ffffffffffULL 
                                                   & vlTOPp->PSP28U) 
                                                  | ((QData)((IData)(
                                                                     (1U 
                                                                      & vlTOPp->PSZ7tL))) 
                                                     << 0x2bU));
                            }
                        }
                    }
                }
            }
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((3U == (7U & (IData)(
                                                    (vlTOPp->PSGgvp 
                                                     >> 0x22U)))) 
                               << 4U) | (((4U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSGgvp 
                                                             >> 0x22U)))) 
                                          << 3U) | 
                                         (((1U == (7U 
                                                   & (IData)(
                                                             (vlTOPp->PSGgvp 
                                                              >> 0x22U)))) 
                                           << 2U) | 
                                          (((2U == 
                                             (7U & (IData)(
                                                           (vlTOPp->PSGgvp 
                                                            >> 0x22U)))) 
                                            << 1U) 
                                           | (0U == 
                                              (7U & (IData)(
                                                            (vlTOPp->PSGgvp 
                                                             >> 0x22U)))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:224: Assertion failed in %Ntop.bescoproc.u_beco_decode.unnamedblk1: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 224, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (7U & (IData)(
                                                    (vlTOPp->PSGgvp 
                                                     >> 0x1bU)))) 
                               << 2U) | (((1U == (7U 
                                                  & (IData)(
                                                            (vlTOPp->PSGgvp 
                                                             >> 0x1bU)))) 
                                          << 1U) | 
                                         (0U == (7U 
                                                 & (IData)(
                                                           (vlTOPp->PSGgvp 
                                                            >> 0x1bU)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:236: Assertion failed in %Ntop.bescoproc.u_beco_decode.unnamedblk1: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 236, "");
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSGgvp 
                                                     >> 0xaU)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSGgvp 
                                                             >> 0xaU)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSGgvp 
                                                            >> 0xaU)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:344: Assertion failed in %Ntop.bescoproc.u_beco_decode: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 344, "");
        }
    }
    vlTOPp->PShVxw = (0x1fffffU & vlTOPp->PShVxw);
    vlTOPp->PShVxw = (0x1e7ffffU & vlTOPp->PShVxw);
    if ((1U & (IData)((vlTOPp->PSGgvp >> 0x30U)))) {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PShVxw = ((0x1fffffU & vlTOPp->PShVxw) 
                                      | (0x1e00000U 
                                         & (vlTOPp->PScGh3 
                                            << 0xdU)));
                }
            }
        }
    } else {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PShVxw = ((0x1fffffU & vlTOPp->PShVxw) 
                                      | (0x1e00000U 
                                         & (vlTOPp->PScGh3 
                                            << 0xdU)));
                }
            } else {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PShVxw = ((0x1e7ffffU & vlTOPp->PShVxw) 
                                      | (0x180000U 
                                         & (vlTOPp->PScGh3 
                                            << 0xdU)));
                }
            }
        }
    }
    vlTOPp->PSBWR8 = 0U;
    if ((1U & (IData)((vlTOPp->PSGgvp >> 0x30U)))) {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                vlTOPp->PSBWR8 = (3U & vlTOPp->PScGh3);
            } else {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSBWR8 = (3U & vlTOPp->PScGh3);
                }
            }
        }
    } else {
        if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2fU)))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PSBWR8 = (3U & vlTOPp->PScGh3);
                }
            }
        } else {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PSBWR8 = (3U & vlTOPp->PScGh3);
                }
            } else {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PSBWR8 = (3U & (vlTOPp->PScGh3 
                                            >> 4U));
                }
            }
        }
    }
    vlTOPp->PSiwtz = 0U;
    if ((1U & (IData)((vlTOPp->PSGgvp >> 0x30U)))) {
        if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2fU)))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSiwtz = (0xfU & (vlTOPp->PScGh3 
                                              >> 8U));
                }
            }
        } else {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                vlTOPp->PSiwtz = (0xfU & ((1U & (IData)(
                                                        (vlTOPp->PSGgvp 
                                                         >> 0x2dU)))
                                           ? (6U & 
                                              (vlTOPp->PScGh3 
                                               >> 1U))
                                           : (vlTOPp->PScGh3 
                                              >> 8U)));
            }
        }
    } else {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                vlTOPp->PSiwtz = (0xfU & ((1U & (IData)(
                                                        (vlTOPp->PSGgvp 
                                                         >> 0x2dU)))
                                           ? (vlTOPp->PScGh3 
                                              >> 8U)
                                           : (vlTOPp->PScGh3 
                                              >> 8U)));
            }
        }
    }
    vlTOPp->PSnRdT = 0U;
    if ((1U & (IData)((vlTOPp->PSGgvp >> 0x30U)))) {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PSnRdT = (0xfU & vlTOPp->PScGh3);
                }
            }
        }
    } else {
        if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2fU))))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                vlTOPp->PSnRdT = (0xfU & vlTOPp->PScGh3);
            }
        }
    }
    vlTOPp->PSVHJ8 = 0U;
    if ((1U & (IData)((vlTOPp->PSGgvp >> 0x30U)))) {
        if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2fU)))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSVHJ8 = (0xfU & vlTOPp->PScGh3);
                }
            }
        } else {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSVHJ8 = (0xfU & (vlTOPp->PScGh3 
                                              >> 8U));
                }
            }
        }
    } else {
        if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2fU)))) {
            if ((1U & (~ (IData)((vlTOPp->PSGgvp >> 0x2eU))))) {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSVHJ8 = (0xfU & vlTOPp->PScGh3);
                }
            }
        } else {
            if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2eU)))) {
                if ((1U & (IData)((vlTOPp->PSGgvp >> 0x2dU)))) {
                    vlTOPp->PSVHJ8 = (0xfU & (vlTOPp->PScGh3 
                                              >> 4U));
                }
            } else {
                if ((1U & (~ (IData)((vlTOPp->PSGgvp 
                                      >> 0x2dU))))) {
                    vlTOPp->PSVHJ8 = (0xfU & (vlTOPp->PScGh3 
                                              >> 4U));
                }
            }
        }
    }
    vlTOPp->PSpwYx = ((~ (IData)(vlTOPp->PStyll)) & (IData)(vlTOPp->PSLiXb));
    vlTOPp->PS0GMK = (((((IData)(vlTOPp->PSBzWM) & 
                         (~ (IData)(vlTOPp->PSLiXb))) 
                        & (~ ((IData)(vlTOPp->PSA55S) 
                              & (IData)(vlTOPp->PSDupz)))) 
                       | (((IData)(vlTOPp->PSBzWM) 
                           & (~ (IData)(vlTOPp->PStyll))) 
                          & (~ ((IData)(vlTOPp->PSA55S) 
                                & (IData)(vlTOPp->PSDupz))))) 
                      | (((IData)(vlTOPp->PSBzWM) & (IData)(vlTOPp->PSLiXb)) 
                         & ((IData)(vlTOPp->PSA55S) 
                            & (IData)(vlTOPp->PSDupz))));
    vlTOPp->PS9ntn = (((((((((1U == (IData)(vlTOPp->PSL7TJ)) 
                             | (2U == (IData)(vlTOPp->PSL7TJ))) 
                            | (3U == (IData)(vlTOPp->PSL7TJ))) 
                           | (4U == (IData)(vlTOPp->PSL7TJ))) 
                          | (5U == (IData)(vlTOPp->PSL7TJ))) 
                         | (6U == (IData)(vlTOPp->PSL7TJ))) 
                        | (7U == (IData)(vlTOPp->PSL7TJ))) 
                       | (0U == (IData)(vlTOPp->PSL7TJ)))
                       ? ((1U == (IData)(vlTOPp->PSL7TJ))
                           ? (((QData)((IData)((0x1fffffffU 
                                                & ((vlTOPp->PSMWMF[1U] 
                                                    << 3U) 
                                                   | (vlTOPp->PSMWMF[0U] 
                                                      >> 0x1dU))))) 
                               << 0x1dU) | (QData)((IData)(
                                                           (0x1fffffffU 
                                                            & (IData)(
                                                                      (vlTOPp->PSfDoL 
                                                                       >> 0x1dU))))))
                           : ((2U == (IData)(vlTOPp->PSL7TJ))
                               ? (((QData)((IData)(
                                                   (0x1fffffffU 
                                                    & ((vlTOPp->PSMWMF[2U] 
                                                        << 6U) 
                                                       | (vlTOPp->PSMWMF[1U] 
                                                          >> 0x1aU))))) 
                                   << 0x1dU) | (QData)((IData)(
                                                               (0x1fffffffU 
                                                                & (IData)(vlTOPp->PSfDoL)))))
                               : ((3U == (IData)(vlTOPp->PSL7TJ))
                                   ? (((QData)((IData)(
                                                       (0x1fffffffU 
                                                        & ((vlTOPp->PSMWMF[2U] 
                                                            << 6U) 
                                                           | (vlTOPp->PSMWMF[1U] 
                                                              >> 0x1aU))))) 
                                       << 0x1dU) | (QData)((IData)(
                                                                   (0x1fffffffU 
                                                                    & (IData)(vlTOPp->PSfDoL)))))
                                   : ((4U == (IData)(vlTOPp->PSL7TJ))
                                       ? (((QData)((IData)(
                                                           (0x1fffffffU 
                                                            & ((vlTOPp->PSMWMF[1U] 
                                                                << 3U) 
                                                               | (vlTOPp->PSMWMF[0U] 
                                                                  >> 0x1dU))))) 
                                           << 0x1dU) 
                                          | (QData)((IData)(
                                                            (0x1fffffffU 
                                                             & ((vlTOPp->PSMWMF[3U] 
                                                                 << 9U) 
                                                                | (vlTOPp->PSMWMF[2U] 
                                                                   >> 0x17U))))))
                                       : ((5U == (IData)(vlTOPp->PSL7TJ))
                                           ? (((QData)((IData)(
                                                               (0x1fffffffU 
                                                                & ((vlTOPp->PSMWMF[1U] 
                                                                    << 3U) 
                                                                   | (vlTOPp->PSMWMF[0U] 
                                                                      >> 0x1dU))))) 
                                               << 0x1dU) 
                                              | (QData)((IData)(
                                                                (0x1fffffffU 
                                                                 & (IData)(
                                                                           (vlTOPp->PSfDoL 
                                                                            >> 0x1dU))))))
                                           : ((6U == (IData)(vlTOPp->PSL7TJ))
                                               ? (((QData)((IData)(
                                                                   (0x1fffffffU 
                                                                    & vlTOPp->PSMWMF[0U]))) 
                                                   << 0x1dU) 
                                                  | (QData)((IData)(
                                                                    (0x1fffffffU 
                                                                     & (IData)(vlTOPp->PSfDoL)))))
                                               : ((7U 
                                                   == (IData)(vlTOPp->PSL7TJ))
                                                   ? 
                                                  (((QData)((IData)(
                                                                    (0x1fffffffU 
                                                                     & ((vlTOPp->PSMWMF[4U] 
                                                                         << 0xcU) 
                                                                        | (vlTOPp->PSMWMF[3U] 
                                                                           >> 0x14U))))) 
                                                    << 0x1dU) 
                                                   | (QData)((IData)(
                                                                     (0x1fffffffU 
                                                                      & (IData)(vlTOPp->PSfDoL)))))
                                                   : 
                                                  (((QData)((IData)(
                                                                    (0x1fffffffU 
                                                                     & ((vlTOPp->PSMWMF[1U] 
                                                                         << 3U) 
                                                                        | (vlTOPp->PSMWMF[0U] 
                                                                           >> 0x1dU))))) 
                                                    << 0x1dU) 
                                                   | (QData)((IData)(
                                                                     (0x1fffffffU 
                                                                      & ((vlTOPp->PSMWMF[3U] 
                                                                          << 9U) 
                                                                         | (vlTOPp->PSMWMF[2U] 
                                                                            >> 0x17U)))))))))))))
                       : 0ULL);
    vlTOPp->PSB6AF = ((IData)(vlTOPp->PSsUym) ? vlTOPp->PShVxw
                       : vlTOPp->PSZS2T);
    vlTOPp->PSUvgA = (0x3fU & ((0x3eU & ((IData)((vlTOPp->PSP28U 
                                                  >> 0x1aU)) 
                                         << 1U)) + (IData)(vlTOPp->PSnRdT)));
    vlTOPp->PSzUqX = (0x3fU & ((0x3eU & ((IData)((vlTOPp->PSP28U 
                                                  >> 0x1aU)) 
                                         << 1U)) + (IData)(vlTOPp->PSiwtz)));
    vlTOPp->PSHP05 = (0x3fU & ((0x3eU & ((IData)((vlTOPp->PSP28U 
                                                  >> 0x15U)) 
                                         << 1U)) + (IData)(vlTOPp->PSVHJ8)));
    vlTOPp->PS5eS6 = ((0xfff03fU & vlTOPp->PS5eS6) 
                      | ((IData)(vlTOPp->PSUvgA) << 6U));
    vlTOPp->PS5eS6 = ((0xffffc0U & vlTOPp->PS5eS6) 
                      | (IData)(vlTOPp->PSzUqX));
    vlTOPp->PS5eS6 = ((0xfc0fffU & vlTOPp->PS5eS6) 
                      | ((IData)(vlTOPp->PSHP05) << 0xcU));
    vlTOPp->PS5eS6 = ((0x3fffffU & vlTOPp->PS5eS6) 
                      | ((IData)(vlTOPp->PSBWR8) << 0x16U));
    vlTOPp->PS5eS6 = (0xc3ffffU & vlTOPp->PS5eS6);
    vlTOPp->CPREADY = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                        ? (IData)(vlTOPp->PSn0AZ) : 
                       ((((IData)(vlTOPp->PS9sgf) & (IData)(vlTOPp->PStyll)) 
                         | (IData)(vlTOPp->PS0GMK)) 
                        | (((IData)(vlTOPp->PStyll) 
                            & (~ (IData)(vlTOPp->PS9sgf))) 
                           & (IData)(vlTOPp->PSLiXb))));
    vlTOPp->PSpBpA = ((0x3fffffffULL & vlTOPp->PSpBpA) 
                      | ((QData)((IData)((0x3fffffffU 
                                          & (VL_EXTENDS_II(30,29, 
                                                           (0x1fffffffU 
                                                            & (IData)(
                                                                      (vlTOPp->PS9ntn 
                                                                       >> 0x1dU)))) 
                                             + VL_EXTENDS_II(30,29, 
                                                             (0x1fffffffU 
                                                              & (IData)(vlTOPp->PS9ntn))))))) 
                         << 0x1eU));
    vlTOPp->PSpBpA = ((0xfffffffc0000000ULL & vlTOPp->PSpBpA) 
                      | (IData)((IData)((0x3fffffffU 
                                         & ((IData)(vlTOPp->PSBfjw)
                                             ? (VL_EXTENDS_II(30,29, 
                                                              (0x1fffffffU 
                                                               & (IData)(vlTOPp->PS9ntn))) 
                                                - VL_EXTENDS_II(30,29, 
                                                                (0x1fffffffU 
                                                                 & (IData)(
                                                                           (vlTOPp->PS9ntn 
                                                                            >> 0x1dU)))))
                                             : (VL_EXTENDS_II(30,29, 
                                                              (0x1fffffffU 
                                                               & (IData)(
                                                                         (vlTOPp->PS9ntn 
                                                                          >> 0x1dU)))) 
                                                - VL_EXTENDS_II(30,29, 
                                                                (0x1fffffffU 
                                                                 & (IData)(vlTOPp->PS9ntn)))))))));
    if ((0U == (3U & (IData)((vlTOPp->PSGgvp >> 0xaU))))) {
        vlTOPp->PSQZcC = ((0xc3ffffU & vlTOPp->PSQZcC) 
                          | (0x3c0000U & vlTOPp->PSkRBo));
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSGgvp >> 0xaU))))) {
            vlTOPp->PSQZcC = ((0xc3ffffU & vlTOPp->PSQZcC) 
                              | (0x3c0000U & (vlTOPp->PSB6AF 
                                              >> 3U)));
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSGgvp 
                                      >> 0xaU))))) {
                vlTOPp->PSQZcC = ((0xc3ffffU & vlTOPp->PSQZcC) 
                                  | (0x3c0000U & ((
                                                   (vlTOPp->PSkRBo 
                                                    >> 0x12U) 
                                                   + 
                                                   (vlTOPp->PSB6AF 
                                                    >> 0x15U)) 
                                                  << 0x12U)));
            }
        }
    }
    vlTOPp->PSQZcC = ((0x3fffffU & vlTOPp->PSQZcC) 
                      | (0xc00000U & (((1U & (IData)(
                                                     (vlTOPp->PSGgvp 
                                                      >> 0xfU)))
                                        ? ((1U & (IData)(
                                                         (vlTOPp->PSGgvp 
                                                          >> 0xeU)))
                                            ? ((IData)(1U) 
                                               + (vlTOPp->PSkRBo 
                                                  >> 0x16U))
                                            : (vlTOPp->PSkRBo 
                                               >> 0x16U))
                                        : ((1U & (IData)(
                                                         (vlTOPp->PSGgvp 
                                                          >> 0xeU)))
                                            ? (vlTOPp->PS5eS6 
                                               >> 0x16U)
                                            : 0U)) 
                                      << 0x16U)));
    if ((0U == (7U & (IData)((vlTOPp->PSGgvp >> 0x22U))))) {
        vlTOPp->PSiwSg = 0U;
    } else {
        if (((2U == (7U & (IData)((vlTOPp->PSGgvp >> 0x22U)))) 
             | (1U == (7U & (IData)((vlTOPp->PSGgvp 
                                     >> 0x22U)))))) {
            vlTOPp->PSiwSg = (0x3fU & (vlTOPp->PS5eS6 
                                       >> 0xcU));
        } else {
            if (((4U == (7U & (IData)((vlTOPp->PSGgvp 
                                       >> 0x22U)))) 
                 | (3U == (7U & (IData)((vlTOPp->PSGgvp 
                                         >> 0x22U)))))) {
                vlTOPp->PSiwSg = (0x3fU & (vlTOPp->PSkRBo 
                                           >> 0xcU));
            }
        }
    }
    if ((0U == (7U & (IData)((vlTOPp->PSGgvp >> 0x1bU))))) {
        vlTOPp->PSQZcC = ((0xfc0fffU & vlTOPp->PSQZcC) 
                          | ((IData)(vlTOPp->PSiwSg) 
                             << 0xcU));
    } else {
        if ((1U == (7U & (IData)((vlTOPp->PSGgvp >> 0x1bU))))) {
            vlTOPp->PSQZcC = ((0xfc0fffU & vlTOPp->PSQZcC) 
                              | (0x3f000U & (((IData)(1U) 
                                              + (IData)(vlTOPp->PSiwSg)) 
                                             << 0xcU)));
        } else {
            if ((2U == (7U & (IData)((vlTOPp->PSGgvp 
                                      >> 0x1bU))))) {
                vlTOPp->PSQZcC = ((0xfc0fffU & vlTOPp->PSQZcC) 
                                  | (0x3f000U & (((IData)(2U) 
                                                  + (IData)(vlTOPp->PSiwSg)) 
                                                 << 0xcU)));
            }
        }
    }
    vlTOPp->PSZJSX = (0x3fU & ((1U & (IData)((vlTOPp->PSGgvp 
                                              >> 0x21U)))
                                ? ((1U & (IData)((vlTOPp->PSGgvp 
                                                  >> 0x20U)))
                                    ? (vlTOPp->PSkRBo 
                                       >> 6U) : vlTOPp->PS5eS6)
                                : ((1U & (IData)((vlTOPp->PSGgvp 
                                                  >> 0x20U)))
                                    ? (vlTOPp->PS5eS6 
                                       >> 6U) : 0U)));
    vlTOPp->PSUWeg = (7U & ((3U == (7U & (IData)((vlTOPp->PSGgvp 
                                                  >> 0x18U))))
                             ? ((1U & (IData)((vlTOPp->PSP28U 
                                               >> 0xaU)))
                                 ? 2U : 1U) : (IData)(
                                                      (vlTOPp->PSGgvp 
                                                       >> 0x18U))));
    if ((0U == (IData)(vlTOPp->PSUWeg))) {
        vlTOPp->PSQZcC = ((0xfff03fU & vlTOPp->PSQZcC) 
                          | ((IData)(vlTOPp->PSZJSX) 
                             << 6U));
    } else {
        if ((4U == (IData)(vlTOPp->PSUWeg))) {
            vlTOPp->PSQZcC = ((0xfff03fU & vlTOPp->PSQZcC) 
                              | (0xf80U & ((IData)(vlTOPp->PSZJSX) 
                                           << 6U)));
        } else {
            if ((1U == (IData)(vlTOPp->PSUWeg))) {
                vlTOPp->PSQZcC = ((0xfff03fU & vlTOPp->PSQZcC) 
                                  | (0xfc0U & (((IData)(1U) 
                                                + (IData)(vlTOPp->PSZJSX)) 
                                               << 6U)));
            } else {
                if ((2U == (IData)(vlTOPp->PSUWeg))) {
                    vlTOPp->PSQZcC = ((0xfff03fU & vlTOPp->PSQZcC) 
                                      | (0xfc0U & (
                                                   ((IData)(2U) 
                                                    + (IData)(vlTOPp->PSZJSX)) 
                                                   << 6U)));
                }
            }
        }
    }
    if (VL_UNLIKELY((1U & (~ VL_ONEHOT_I((((2U == (IData)(vlTOPp->PSUWeg)) 
                                           << 3U) | 
                                          (((1U == (IData)(vlTOPp->PSUWeg)) 
                                            << 2U) 
                                           | (((4U 
                                                == (IData)(vlTOPp->PSUWeg)) 
                                               << 1U) 
                                              | (0U 
                                                 == (IData)(vlTOPp->PSUWeg)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:274: Assertion failed in %Ntop.bescoproc.u_beco_decode.unnamedblk2: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 274, "");
        }
    }
    if ((0U == (3U & (IData)((vlTOPp->PSGgvp >> 0x1eU))))) {
        vlTOPp->PSWFE1 = 0U;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSGgvp >> 0x1eU))))) {
            vlTOPp->PSWFE1 = (0x3fU & vlTOPp->PS5eS6);
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSGgvp 
                                      >> 0x1eU))))) {
                vlTOPp->PSWFE1 = (0x3fU & vlTOPp->PSkRBo);
            }
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (3U & (IData)(
                                                    (vlTOPp->PSGgvp 
                                                     >> 0x1eU)))) 
                               << 2U) | (((1U == (3U 
                                                  & (IData)(
                                                            (vlTOPp->PSGgvp 
                                                             >> 0x1eU)))) 
                                          << 1U) | 
                                         (0U == (3U 
                                                 & (IData)(
                                                           (vlTOPp->PSGgvp 
                                                            >> 0x1eU)))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:293: Assertion failed in %Ntop.bescoproc.u_beco_decode.unnamedblk3: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 293, "");
        }
    }
    vlTOPp->PSB7BJ = (7U & ((3U == (7U & (IData)((vlTOPp->PSGgvp 
                                                  >> 0x15U))))
                             ? ((1U & (IData)((vlTOPp->PSP28U 
                                               >> 0xaU)))
                                 ? 2U : 1U) : (IData)(
                                                      (vlTOPp->PSGgvp 
                                                       >> 0x15U))));
    if ((0U == (IData)(vlTOPp->PSB7BJ))) {
        vlTOPp->PSQZcC = ((0xffffc0U & vlTOPp->PSQZcC) 
                          | (IData)(vlTOPp->PSWFE1));
    } else {
        if ((4U == (IData)(vlTOPp->PSB7BJ))) {
            vlTOPp->PSQZcC = ((0xffffc0U & vlTOPp->PSQZcC) 
                              | (0x3eU & (IData)(vlTOPp->PSWFE1)));
        } else {
            if ((1U == (IData)(vlTOPp->PSB7BJ))) {
                vlTOPp->PSQZcC = ((0xffffc0U & vlTOPp->PSQZcC) 
                                  | (0x3fU & ((IData)(1U) 
                                              + (IData)(vlTOPp->PSWFE1))));
            } else {
                if ((2U == (IData)(vlTOPp->PSB7BJ))) {
                    vlTOPp->PSQZcC = ((0xffffc0U & vlTOPp->PSQZcC) 
                                      | (0x3fU & ((IData)(2U) 
                                                  + (IData)(vlTOPp->PSWFE1))));
                }
            }
        }
    }
    if ((1U & (~ VL_ONEHOT_I((((2U == (IData)(vlTOPp->PSB7BJ)) 
                               << 3U) | (((1U == (IData)(vlTOPp->PSB7BJ)) 
                                          << 2U) | 
                                         (((4U == (IData)(vlTOPp->PSB7BJ)) 
                                           << 1U) | 
                                          (0U == (IData)(vlTOPp->PSB7BJ))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_decode.sv:311: Assertion failed in %Ntop.bescoproc.u_beco_decode.unnamedblk3: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSo2d0", 311, "");
        }
    }
}

VL_INLINE_OPT void Vtop::PSBjiP(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PSBjiP\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Body
    vlTOPp->PSam4P = ((- (QData)((IData)(((IData)(vlTOPp->PSuO3M) 
                                          & (0U == 
                                             (0x1fU 
                                              & (vlTOPp->PSkRBo 
                                                 >> 7U))))))) 
                      & (((QData)((IData)(vlTOPp->PSO7wY[1U])) 
                          << 0x20U) | (QData)((IData)(
                                                      vlTOPp->PSO7wY[0U]))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (1U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[3U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[2U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (2U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[5U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[4U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (3U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[7U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[6U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (4U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[9U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[8U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (5U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xbU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xaU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (6U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xdU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xcU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (7U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xfU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xeU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (8U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x11U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x10U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (9U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x13U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x12U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xaU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x15U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x14U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xbU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x17U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x16U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xcU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x19U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x18U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xdU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1aU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xeU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1cU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0xfU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1eU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x10U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x21U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x20U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x11U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x23U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x22U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x12U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x25U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x24U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x13U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x27U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x26U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x14U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x29U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x28U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x15U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2aU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x16U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2cU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x17U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2eU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x18U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x31U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x30U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x19U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x33U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x32U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1aU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x35U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x34U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1bU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x37U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x36U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1cU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x39U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x38U])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1dU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3aU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1eU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3cU])))));
    vlTOPp->PSam4P = (vlTOPp->PSam4P | ((- (QData)((IData)(
                                                           ((IData)(vlTOPp->PSuO3M) 
                                                            & (0x1fU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 7U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3eU])))));
    vlTOPp->PSlgOQ = ((- (QData)((IData)((((IData)(vlTOPp->PSuO3M) 
                                           >> 1U) & 
                                          (0U == (0x1fU 
                                                  & (vlTOPp->PSkRBo 
                                                     >> 1U))))))) 
                      & (((QData)((IData)(vlTOPp->PSO7wY[1U])) 
                          << 0x20U) | (QData)((IData)(
                                                      vlTOPp->PSO7wY[0U]))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (1U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[3U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[2U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (2U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[5U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[4U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (3U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[7U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[6U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (4U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[9U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[8U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (5U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xbU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xaU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (6U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xdU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xcU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (7U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0xfU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0xeU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (8U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x11U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x10U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (9U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x13U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x12U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xaU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x15U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x14U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xbU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x17U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x16U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xcU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x19U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x18U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xdU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1aU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xeU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1cU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0xfU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x1fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x1eU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x10U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x21U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x20U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x11U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x23U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x22U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x12U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x25U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x24U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x13U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x27U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x26U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x14U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x29U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x28U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x15U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2aU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x16U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2cU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x17U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x2fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x2eU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x18U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x31U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x30U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x19U 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x33U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x32U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1aU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x35U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x34U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1bU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x37U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x36U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1cU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x39U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x38U])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1dU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3bU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3aU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1eU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3dU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3cU])))));
    vlTOPp->PSlgOQ = (vlTOPp->PSlgOQ | ((- (QData)((IData)(
                                                           (((IData)(vlTOPp->PSuO3M) 
                                                             >> 1U) 
                                                            & (0x1fU 
                                                               == 
                                                               (0x1fU 
                                                                & (vlTOPp->PSkRBo 
                                                                   >> 1U))))))) 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSO7wY[0x3fU])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSO7wY[0x3eU])))));
    vlTOPp->PSoDZw = ((0x40U & vlTOPp->PSkRBo) ? (IData)(
                                                         (vlTOPp->PSam4P 
                                                          >> 0x20U))
                       : (IData)(vlTOPp->PSam4P));
    vlTOPp->PSWUid = ((- (IData)((1U & (vlTOPp->PSmWu0 
                                        >> 0x1bU)))) 
                      & ((4U & ((IData)((vlTOPp->PSam4P 
                                         >> 0x37U)) 
                                << 2U)) | ((2U & ((IData)(
                                                          (vlTOPp->PSam4P 
                                                           >> 0x2fU)) 
                                                  << 1U)) 
                                           | (1U & (IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x27U))))));
    vlTOPp->PSrjO1 = ((- (IData)((1U & (vlTOPp->PSmWu0 
                                        >> 0x1bU)))) 
                      & ((4U & ((IData)((vlTOPp->PSam4P 
                                         >> 0x17U)) 
                                << 2U)) | ((2U & ((IData)(
                                                          (vlTOPp->PSam4P 
                                                           >> 0xfU)) 
                                                  << 1U)) 
                                           | (1U & (IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 7U))))));
    vlTOPp->PSdioD = ((0xeU & (IData)(vlTOPp->PSdioD)) 
                      | (1U & (IData)((vlTOPp->PSam4P 
                                       >> 0x27U))));
    vlTOPp->PSdioD = ((0xdU & (IData)(vlTOPp->PSdioD)) 
                      | (2U & ((IData)((vlTOPp->PSam4P 
                                        >> 0x2fU)) 
                               << 1U)));
    vlTOPp->PSdioD = ((0xbU & (IData)(vlTOPp->PSdioD)) 
                      | (4U & ((IData)((vlTOPp->PSam4P 
                                        >> 0x37U)) 
                               << 2U)));
    vlTOPp->PSdioD = ((7U & (IData)(vlTOPp->PSdioD)) 
                      | (8U & ((IData)((vlTOPp->PSam4P 
                                        >> 0x3fU)) 
                               << 3U)));
    vlTOPp->PSijDA = ((0xeU & (IData)(vlTOPp->PSijDA)) 
                      | (1U & (IData)((vlTOPp->PSam4P 
                                       >> 7U))));
    vlTOPp->PSijDA = ((0xdU & (IData)(vlTOPp->PSijDA)) 
                      | (2U & ((IData)((vlTOPp->PSam4P 
                                        >> 0xfU)) << 1U)));
    vlTOPp->PSijDA = ((0xbU & (IData)(vlTOPp->PSijDA)) 
                      | (4U & ((IData)((vlTOPp->PSam4P 
                                        >> 0x17U)) 
                               << 2U)));
    vlTOPp->PSijDA = ((7U & (IData)(vlTOPp->PSijDA)) 
                      | (8U & ((IData)((vlTOPp->PSam4P 
                                        >> 0x1fU)) 
                               << 3U)));
    vlTOPp->PSiE1w[0U] = (IData)((((QData)((IData)(
                                                   (0x7ffffffU 
                                                    & (IData)(vlTOPp->PSlgOQ)))) 
                                   << 0x1bU) | (QData)((IData)(
                                                               (0x7ffffffU 
                                                                & (IData)(vlTOPp->PSam4P))))));
    vlTOPp->PSiE1w[1U] = ((0xffc00000U & ((IData)((vlTOPp->PSam4P 
                                                   >> 0x20U)) 
                                          << 0x16U)) 
                          | (IData)(((((QData)((IData)(
                                                       (0x7ffffffU 
                                                        & (IData)(vlTOPp->PSlgOQ)))) 
                                       << 0x1bU) | (QData)((IData)(
                                                                   (0x7ffffffU 
                                                                    & (IData)(vlTOPp->PSam4P))))) 
                                     >> 0x20U)));
    vlTOPp->PSiE1w[2U] = ((0xfffe0000U & ((IData)((vlTOPp->PSlgOQ 
                                                   >> 0x20U)) 
                                          << 0x11U)) 
                          | (0x1ffffU & ((IData)((vlTOPp->PSam4P 
                                                  >> 0x20U)) 
                                         >> 0xaU)));
    vlTOPp->PSiE1w[3U] = (0xfffU & ((IData)((vlTOPp->PSlgOQ 
                                             >> 0x20U)) 
                                    >> 0xfU));
    if ((0U == (3U & (IData)((vlTOPp->PSgGSt >> 2U))))) {
        vlTOPp->PSqQO3[0U] = 0U;
        vlTOPp->PSqQO3[1U] = 0U;
        vlTOPp->PSqQO3[2U] = 0U;
        vlTOPp->PSqQO3[3U] = 0U;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSgGSt >> 2U))))) {
            vlTOPp->PSqQO3[0U] = 0U;
            vlTOPp->PSqQO3[1U] = 0U;
            vlTOPp->PSqQO3[2U] = 0U;
            vlTOPp->PSqQO3[3U] = 0U;
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSgGSt 
                                      >> 2U))))) {
                vlTOPp->PSqQO3[0U] = vlTOPp->PSiE1w[0U];
                vlTOPp->PSqQO3[1U] = vlTOPp->PSiE1w[1U];
                vlTOPp->PSqQO3[2U] = vlTOPp->PSiE1w[2U];
                vlTOPp->PSqQO3[3U] = vlTOPp->PSiE1w[3U];
            }
        }
    }
    vlTOPp->PSaqnL = ((((- (IData)((IData)(vlTOPp->PSQ6AV))) 
                        & ((8U & ((IData)(vlTOPp->PSWUid) 
                                  << 3U)) | ((4U & 
                                              ((IData)(vlTOPp->PSWUid) 
                                               << 2U)) 
                                             | (2U 
                                                & ((IData)(vlTOPp->PSWUid) 
                                                   << 1U))))) 
                       | ((- (IData)((IData)(vlTOPp->PS7yFp))) 
                          & ((8U & ((IData)(vlTOPp->PSWUid) 
                                    << 2U)) | (4U & 
                                               ((IData)(vlTOPp->PSWUid) 
                                                << 1U))))) 
                      | ((- (IData)((IData)(vlTOPp->PSlTzP))) 
                         & ((8U & ((IData)(vlTOPp->PSWUid) 
                                   << 1U)) | (2U & 
                                              ((IData)(vlTOPp->PSWUid) 
                                               << 1U)))));
    vlTOPp->PSK29k = ((((- (IData)((IData)(vlTOPp->PShmEc))) 
                        & ((8U & ((IData)(vlTOPp->PSrjO1) 
                                  << 3U)) | ((4U & 
                                              ((IData)(vlTOPp->PSrjO1) 
                                               << 2U)) 
                                             | (2U 
                                                & ((IData)(vlTOPp->PSrjO1) 
                                                   << 1U))))) 
                       | ((- (IData)((IData)(vlTOPp->PSL88w))) 
                          & ((8U & ((IData)(vlTOPp->PSrjO1) 
                                    << 2U)) | (4U & 
                                               ((IData)(vlTOPp->PSrjO1) 
                                                << 1U))))) 
                      | ((- (IData)((IData)(vlTOPp->PSoMiO))) 
                         & ((8U & ((IData)(vlTOPp->PSrjO1) 
                                   << 1U)) | (2U & 
                                              ((IData)(vlTOPp->PSrjO1) 
                                               << 1U)))));
    vlTOPp->PSIkY9 = (0xfU & ((((- (IData)((1U & ((vlTOPp->PSmWu0 
                                                   >> 0x18U) 
                                                  & (vlTOPp->PSmWu0 
                                                     >> 0x1bU))))) 
                                & (- (IData)((1U & 
                                              ((IData)(vlTOPp->PSdioD) 
                                               >> 3U))))) 
                               | ((- (IData)((1U & 
                                              ((vlTOPp->PSmWu0 
                                                >> 0x19U) 
                                               & (vlTOPp->PSmWu0 
                                                  >> 0x1bU))))) 
                                  & ((0xcU & ((- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PSdioD) 
                                                             >> 3U)))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSdioD) 
                                                            >> 1U)))))))) 
                              | ((- (IData)((1U & (
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU) 
                                                   & (vlTOPp->PSmWu0 
                                                      >> 0x1bU))))) 
                                 & (IData)(vlTOPp->PSdioD))));
    vlTOPp->PSHO4j = (0xfU & ((((- (IData)((1U & ((vlTOPp->PSmWu0 
                                                   >> 0x18U) 
                                                  & (vlTOPp->PSmWu0 
                                                     >> 0x1bU))))) 
                                & (- (IData)((1U & 
                                              ((IData)(vlTOPp->PSijDA) 
                                               >> 3U))))) 
                               | ((- (IData)((1U & 
                                              ((vlTOPp->PSmWu0 
                                                >> 0x19U) 
                                               & (vlTOPp->PSmWu0 
                                                  >> 0x1bU))))) 
                                  & ((0xcU & ((- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PSijDA) 
                                                             >> 3U)))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSijDA) 
                                                            >> 1U)))))))) 
                              | ((- (IData)((1U & (
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU) 
                                                   & (vlTOPp->PSmWu0 
                                                      >> 0x1bU))))) 
                                 & (IData)(vlTOPp->PSijDA))));
    vlTOPp->PSnIW1 = ((0xffffff00U & vlTOPp->PSnIW1) 
                      | (0xffU & (((- (IData)((1U & (IData)(vlTOPp->PSTrjy)))) 
                                   & (IData)((vlTOPp->PSam4P 
                                              >> 0x20U))) 
                                  | (- (IData)((1U 
                                                & (IData)(vlTOPp->PSaqnL)))))));
    vlTOPp->PSnIW1 = ((0xffff00ffU & vlTOPp->PSnIW1) 
                      | (0xff00U & ((((- (IData)((1U 
                                                  & ((IData)(vlTOPp->PSTrjy) 
                                                     >> 1U)))) 
                                      & (IData)((vlTOPp->PSam4P 
                                                 >> 0x28U))) 
                                     | (- (IData)((1U 
                                                   & ((IData)(vlTOPp->PSaqnL) 
                                                      >> 1U))))) 
                                    << 8U)));
    vlTOPp->PSnIW1 = ((0xff00ffffU & vlTOPp->PSnIW1) 
                      | (0xff0000U & ((((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PSTrjy) 
                                                       >> 2U)))) 
                                        & (IData)((vlTOPp->PSam4P 
                                                   >> 0x30U))) 
                                       | (- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSaqnL) 
                                                        >> 2U))))) 
                                      << 0x10U)));
    vlTOPp->PSnIW1 = ((0xffffffU & vlTOPp->PSnIW1) 
                      | (0xff000000U & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSTrjy) 
                                                         >> 3U)))) 
                                          & (IData)(
                                                    (vlTOPp->PSam4P 
                                                     >> 0x38U))) 
                                         | (- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSaqnL) 
                                                          >> 3U))))) 
                                        << 0x18U)));
    vlTOPp->PSXwfT = ((0xffffff00U & vlTOPp->PSXwfT) 
                      | (0xffU & (((- (IData)((1U & (IData)(vlTOPp->PSli5Y)))) 
                                   & (IData)(vlTOPp->PSam4P)) 
                                  | (- (IData)((1U 
                                                & (IData)(vlTOPp->PSK29k)))))));
    vlTOPp->PSXwfT = ((0xffff00ffU & vlTOPp->PSXwfT) 
                      | (0xff00U & ((((- (IData)((1U 
                                                  & ((IData)(vlTOPp->PSli5Y) 
                                                     >> 1U)))) 
                                      & (IData)((vlTOPp->PSam4P 
                                                 >> 8U))) 
                                     | (- (IData)((1U 
                                                   & ((IData)(vlTOPp->PSK29k) 
                                                      >> 1U))))) 
                                    << 8U)));
    vlTOPp->PSXwfT = ((0xff00ffffU & vlTOPp->PSXwfT) 
                      | (0xff0000U & ((((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PSli5Y) 
                                                       >> 2U)))) 
                                        & (IData)((vlTOPp->PSam4P 
                                                   >> 0x10U))) 
                                       | (- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSK29k) 
                                                        >> 2U))))) 
                                      << 0x10U)));
    vlTOPp->PSXwfT = ((0xffffffU & vlTOPp->PSXwfT) 
                      | (0xff000000U & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSli5Y) 
                                                         >> 3U)))) 
                                          & (IData)(
                                                    (vlTOPp->PSam4P 
                                                     >> 0x18U))) 
                                         | (- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSK29k) 
                                                          >> 3U))))) 
                                        << 0x18U)));
}

VL_INLINE_OPT void Vtop::PShRMI(Vtop_PS5lFc* __restrict vlSymsp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop::PShRMI\n"); );
    Vtop* const __restrict vlTOPp VL_ATTR_UNUSED = vlSymsp->TOPp;
    // Variables
    WData PSdUzG[5];
    WData PST5Qn[5];
    WData PS4XEr[5];
    // Body
    vlTOPp->PSlsns = ((0x8000000U & vlTOPp->PSmWu0)
                       ? ((0x20U & vlTOPp->PSmWu0) ? 
                          ((0x10U & vlTOPp->PSmWu0)
                            ? 0x17U : 0xfU) : ((0x10U 
                                                & vlTOPp->PSmWu0)
                                                ? 7U
                                                : 0U))
                       : ((0x20U & vlTOPp->PSmWu0) ? 
                          ((0x10U & vlTOPp->PSmWu0)
                            ? 0x18U : 0x10U) : ((0x10U 
                                                 & vlTOPp->PSmWu0)
                                                 ? 8U
                                                 : 0U)));
    vlTOPp->PSWUee = ((((vlTOPp->PSlgOQ | (((QData)((IData)(
                                                            (0xffU 
                                                             & ((- (IData)(
                                                                           (1U 
                                                                            & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                               & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                & (IData)(vlTOPp->PSuviw))))) 
                                            << 0x38U) 
                                           | (((QData)((IData)(
                                                               (0xffU 
                                                                & ((- (IData)(
                                                                              (1U 
                                                                               & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                   & (IData)(vlTOPp->PSuviw))))) 
                                               << 0x30U) 
                                              | (((QData)((IData)(
                                                                  (0xffU 
                                                                   & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                      & (IData)(vlTOPp->PSuviw))))) 
                                                  << 0x28U) 
                                                 | (((QData)((IData)(
                                                                     (0xffU 
                                                                      & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                         & (IData)(vlTOPp->PSuviw))))) 
                                                     << 0x20U) 
                                                    | (((QData)((IData)(
                                                                        (0xffU 
                                                                         & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                            & (IData)(vlTOPp->PSuviw))))) 
                                                        << 0x18U) 
                                                       | (((QData)((IData)(
                                                                           (0xffU 
                                                                            & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                               & (IData)(vlTOPp->PSuviw))))) 
                                                           << 0x10U) 
                                                          | (((QData)((IData)(
                                                                              (0xffU 
                                                                               & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                                & (IData)(vlTOPp->PSuviw))))) 
                                                              << 8U) 
                                                             | (QData)((IData)(
                                                                               (0xffU 
                                                                                & ((- (IData)(
                                                                                (1U 
                                                                                & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x1aU))))) 
                                                                                & (IData)(vlTOPp->PSuviw))))))))))))) 
                        | (((QData)((IData)((0xffffU 
                                             & ((- (IData)(
                                                           (1U 
                                                            & ((vlTOPp->PSmWu0 
                                                                >> 6U) 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 0x19U))))) 
                                                & (IData)(vlTOPp->PSuviw))))) 
                            << 0x30U) | (((QData)((IData)(
                                                          (0xffffU 
                                                           & ((- (IData)(
                                                                         (1U 
                                                                          & ((vlTOPp->PSmWu0 
                                                                              >> 6U) 
                                                                             & (vlTOPp->PSmWu0 
                                                                                >> 0x19U))))) 
                                                              & (IData)(vlTOPp->PSuviw))))) 
                                          << 0x20U) 
                                         | (((QData)((IData)(
                                                             (0xffffU 
                                                              & ((- (IData)(
                                                                            (1U 
                                                                             & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x19U))))) 
                                                                 & (IData)(vlTOPp->PSuviw))))) 
                                             << 0x10U) 
                                            | (QData)((IData)(
                                                              (0xffffU 
                                                               & ((- (IData)(
                                                                             (1U 
                                                                              & ((vlTOPp->PSmWu0 
                                                                                >> 6U) 
                                                                                & (vlTOPp->PSmWu0 
                                                                                >> 0x19U))))) 
                                                                  & (IData)(vlTOPp->PSuviw))))))))) 
                       | (((QData)((IData)(((- (IData)(
                                                       (1U 
                                                        & ((vlTOPp->PSmWu0 
                                                            >> 6U) 
                                                           & (vlTOPp->PSmWu0 
                                                              >> 0x18U))))) 
                                            & (IData)(vlTOPp->PSuviw)))) 
                           << 0x20U) | (QData)((IData)(
                                                       ((- (IData)(
                                                                   (1U 
                                                                    & ((vlTOPp->PSmWu0 
                                                                        >> 6U) 
                                                                       & (vlTOPp->PSmWu0 
                                                                          >> 0x18U))))) 
                                                        & (IData)(vlTOPp->PSuviw)))))) 
                      | (((QData)((IData)(vlTOPp->PSlsns)) 
                          << 0x38U) | (((QData)((IData)(vlTOPp->PSlsns)) 
                                        << 0x30U) | 
                                       (((QData)((IData)(vlTOPp->PSlsns)) 
                                         << 0x28U) 
                                        | (((QData)((IData)(vlTOPp->PSlsns)) 
                                            << 0x20U) 
                                           | (((QData)((IData)(vlTOPp->PSlsns)) 
                                               << 0x18U) 
                                              | (((QData)((IData)(vlTOPp->PSlsns)) 
                                                  << 0x10U) 
                                                 | (((QData)((IData)(vlTOPp->PSlsns)) 
                                                     << 8U) 
                                                    | (QData)((IData)(vlTOPp->PSlsns))))))))));
    vlTOPp->PSe3BX = ((3U == (3U & (IData)((vlTOPp->PS9O7F 
                                            >> 0xbU))))
                       ? vlTOPp->PSam4P : (QData)((IData)(vlTOPp->PSoDZw)));
    if ((0U == (3U & (IData)((vlTOPp->PSgGSt >> 6U))))) {
        vlTOPp->PSqRkA = 0ULL;
    } else {
        if ((1U == (3U & (IData)((vlTOPp->PSgGSt >> 6U))))) {
            vlTOPp->PSqRkA = vlTOPp->PSuviw;
        } else {
            if ((2U == (3U & (IData)((vlTOPp->PSgGSt 
                                      >> 6U))))) {
                vlTOPp->PSqRkA = vlTOPp->PSe3BX;
            }
        }
    }
    vlTOPp->PSMhqT = ((0xeU & (IData)(vlTOPp->PSMhqT)) 
                      | (1U & (IData)((vlTOPp->PSWUee 
                                       >> 0x27U))));
    vlTOPp->PSMhqT = ((0xdU & (IData)(vlTOPp->PSMhqT)) 
                      | (2U & ((IData)((vlTOPp->PSWUee 
                                        >> 0x2fU)) 
                               << 1U)));
    vlTOPp->PSMhqT = ((0xbU & (IData)(vlTOPp->PSMhqT)) 
                      | (4U & ((IData)((vlTOPp->PSWUee 
                                        >> 0x37U)) 
                               << 2U)));
    vlTOPp->PSMhqT = ((7U & (IData)(vlTOPp->PSMhqT)) 
                      | (8U & ((IData)((vlTOPp->PSWUee 
                                        >> 0x3fU)) 
                               << 3U)));
    vlTOPp->PSvq3S = ((0xeU & (IData)(vlTOPp->PSvq3S)) 
                      | (1U & (IData)((vlTOPp->PSWUee 
                                       >> 7U))));
    vlTOPp->PSvq3S = ((0xdU & (IData)(vlTOPp->PSvq3S)) 
                      | (2U & ((IData)((vlTOPp->PSWUee 
                                        >> 0xfU)) << 1U)));
    vlTOPp->PSvq3S = ((0xbU & (IData)(vlTOPp->PSvq3S)) 
                      | (4U & ((IData)((vlTOPp->PSWUee 
                                        >> 0x17U)) 
                               << 2U)));
    vlTOPp->PSvq3S = ((7U & (IData)(vlTOPp->PSvq3S)) 
                      | (8U & ((IData)((vlTOPp->PSWUee 
                                        >> 0x1fU)) 
                               << 3U)));
    vlTOPp->PSUcrs = (1U & (vlTOPp->PSmWu0 >> 0x17U));
    vlTOPp->PSFZAP = (1U & ((vlTOPp->PSmWu0 >> 0x14U) 
                            | (vlTOPp->PSmWu0 >> 0x15U)));
    vlTOPp->PSPHbz = (1U & (((((((vlTOPp->PSmWu0 >> 0x16U) 
                                 | (vlTOPp->PSmWu0 
                                    >> 0xfU)) | (vlTOPp->PSmWu0 
                                                 >> 0xeU)) 
                               | (vlTOPp->PSmWu0 >> 0x13U)) 
                              | (vlTOPp->PSmWu0 >> 0x12U)) 
                             | (vlTOPp->PSmWu0 >> 0x11U)) 
                            | (vlTOPp->PSmWu0 >> 0x10U)));
    vlTOPp->PSqqyY = ((IData)(vlTOPp->PSPHbz) | (IData)(vlTOPp->PSFZAP));
    vlTOPp->PSxzI1 = (((- (IData)((IData)(vlTOPp->PSFZAP))) 
                       & (~ (IData)((vlTOPp->PSam4P 
                                     >> 0x20U)))) | 
                      ((- (IData)(((IData)(vlTOPp->PSPHbz) 
                                   | (IData)(vlTOPp->PSUcrs)))) 
                       & (IData)((vlTOPp->PSam4P >> 0x20U))));
    vlTOPp->PSW0ZW = (((- (IData)((IData)(vlTOPp->PSPHbz))) 
                       & (~ (IData)((vlTOPp->PSWUee 
                                     >> 0x20U)))) | 
                      ((- (IData)(((IData)(vlTOPp->PSFZAP) 
                                   | (IData)(vlTOPp->PSUcrs)))) 
                       & (IData)((vlTOPp->PSWUee >> 0x20U))));
    vlTOPp->PS0aEv = (1ULL | vlTOPp->PS0aEv);
    vlTOPp->PS0aEv = ((0xffffffdffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSqqyY) 
                                                | (~ 
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU)))))) 
                         << 9U));
    vlTOPp->PS0aEv = ((0xffffbffffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSqqyY) 
                                                | (~ 
                                                   ((vlTOPp->PSmWu0 
                                                     >> 0x1aU) 
                                                    | (vlTOPp->PSmWu0 
                                                       >> 0x19U))))))) 
                         << 0x12U));
    vlTOPp->PS0aEv = ((0xff7ffffffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSqqyY) 
                                                | (~ 
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU)))))) 
                         << 0x1bU));
    vlTOPp->PSicBN = ((0xffffffffeULL & vlTOPp->PSicBN) 
                      | (IData)((IData)(vlTOPp->PSqqyY)));
    vlTOPp->PSicBN = ((0xffffffdffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSqqyY) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU)))) 
                         << 9U));
    vlTOPp->PSicBN = ((0xffffbffffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSqqyY) 
                                          & ((vlTOPp->PSmWu0 
                                              >> 0x1aU) 
                                             | (vlTOPp->PSmWu0 
                                                >> 0x19U))))) 
                         << 0x12U));
    vlTOPp->PSicBN = ((0xff7ffffffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSqqyY) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU)))) 
                         << 0x1bU));
    vlTOPp->PSBeoN = (0xffU & vlTOPp->PSxzI1);
    vlTOPp->PS0aEv = ((0xffffffe01ULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)(vlTOPp->PSBeoN)) 
                         << 1U));
    vlTOPp->PSavdE = (0xffU & vlTOPp->PSW0ZW);
    vlTOPp->PSicBN = ((0xffffffe01ULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(vlTOPp->PSavdE)) 
                         << 1U));
    vlTOPp->PSBeoN = (0xffU & (vlTOPp->PSxzI1 >> 8U));
    vlTOPp->PS0aEv = ((0xffffc03ffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)(vlTOPp->PSBeoN)) 
                         << 0xaU));
    vlTOPp->PSavdE = (0xffU & (vlTOPp->PSW0ZW >> 8U));
    vlTOPp->PSicBN = ((0xffffc03ffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(vlTOPp->PSavdE)) 
                         << 0xaU));
    vlTOPp->PSBeoN = (0xffU & (vlTOPp->PSxzI1 >> 0x10U));
    vlTOPp->PS0aEv = ((0xff807ffffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)(vlTOPp->PSBeoN)) 
                         << 0x13U));
    vlTOPp->PSavdE = (0xffU & (vlTOPp->PSW0ZW >> 0x10U));
    vlTOPp->PSicBN = ((0xff807ffffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(vlTOPp->PSavdE)) 
                         << 0x13U));
    vlTOPp->PSBeoN = (0xffU & (vlTOPp->PSxzI1 >> 0x18U));
    vlTOPp->PS0aEv = ((0xfffffffULL & vlTOPp->PS0aEv) 
                      | ((QData)((IData)(vlTOPp->PSBeoN)) 
                         << 0x1cU));
    vlTOPp->PSavdE = (0xffU & (vlTOPp->PSW0ZW >> 0x18U));
    vlTOPp->PSicBN = ((0xfffffffULL & vlTOPp->PSicBN) 
                      | ((QData)((IData)(vlTOPp->PSavdE)) 
                         << 0x1cU));
    vlTOPp->PSuoYd = ((7U & (IData)(vlTOPp->PSuoYd)) 
                      | (8U & ((IData)((1ULL & ((vlTOPp->PS0aEv 
                                                 + vlTOPp->PSicBN) 
                                                >> 0x24U))) 
                               << 3U)));
    vlTOPp->PSUAsy = ((0xffffffU & vlTOPp->PSUAsy) 
                      | (0xff000000U & ((IData)((0xffULL 
                                                 & ((vlTOPp->PS0aEv 
                                                     + vlTOPp->PSicBN) 
                                                    >> 0x1cU))) 
                                        << 0x18U)));
    vlTOPp->PSuoYd = ((0xbU & (IData)(vlTOPp->PSuoYd)) 
                      | (4U & (((IData)(vlTOPp->PS0aEv) 
                                + (IData)(vlTOPp->PSicBN)) 
                               >> 0x19U)));
    vlTOPp->PSUAsy = ((0xff00ffffU & vlTOPp->PSUAsy) 
                      | (0xff0000U & (((IData)(vlTOPp->PS0aEv) 
                                       + (IData)(vlTOPp->PSicBN)) 
                                      >> 3U)));
    vlTOPp->PSuoYd = ((0xdU & (IData)(vlTOPp->PSuoYd)) 
                      | (2U & (((IData)(vlTOPp->PS0aEv) 
                                + (IData)(vlTOPp->PSicBN)) 
                               >> 0x11U)));
    vlTOPp->PSUAsy = ((0xffff00ffU & vlTOPp->PSUAsy) 
                      | (0xff00U & (((IData)(vlTOPp->PS0aEv) 
                                     + (IData)(vlTOPp->PSicBN)) 
                                    >> 2U)));
    vlTOPp->PSuoYd = ((0xeU & (IData)(vlTOPp->PSuoYd)) 
                      | (1U & (((IData)(vlTOPp->PS0aEv) 
                                + (IData)(vlTOPp->PSicBN)) 
                               >> 9U)));
    vlTOPp->PSUAsy = ((0xffffff00U & vlTOPp->PSUAsy) 
                      | (0xffU & (((IData)(vlTOPp->PS0aEv) 
                                   + (IData)(vlTOPp->PSicBN)) 
                                  >> 1U)));
    vlTOPp->PSeZ8Z = (1U & (vlTOPp->PSmWu0 >> 0x17U));
    vlTOPp->PSLRBS = (1U & ((vlTOPp->PSmWu0 >> 0x14U) 
                            | (vlTOPp->PSmWu0 >> 0x15U)));
    vlTOPp->PS4dnI = (1U & (((((((vlTOPp->PSmWu0 >> 0x16U) 
                                 | (vlTOPp->PSmWu0 
                                    >> 0xfU)) | (vlTOPp->PSmWu0 
                                                 >> 0xeU)) 
                               | (vlTOPp->PSmWu0 >> 0x13U)) 
                              | (vlTOPp->PSmWu0 >> 0x12U)) 
                             | (vlTOPp->PSmWu0 >> 0x11U)) 
                            | (vlTOPp->PSmWu0 >> 0x10U)));
    vlTOPp->PSgQ5s = ((IData)(vlTOPp->PS4dnI) | (IData)(vlTOPp->PSLRBS));
    vlTOPp->PSeAZv = (((- (IData)((IData)(vlTOPp->PSLRBS))) 
                       & (~ (IData)(vlTOPp->PSam4P))) 
                      | ((- (IData)(((IData)(vlTOPp->PS4dnI) 
                                     | (IData)(vlTOPp->PSeZ8Z)))) 
                         & (IData)(vlTOPp->PSam4P)));
    vlTOPp->PSbFfq = (((- (IData)((IData)(vlTOPp->PS4dnI))) 
                       & (~ (IData)(vlTOPp->PSWUee))) 
                      | ((- (IData)(((IData)(vlTOPp->PSLRBS) 
                                     | (IData)(vlTOPp->PSeZ8Z)))) 
                         & (IData)(vlTOPp->PSWUee)));
    vlTOPp->PSjoUt = (1ULL | vlTOPp->PSjoUt);
    vlTOPp->PSjoUt = ((0xffffffdffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSgQ5s) 
                                                | (~ 
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU)))))) 
                         << 9U));
    vlTOPp->PSjoUt = ((0xffffbffffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSgQ5s) 
                                                | (~ 
                                                   ((vlTOPp->PSmWu0 
                                                     >> 0x1aU) 
                                                    | (vlTOPp->PSmWu0 
                                                       >> 0x19U))))))) 
                         << 0x12U));
    vlTOPp->PSjoUt = ((0xff7ffffffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)((1U & ((IData)(vlTOPp->PSgQ5s) 
                                                | (~ 
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x1aU)))))) 
                         << 0x1bU));
    vlTOPp->PS2dpZ = ((0xffffffffeULL & vlTOPp->PS2dpZ) 
                      | (IData)((IData)(vlTOPp->PSgQ5s)));
    vlTOPp->PS2dpZ = ((0xffffffdffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSgQ5s) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU)))) 
                         << 9U));
    vlTOPp->PS2dpZ = ((0xffffbffffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSgQ5s) 
                                          & ((vlTOPp->PSmWu0 
                                              >> 0x1aU) 
                                             | (vlTOPp->PSmWu0 
                                                >> 0x19U))))) 
                         << 0x12U));
    vlTOPp->PS2dpZ = ((0xff7ffffffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(((IData)(vlTOPp->PSgQ5s) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU)))) 
                         << 0x1bU));
    vlTOPp->PSnhr2 = (0xffU & vlTOPp->PSeAZv);
    vlTOPp->PSjoUt = ((0xffffffe01ULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)(vlTOPp->PSnhr2)) 
                         << 1U));
    vlTOPp->PSPXlX = (0xffU & vlTOPp->PSbFfq);
    vlTOPp->PS2dpZ = ((0xffffffe01ULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(vlTOPp->PSPXlX)) 
                         << 1U));
    vlTOPp->PSnhr2 = (0xffU & (vlTOPp->PSeAZv >> 8U));
    vlTOPp->PSjoUt = ((0xffffc03ffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)(vlTOPp->PSnhr2)) 
                         << 0xaU));
    vlTOPp->PSPXlX = (0xffU & (vlTOPp->PSbFfq >> 8U));
    vlTOPp->PS2dpZ = ((0xffffc03ffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(vlTOPp->PSPXlX)) 
                         << 0xaU));
    vlTOPp->PSnhr2 = (0xffU & (vlTOPp->PSeAZv >> 0x10U));
    vlTOPp->PSjoUt = ((0xff807ffffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)(vlTOPp->PSnhr2)) 
                         << 0x13U));
    vlTOPp->PSPXlX = (0xffU & (vlTOPp->PSbFfq >> 0x10U));
    vlTOPp->PS2dpZ = ((0xff807ffffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(vlTOPp->PSPXlX)) 
                         << 0x13U));
    vlTOPp->PSnhr2 = (0xffU & (vlTOPp->PSeAZv >> 0x18U));
    vlTOPp->PSjoUt = ((0xfffffffULL & vlTOPp->PSjoUt) 
                      | ((QData)((IData)(vlTOPp->PSnhr2)) 
                         << 0x1cU));
    vlTOPp->PSPXlX = (0xffU & (vlTOPp->PSbFfq >> 0x18U));
    vlTOPp->PS2dpZ = ((0xfffffffULL & vlTOPp->PS2dpZ) 
                      | ((QData)((IData)(vlTOPp->PSPXlX)) 
                         << 0x1cU));
    vlTOPp->PSswX8 = ((7U & (IData)(vlTOPp->PSswX8)) 
                      | (8U & ((IData)((1ULL & ((vlTOPp->PSjoUt 
                                                 + vlTOPp->PS2dpZ) 
                                                >> 0x24U))) 
                               << 3U)));
    vlTOPp->PSxWI1 = ((0xffffffU & vlTOPp->PSxWI1) 
                      | (0xff000000U & ((IData)((0xffULL 
                                                 & ((vlTOPp->PSjoUt 
                                                     + vlTOPp->PS2dpZ) 
                                                    >> 0x1cU))) 
                                        << 0x18U)));
    vlTOPp->PSswX8 = ((0xbU & (IData)(vlTOPp->PSswX8)) 
                      | (4U & (((IData)(vlTOPp->PSjoUt) 
                                + (IData)(vlTOPp->PS2dpZ)) 
                               >> 0x19U)));
    vlTOPp->PSxWI1 = ((0xff00ffffU & vlTOPp->PSxWI1) 
                      | (0xff0000U & (((IData)(vlTOPp->PSjoUt) 
                                       + (IData)(vlTOPp->PS2dpZ)) 
                                      >> 3U)));
    vlTOPp->PSswX8 = ((0xdU & (IData)(vlTOPp->PSswX8)) 
                      | (2U & (((IData)(vlTOPp->PSjoUt) 
                                + (IData)(vlTOPp->PS2dpZ)) 
                               >> 0x11U)));
    vlTOPp->PSxWI1 = ((0xffff00ffU & vlTOPp->PSxWI1) 
                      | (0xff00U & (((IData)(vlTOPp->PSjoUt) 
                                     + (IData)(vlTOPp->PS2dpZ)) 
                                    >> 2U)));
    vlTOPp->PSswX8 = ((0xeU & (IData)(vlTOPp->PSswX8)) 
                      | (1U & (((IData)(vlTOPp->PSjoUt) 
                                + (IData)(vlTOPp->PS2dpZ)) 
                               >> 9U)));
    vlTOPp->PSxWI1 = ((0xffffff00U & vlTOPp->PSxWI1) 
                      | (0xffU & (((IData)(vlTOPp->PSjoUt) 
                                   + (IData)(vlTOPp->PS2dpZ)) 
                                  >> 1U)));
    vlTOPp->PSTuB4[0U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x20U)));
    vlTOPp->PSTuB4[1U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x28U)));
    vlTOPp->PSTuB4[2U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x30U)));
    vlTOPp->PSTuB4[3U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x38U)));
    vlTOPp->PSe5cm[0U] = (0xffU & (IData)(vlTOPp->PSWUee));
    vlTOPp->PSe5cm[1U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 8U)));
    vlTOPp->PSe5cm[2U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x10U)));
    vlTOPp->PSe5cm[3U] = (0xffU & (IData)((vlTOPp->PSWUee 
                                           >> 0x18U)));
    if ((2U == (3U & (IData)((vlTOPp->PS9O7F >> 0xbU))))) {
        vlTOPp->PSXWiA[0U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
        vlTOPp->PSXWiA[1U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
        vlTOPp->PSXWiA[2U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
        vlTOPp->PSXWiA[3U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
    } else {
        if ((3U == (3U & (IData)((vlTOPp->PS9O7F >> 0xbU))))) {
            vlTOPp->PSXWiA[0U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
            vlTOPp->PSXWiA[1U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSqRkA 
                                                     >> 0x10U)));
            vlTOPp->PSXWiA[2U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSqRkA 
                                                     >> 0x20U)));
            vlTOPp->PSXWiA[3U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSqRkA 
                                                     >> 0x30U)));
        } else {
            vlTOPp->PSXWiA[0U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
            vlTOPp->PSXWiA[1U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSqRkA 
                                                     >> 0x10U)));
            vlTOPp->PSXWiA[2U] = (0xffffU & (IData)(vlTOPp->PSqRkA));
            vlTOPp->PSXWiA[3U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSqRkA 
                                                     >> 0x10U)));
        }
    }
    vlTOPp->PSfYNR = ((0xeU & (IData)(vlTOPp->PSfYNR)) 
                      | (1U & (~ (IData)((0U != (0xffU 
                                                 & vlTOPp->PSUAsy))))));
    vlTOPp->PSfYNR = ((0xdU & (IData)(vlTOPp->PSfYNR)) 
                      | (2U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSUAsy 
                                                     >> 8U))))) 
                               << 1U)));
    vlTOPp->PSfYNR = ((0xbU & (IData)(vlTOPp->PSfYNR)) 
                      | (4U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSUAsy 
                                                     >> 0x10U))))) 
                               << 2U)));
    vlTOPp->PSfYNR = ((7U & (IData)(vlTOPp->PSfYNR)) 
                      | (8U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSUAsy 
                                                     >> 0x18U))))) 
                               << 3U)));
    vlTOPp->PSPvgg = ((0xeU & (IData)(vlTOPp->PSPvgg)) 
                      | (1U & (vlTOPp->PSUAsy >> 7U)));
    vlTOPp->PSPvgg = ((0xdU & (IData)(vlTOPp->PSPvgg)) 
                      | (2U & (vlTOPp->PSUAsy >> 0xeU)));
    vlTOPp->PSPvgg = ((0xbU & (IData)(vlTOPp->PSPvgg)) 
                      | (4U & (vlTOPp->PSUAsy >> 0x15U)));
    vlTOPp->PSPvgg = ((7U & (IData)(vlTOPp->PSPvgg)) 
                      | (8U & (vlTOPp->PSUAsy >> 0x1cU)));
    vlTOPp->PSTHQo = ((0xeU & (IData)(vlTOPp->PSTHQo)) 
                      | (1U & (~ (IData)((0U != (0xffU 
                                                 & vlTOPp->PSxWI1))))));
    vlTOPp->PSTHQo = ((0xdU & (IData)(vlTOPp->PSTHQo)) 
                      | (2U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSxWI1 
                                                     >> 8U))))) 
                               << 1U)));
    vlTOPp->PSTHQo = ((0xbU & (IData)(vlTOPp->PSTHQo)) 
                      | (4U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSxWI1 
                                                     >> 0x10U))))) 
                               << 2U)));
    vlTOPp->PSTHQo = ((7U & (IData)(vlTOPp->PSTHQo)) 
                      | (8U & ((~ (IData)((0U != (0xffU 
                                                  & (vlTOPp->PSxWI1 
                                                     >> 0x18U))))) 
                               << 3U)));
    vlTOPp->PSlYJK = ((0xeU & (IData)(vlTOPp->PSlYJK)) 
                      | (1U & (vlTOPp->PSxWI1 >> 7U)));
    vlTOPp->PSlYJK = ((0xdU & (IData)(vlTOPp->PSlYJK)) 
                      | (2U & (vlTOPp->PSxWI1 >> 0xeU)));
    vlTOPp->PSlYJK = ((0xbU & (IData)(vlTOPp->PSlYJK)) 
                      | (4U & (vlTOPp->PSxWI1 >> 0x15U)));
    vlTOPp->PSlYJK = ((7U & (IData)(vlTOPp->PSlYJK)) 
                      | (8U & (vlTOPp->PSxWI1 >> 0x1cU)));
    vlTOPp->PS3cWl = ((0xeU & (IData)(vlTOPp->PS3cWl)) 
                      | ((((7U == (7U & (~ (vlTOPp->PSTuB4
                                            [0U] >> 5U)))) 
                           & ((vlTOPp->PSmWu0 >> 0x18U) 
                              | (~ (vlTOPp->PSTuB4[0U] 
                                    >> 4U)))) & ((~ 
                                                  (vlTOPp->PSmWu0 
                                                   >> 0x1aU)) 
                                                 | (~ 
                                                    (vlTOPp->PSTuB4
                                                     [0U] 
                                                     >> 3U)))) 
                         | (((7U == (7U & (vlTOPp->PSTuB4
                                           [0U] >> 5U))) 
                             & ((vlTOPp->PSmWu0 >> 0x18U) 
                                | (vlTOPp->PSTuB4[0U] 
                                   >> 4U))) & ((~ (vlTOPp->PSmWu0 
                                                   >> 0x1aU)) 
                                               | (vlTOPp->PSTuB4
                                                  [0U] 
                                                  >> 3U)))));
    vlTOPp->PS3cWl = ((0xdU & (IData)(vlTOPp->PS3cWl)) 
                      | (((0x1fU == (0x1fU & (~ (vlTOPp->PSTuB4
                                                 [1U] 
                                                 >> 3U)))) 
                          | (0x1fU == (0x1fU & (vlTOPp->PSTuB4
                                                [1U] 
                                                >> 3U)))) 
                         << 1U));
    vlTOPp->PS3cWl = ((0xbU & (IData)(vlTOPp->PS3cWl)) 
                      | ((((0xfU == (0xfU & (~ (vlTOPp->PSTuB4
                                                [2U] 
                                                >> 4U)))) 
                           & ((vlTOPp->PSmWu0 >> 0x19U) 
                              | (~ (vlTOPp->PSTuB4[2U] 
                                    >> 3U)))) | ((0xfU 
                                                  == 
                                                  (0xfU 
                                                   & (vlTOPp->PSTuB4
                                                      [2U] 
                                                      >> 4U))) 
                                                 & ((vlTOPp->PSmWu0 
                                                     >> 0x19U) 
                                                    | (vlTOPp->PSTuB4
                                                       [2U] 
                                                       >> 3U)))) 
                         << 2U));
    vlTOPp->PS3cWl = ((7U & (IData)(vlTOPp->PS3cWl)) 
                      | (((0x1fU == (0x1fU & (~ (vlTOPp->PSTuB4
                                                 [3U] 
                                                 >> 3U)))) 
                          | (0x1fU == (0x1fU & (vlTOPp->PSTuB4
                                                [3U] 
                                                >> 3U)))) 
                         << 3U));
    vlTOPp->PSnO2I = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x1aU)))) 
                                & (IData)(vlTOPp->PS3cWl)) 
                               | ((0xcU & ((- (IData)(
                                                      (1U 
                                                       & ((vlTOPp->PSmWu0 
                                                           >> 0x19U) 
                                                          & ((IData)(vlTOPp->PS3cWl) 
                                                             >> 2U))))) 
                                           << 2U)) 
                                  | (3U & (- (IData)(
                                                     (1U 
                                                      & ((vlTOPp->PSmWu0 
                                                          >> 0x19U) 
                                                         & (IData)(vlTOPp->PS3cWl)))))))) 
                              | (- (IData)((1U & ((vlTOPp->PSmWu0 
                                                   >> 0x18U) 
                                                  & (IData)(vlTOPp->PS3cWl)))))));
    vlTOPp->PS6rt8 = ((((- (IData)((IData)(vlTOPp->PSTM3P))) 
                        & ((8U & (vlTOPp->PSTuB4[3U] 
                                  >> 4U)) | ((4U & 
                                              (vlTOPp->PSTuB4
                                               [2U] 
                                               >> 5U)) 
                                             | ((2U 
                                                 & (vlTOPp->PSTuB4
                                                    [1U] 
                                                    >> 6U)) 
                                                | (1U 
                                                   & (vlTOPp->PSTuB4
                                                      [0U] 
                                                      >> 7U)))))) 
                       | ((- (IData)((1U & (((- (IData)((IData)(vlTOPp->PSomLH))) 
                                             >> 1U) 
                                            & (vlTOPp->PSmWu0 
                                               >> 0x19U))))) 
                          & ((8U & (vlTOPp->PSTuB4[2U] 
                                    >> 4U)) | ((4U 
                                                & (vlTOPp->PSTuB4
                                                   [2U] 
                                                   >> 5U)) 
                                               | ((2U 
                                                   & (vlTOPp->PSTuB4
                                                      [0U] 
                                                      >> 6U)) 
                                                  | (1U 
                                                     & (vlTOPp->PSTuB4
                                                        [0U] 
                                                        >> 7U))))))) 
                      | ((- (IData)((IData)(vlTOPp->PSGVKP))) 
                         & ((8U & (vlTOPp->PSTuB4[0U] 
                                   >> 4U)) | ((4U & 
                                               (vlTOPp->PSTuB4
                                                [0U] 
                                                >> 5U)) 
                                              | ((2U 
                                                  & (vlTOPp->PSTuB4
                                                     [0U] 
                                                     >> 6U)) 
                                                 | (1U 
                                                    & (vlTOPp->PSTuB4
                                                       [0U] 
                                                       >> 7U)))))));
    vlTOPp->PSQ3Lq = ((((- (IData)((1U & (((IData)(vlTOPp->PSomLH) 
                                           | (vlTOPp->PSmWu0 
                                              >> 8U)) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU))))) 
                        & ((0xf8000U & (vlTOPp->PSTuB4
                                        [3U] << 0xfU)) 
                           | ((0x7c00U & (vlTOPp->PSTuB4
                                          [2U] << 0xaU)) 
                              | ((0x3e0U & (vlTOPp->PSTuB4
                                            [1U] << 5U)) 
                                 | (0x1fU & vlTOPp->PSTuB4
                                    [0U]))))) | ((- (IData)(
                                                            (1U 
                                                             & (((- (IData)(
                                                                            (1U 
                                                                             & ((IData)(vlTOPp->PSomLH) 
                                                                                | (vlTOPp->PSmWu0 
                                                                                >> 8U))))) 
                                                                 >> 1U) 
                                                                & (vlTOPp->PSmWu0 
                                                                   >> 0x19U))))) 
                                                 & ((0xf8000U 
                                                     & (vlTOPp->PSTuB4
                                                        [2U] 
                                                        << 0xfU)) 
                                                    | ((0x7c00U 
                                                        & (vlTOPp->PSTuB4
                                                           [2U] 
                                                           << 0xaU)) 
                                                       | ((0x3e0U 
                                                           & (vlTOPp->PSTuB4
                                                              [0U] 
                                                              << 5U)) 
                                                          | (0x1fU 
                                                             & vlTOPp->PSTuB4
                                                             [0U])))))) 
                      | ((- (IData)((1U & (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSomLH) 
                                                           | (vlTOPp->PSmWu0 
                                                              >> 8U))))) 
                                            >> 2U) 
                                           & (vlTOPp->PSmWu0 
                                              >> 0x18U))))) 
                         & ((0xf8000U & (vlTOPp->PSTuB4
                                         [0U] << 0xfU)) 
                            | ((0x7c00U & (vlTOPp->PSTuB4
                                           [0U] << 0xaU)) 
                               | ((0x3e0U & (vlTOPp->PSTuB4
                                             [0U] << 5U)) 
                                  | (0x1fU & vlTOPp->PSTuB4
                                     [0U]))))));
    vlTOPp->PSs8gO = ((0xeU & (IData)(vlTOPp->PSs8gO)) 
                      | ((((7U == (7U & (~ (vlTOPp->PSe5cm
                                            [0U] >> 5U)))) 
                           & ((vlTOPp->PSmWu0 >> 0x18U) 
                              | (~ (vlTOPp->PSe5cm[0U] 
                                    >> 4U)))) & ((~ 
                                                  (vlTOPp->PSmWu0 
                                                   >> 0x1aU)) 
                                                 | (~ 
                                                    (vlTOPp->PSe5cm
                                                     [0U] 
                                                     >> 3U)))) 
                         | (((7U == (7U & (vlTOPp->PSe5cm
                                           [0U] >> 5U))) 
                             & ((vlTOPp->PSmWu0 >> 0x18U) 
                                | (vlTOPp->PSe5cm[0U] 
                                   >> 4U))) & ((~ (vlTOPp->PSmWu0 
                                                   >> 0x1aU)) 
                                               | (vlTOPp->PSe5cm
                                                  [0U] 
                                                  >> 3U)))));
    vlTOPp->PSs8gO = ((0xdU & (IData)(vlTOPp->PSs8gO)) 
                      | (((0x1fU == (0x1fU & (~ (vlTOPp->PSe5cm
                                                 [1U] 
                                                 >> 3U)))) 
                          | (0x1fU == (0x1fU & (vlTOPp->PSe5cm
                                                [1U] 
                                                >> 3U)))) 
                         << 1U));
    vlTOPp->PSs8gO = ((0xbU & (IData)(vlTOPp->PSs8gO)) 
                      | ((((0xfU == (0xfU & (~ (vlTOPp->PSe5cm
                                                [2U] 
                                                >> 4U)))) 
                           & ((vlTOPp->PSmWu0 >> 0x19U) 
                              | (~ (vlTOPp->PSe5cm[2U] 
                                    >> 3U)))) | ((0xfU 
                                                  == 
                                                  (0xfU 
                                                   & (vlTOPp->PSe5cm
                                                      [2U] 
                                                      >> 4U))) 
                                                 & ((vlTOPp->PSmWu0 
                                                     >> 0x19U) 
                                                    | (vlTOPp->PSe5cm
                                                       [2U] 
                                                       >> 3U)))) 
                         << 2U));
    vlTOPp->PSs8gO = ((7U & (IData)(vlTOPp->PSs8gO)) 
                      | (((0x1fU == (0x1fU & (~ (vlTOPp->PSe5cm
                                                 [3U] 
                                                 >> 3U)))) 
                          | (0x1fU == (0x1fU & (vlTOPp->PSe5cm
                                                [3U] 
                                                >> 3U)))) 
                         << 3U));
    vlTOPp->PSqTq3 = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x1aU)))) 
                                & (IData)(vlTOPp->PSs8gO)) 
                               | ((0xcU & ((- (IData)(
                                                      (1U 
                                                       & ((vlTOPp->PSmWu0 
                                                           >> 0x19U) 
                                                          & ((IData)(vlTOPp->PSs8gO) 
                                                             >> 2U))))) 
                                           << 2U)) 
                                  | (3U & (- (IData)(
                                                     (1U 
                                                      & ((vlTOPp->PSmWu0 
                                                          >> 0x19U) 
                                                         & (IData)(vlTOPp->PSs8gO)))))))) 
                              | (- (IData)((1U & ((vlTOPp->PSmWu0 
                                                   >> 0x18U) 
                                                  & (IData)(vlTOPp->PSs8gO)))))));
    vlTOPp->PSQtex = ((((- (IData)((IData)(vlTOPp->PSYIIf))) 
                        & ((8U & (vlTOPp->PSe5cm[3U] 
                                  >> 4U)) | ((4U & 
                                              (vlTOPp->PSe5cm
                                               [2U] 
                                               >> 5U)) 
                                             | ((2U 
                                                 & (vlTOPp->PSe5cm
                                                    [1U] 
                                                    >> 6U)) 
                                                | (1U 
                                                   & (vlTOPp->PSe5cm
                                                      [0U] 
                                                      >> 7U)))))) 
                       | ((- (IData)((1U & (((- (IData)((IData)(vlTOPp->PSBrBp))) 
                                             >> 1U) 
                                            & (vlTOPp->PSmWu0 
                                               >> 0x19U))))) 
                          & ((8U & (vlTOPp->PSe5cm[2U] 
                                    >> 4U)) | ((4U 
                                                & (vlTOPp->PSe5cm
                                                   [2U] 
                                                   >> 5U)) 
                                               | ((2U 
                                                   & (vlTOPp->PSe5cm
                                                      [0U] 
                                                      >> 6U)) 
                                                  | (1U 
                                                     & (vlTOPp->PSe5cm
                                                        [0U] 
                                                        >> 7U))))))) 
                      | ((- (IData)((IData)(vlTOPp->PSt13v))) 
                         & ((8U & (vlTOPp->PSe5cm[0U] 
                                   >> 4U)) | ((4U & 
                                               (vlTOPp->PSe5cm
                                                [0U] 
                                                >> 5U)) 
                                              | ((2U 
                                                  & (vlTOPp->PSe5cm
                                                     [0U] 
                                                     >> 6U)) 
                                                 | (1U 
                                                    & (vlTOPp->PSe5cm
                                                       [0U] 
                                                       >> 7U)))))));
    vlTOPp->PSO0Aw = ((((- (IData)((1U & (((IData)(vlTOPp->PSBrBp) 
                                           | (vlTOPp->PSmWu0 
                                              >> 8U)) 
                                          & (vlTOPp->PSmWu0 
                                             >> 0x1aU))))) 
                        & ((0xf8000U & (vlTOPp->PSe5cm
                                        [3U] << 0xfU)) 
                           | ((0x7c00U & (vlTOPp->PSe5cm
                                          [2U] << 0xaU)) 
                              | ((0x3e0U & (vlTOPp->PSe5cm
                                            [1U] << 5U)) 
                                 | (0x1fU & vlTOPp->PSe5cm
                                    [0U]))))) | ((- (IData)(
                                                            (1U 
                                                             & (((- (IData)(
                                                                            (1U 
                                                                             & ((IData)(vlTOPp->PSBrBp) 
                                                                                | (vlTOPp->PSmWu0 
                                                                                >> 8U))))) 
                                                                 >> 1U) 
                                                                & (vlTOPp->PSmWu0 
                                                                   >> 0x19U))))) 
                                                 & ((0xf8000U 
                                                     & (vlTOPp->PSe5cm
                                                        [2U] 
                                                        << 0xfU)) 
                                                    | ((0x7c00U 
                                                        & (vlTOPp->PSe5cm
                                                           [2U] 
                                                           << 0xaU)) 
                                                       | ((0x3e0U 
                                                           & (vlTOPp->PSe5cm
                                                              [0U] 
                                                              << 5U)) 
                                                          | (0x1fU 
                                                             & vlTOPp->PSe5cm
                                                             [0U])))))) 
                      | ((- (IData)((1U & (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSBrBp) 
                                                           | (vlTOPp->PSmWu0 
                                                              >> 8U))))) 
                                            >> 2U) 
                                           & (vlTOPp->PSmWu0 
                                              >> 0x18U))))) 
                         & ((0xf8000U & (vlTOPp->PSe5cm
                                         [0U] << 0xfU)) 
                            | ((0x7c00U & (vlTOPp->PSe5cm
                                           [0U] << 0xaU)) 
                               | ((0x3e0U & (vlTOPp->PSe5cm
                                             [0U] << 5U)) 
                                  | (0x1fU & vlTOPp->PSe5cm
                                     [0U]))))));
    vlTOPp->PS0TcR = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0xfU 
                                              == (IData)(vlTOPp->PSfYNR))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (3U 
                                                          == 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSfYNR) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (3U 
                                                         == 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSfYNR))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSfYNR))));
    vlTOPp->PS5sEU = ((0xeU & (IData)(vlTOPp->PS5sEU)) 
                      | (1U & (((1U & (IData)(vlTOPp->PSdioD)) 
                                == (1U & (IData)(vlTOPp->PSMhqT)))
                                ? (IData)(vlTOPp->PSPvgg)
                                : ((0x8000000U & vlTOPp->PSmWu0)
                                    ? (vlTOPp->PSxzI1 
                                       >> 7U) : (IData)(vlTOPp->PSMhqT)))));
    vlTOPp->PS5sEU = ((0xdU & (IData)(vlTOPp->PS5sEU)) 
                      | (2U & ((((1U & ((IData)(vlTOPp->PSdioD) 
                                        >> 1U)) == 
                                 (1U & ((IData)(vlTOPp->PSMhqT) 
                                        >> 1U))) ? 
                                ((IData)(vlTOPp->PSPvgg) 
                                 >> 1U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSxzI1 
                                               >> 0xfU)
                                            : ((IData)(vlTOPp->PSMhqT) 
                                               >> 1U))) 
                               << 1U)));
    vlTOPp->PS5sEU = ((0xbU & (IData)(vlTOPp->PS5sEU)) 
                      | (4U & ((((1U & ((IData)(vlTOPp->PSdioD) 
                                        >> 2U)) == 
                                 (1U & ((IData)(vlTOPp->PSMhqT) 
                                        >> 2U))) ? 
                                ((IData)(vlTOPp->PSPvgg) 
                                 >> 2U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSxzI1 
                                               >> 0x17U)
                                            : ((IData)(vlTOPp->PSMhqT) 
                                               >> 2U))) 
                               << 2U)));
    vlTOPp->PS5sEU = ((7U & (IData)(vlTOPp->PS5sEU)) 
                      | (8U & ((((1U & ((IData)(vlTOPp->PSdioD) 
                                        >> 3U)) == 
                                 (1U & ((IData)(vlTOPp->PSMhqT) 
                                        >> 3U))) ? 
                                ((IData)(vlTOPp->PSPvgg) 
                                 >> 3U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSxzI1 
                                               >> 0x1fU)
                                            : ((IData)(vlTOPp->PSMhqT) 
                                               >> 3U))) 
                               << 3U)));
    vlTOPp->PSxuSd = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0xfU 
                                              == (IData)(vlTOPp->PSTHQo))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (3U 
                                                          == 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSTHQo) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (3U 
                                                         == 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSTHQo))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSTHQo))));
    vlTOPp->PSIhfB = ((0xeU & (IData)(vlTOPp->PSIhfB)) 
                      | (1U & (((1U & (IData)(vlTOPp->PSijDA)) 
                                == (1U & (IData)(vlTOPp->PSvq3S)))
                                ? (IData)(vlTOPp->PSlYJK)
                                : ((0x8000000U & vlTOPp->PSmWu0)
                                    ? (vlTOPp->PSeAZv 
                                       >> 7U) : (IData)(vlTOPp->PSvq3S)))));
    vlTOPp->PSIhfB = ((0xdU & (IData)(vlTOPp->PSIhfB)) 
                      | (2U & ((((1U & ((IData)(vlTOPp->PSijDA) 
                                        >> 1U)) == 
                                 (1U & ((IData)(vlTOPp->PSvq3S) 
                                        >> 1U))) ? 
                                ((IData)(vlTOPp->PSlYJK) 
                                 >> 1U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSeAZv 
                                               >> 0xfU)
                                            : ((IData)(vlTOPp->PSvq3S) 
                                               >> 1U))) 
                               << 1U)));
    vlTOPp->PSIhfB = ((0xbU & (IData)(vlTOPp->PSIhfB)) 
                      | (4U & ((((1U & ((IData)(vlTOPp->PSijDA) 
                                        >> 2U)) == 
                                 (1U & ((IData)(vlTOPp->PSvq3S) 
                                        >> 2U))) ? 
                                ((IData)(vlTOPp->PSlYJK) 
                                 >> 2U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSeAZv 
                                               >> 0x17U)
                                            : ((IData)(vlTOPp->PSvq3S) 
                                               >> 2U))) 
                               << 2U)));
    vlTOPp->PSIhfB = ((7U & (IData)(vlTOPp->PSIhfB)) 
                      | (8U & ((((1U & ((IData)(vlTOPp->PSijDA) 
                                        >> 3U)) == 
                                 (1U & ((IData)(vlTOPp->PSvq3S) 
                                        >> 3U))) ? 
                                ((IData)(vlTOPp->PSlYJK) 
                                 >> 3U) : ((0x8000000U 
                                            & vlTOPp->PSmWu0)
                                            ? (vlTOPp->PSeAZv 
                                               >> 0x1fU)
                                            : ((IData)(vlTOPp->PSvq3S) 
                                               >> 3U))) 
                               << 3U)));
    vlTOPp->PSevQW = (((- (IData)((1U & ((vlTOPp->PSmWu0 
                                          >> 9U) & 
                                         (vlTOPp->PSmWu0 
                                          >> 0x1bU))))) 
                       & (IData)(vlTOPp->PSIkY9)) & (IData)(vlTOPp->PS6rt8));
    vlTOPp->PS73wa = ((2U & ((0x1feU & ((vlTOPp->PSmWu0 
                                         >> 0x17U) 
                                        & (vlTOPp->PSQ3Lq 
                                           >> 2U))) 
                             | (0xffffeU & (((0x7eU 
                                              & ((vlTOPp->PSmWu0 
                                                  >> 7U) 
                                                 & (vlTOPp->PSmWu0 
                                                    >> 0x19U))) 
                                             | (0xfeU 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x18U))) 
                                            & (vlTOPp->PSQ3Lq 
                                               >> 0xcU))))) 
                      | (1U & ((((vlTOPp->PSmWu0 >> 8U) 
                                 | (vlTOPp->PSmWu0 
                                    >> 0x18U)) | (vlTOPp->PSmWu0 
                                                  >> 0x19U)) 
                               & (vlTOPp->PSQ3Lq >> 3U))));
    vlTOPp->PS1ebX = (1U & (((vlTOPp->PSmWu0 >> 8U) 
                             | (vlTOPp->PSmWu0 >> 0x18U)) 
                            & (vlTOPp->PSQ3Lq >> 4U)));
    vlTOPp->PSbQ6j = ((2U & (IData)(vlTOPp->PSbQ6j)) 
                      | (1U & ((~ (IData)(vlTOPp->PSGVKP)) 
                               | (~ (vlTOPp->PSQ3Lq 
                                     >> 4U)))));
    vlTOPp->PSbQ6j = ((1U & (IData)(vlTOPp->PSbQ6j)) 
                      | (2U & (((~ (IData)(vlTOPp->PSGVKP)) 
                                << 1U) | (0x1ffffffeU 
                                          & (vlTOPp->PSQ3Lq 
                                             >> 3U)))));
    vlTOPp->PStJuZ = ((0xeU & (IData)(vlTOPp->PStJuZ)) 
                      | (1U & ((IData)(vlTOPp->PSTM3P) 
                               | (~ (vlTOPp->PSQ3Lq 
                                     >> 3U)))));
    vlTOPp->PStJuZ = ((0xdU & (IData)(vlTOPp->PStJuZ)) 
                      | (2U & (((IData)(vlTOPp->PSTM3P) 
                                << 1U) | (0x3ffffffeU 
                                          & (vlTOPp->PSQ3Lq 
                                             >> 2U)))));
    vlTOPp->PStJuZ = ((0xbU & (IData)(vlTOPp->PStJuZ)) 
                      | (4U & (((IData)(vlTOPp->PSTM3P) 
                                | (~ (vlTOPp->PSQ3Lq 
                                      >> 0xdU))) << 2U)));
    vlTOPp->PStJuZ = ((7U & (IData)(vlTOPp->PStJuZ)) 
                      | (8U & (((IData)(vlTOPp->PSTM3P) 
                                << 3U) | (0x3ffff8U 
                                          & (vlTOPp->PSQ3Lq 
                                             >> 0xaU)))));
    vlTOPp->PSvau0 = ((0xfcU & (IData)(vlTOPp->PSvau0)) 
                      | ((1U & vlTOPp->PSQ3Lq) ? 2U
                          : 3U));
    vlTOPp->PSvau0 = ((0xf3U & (IData)(vlTOPp->PSvau0)) 
                      | (((0x20U & vlTOPp->PSQ3Lq) ? 2U
                           : 3U) << 2U));
    vlTOPp->PSvau0 = ((0xcfU & (IData)(vlTOPp->PSvau0)) 
                      | (((0x400U & vlTOPp->PSQ3Lq)
                           ? 2U : 3U) << 4U));
    vlTOPp->PSvau0 = ((0x3fU & (IData)(vlTOPp->PSvau0)) 
                      | (((0x8000U & vlTOPp->PSQ3Lq)
                           ? 2U : 3U) << 6U));
    vlTOPp->PSCfXw = (((- (IData)((1U & ((vlTOPp->PSmWu0 
                                          >> 9U) & 
                                         (vlTOPp->PSmWu0 
                                          >> 0x1bU))))) 
                       & (IData)(vlTOPp->PSHO4j)) & (IData)(vlTOPp->PSQtex));
    vlTOPp->PSS0Km = ((2U & ((0x1feU & ((vlTOPp->PSmWu0 
                                         >> 0x17U) 
                                        & (vlTOPp->PSO0Aw 
                                           >> 2U))) 
                             | (0xffffeU & (((0x7eU 
                                              & ((vlTOPp->PSmWu0 
                                                  >> 7U) 
                                                 & (vlTOPp->PSmWu0 
                                                    >> 0x19U))) 
                                             | (0xfeU 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x18U))) 
                                            & (vlTOPp->PSO0Aw 
                                               >> 0xcU))))) 
                      | (1U & ((((vlTOPp->PSmWu0 >> 8U) 
                                 | (vlTOPp->PSmWu0 
                                    >> 0x18U)) | (vlTOPp->PSmWu0 
                                                  >> 0x19U)) 
                               & (vlTOPp->PSO0Aw >> 3U))));
    vlTOPp->PSAHHy = (1U & (((vlTOPp->PSmWu0 >> 8U) 
                             | (vlTOPp->PSmWu0 >> 0x18U)) 
                            & (vlTOPp->PSO0Aw >> 4U)));
    vlTOPp->PSAVyY = ((2U & (IData)(vlTOPp->PSAVyY)) 
                      | (1U & ((~ (IData)(vlTOPp->PSt13v)) 
                               | (~ (vlTOPp->PSO0Aw 
                                     >> 4U)))));
    vlTOPp->PSAVyY = ((1U & (IData)(vlTOPp->PSAVyY)) 
                      | (2U & (((~ (IData)(vlTOPp->PSt13v)) 
                                << 1U) | (0x1ffffffeU 
                                          & (vlTOPp->PSO0Aw 
                                             >> 3U)))));
    vlTOPp->PSAELX = ((0xeU & (IData)(vlTOPp->PSAELX)) 
                      | (1U & ((IData)(vlTOPp->PSYIIf) 
                               | (~ (vlTOPp->PSO0Aw 
                                     >> 3U)))));
    vlTOPp->PSAELX = ((0xdU & (IData)(vlTOPp->PSAELX)) 
                      | (2U & (((IData)(vlTOPp->PSYIIf) 
                                << 1U) | (0x3ffffffeU 
                                          & (vlTOPp->PSO0Aw 
                                             >> 2U)))));
    vlTOPp->PSAELX = ((0xbU & (IData)(vlTOPp->PSAELX)) 
                      | (4U & (((IData)(vlTOPp->PSYIIf) 
                                | (~ (vlTOPp->PSO0Aw 
                                      >> 0xdU))) << 2U)));
    vlTOPp->PSAELX = ((7U & (IData)(vlTOPp->PSAELX)) 
                      | (8U & (((IData)(vlTOPp->PSYIIf) 
                                << 3U) | (0x3ffff8U 
                                          & (vlTOPp->PSO0Aw 
                                             >> 0xaU)))));
    vlTOPp->PSa9dY = ((0xfcU & (IData)(vlTOPp->PSa9dY)) 
                      | ((1U & vlTOPp->PSO0Aw) ? 2U
                          : 3U));
    vlTOPp->PSa9dY = ((0xf3U & (IData)(vlTOPp->PSa9dY)) 
                      | (((0x20U & vlTOPp->PSO0Aw) ? 2U
                           : 3U) << 2U));
    vlTOPp->PSa9dY = ((0xcfU & (IData)(vlTOPp->PSa9dY)) 
                      | (((0x400U & vlTOPp->PSO0Aw)
                           ? 2U : 3U) << 4U));
    vlTOPp->PSa9dY = ((0x3fU & (IData)(vlTOPp->PSa9dY)) 
                      | (((0x8000U & vlTOPp->PSO0Aw)
                           ? 2U : 3U) << 6U));
    vlTOPp->PSHeAx = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((1U & 
                                              ((IData)(vlTOPp->PS5sEU) 
                                               >> 3U))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PS5sEU) 
                                                             >> 3U)))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PS5sEU) 
                                                            >> 1U)))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PS5sEU))));
    vlTOPp->PSv3Db = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((1U & 
                                              ((IData)(vlTOPp->PSIhfB) 
                                               >> 3U))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PSIhfB) 
                                                             >> 3U)))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSIhfB) 
                                                            >> 1U)))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSIhfB))));
    vlTOPp->PSraBk = (((- (IData)(((IData)(vlTOPp->PSWsuZ) 
                                   & (~ (IData)(vlTOPp->PS1ebX))))) 
                       & (IData)((vlTOPp->PSam4P >> 0x20U))) 
                      | ((- (IData)(((IData)(vlTOPp->PSWsuZ) 
                                     & (IData)(vlTOPp->PS1ebX)))) 
                         & ((0xffff0000U & ((IData)(
                                                    (vlTOPp->PSam4P 
                                                     >> 0x20U)) 
                                            << 0x10U)) 
                            | (0xffffU & (IData)((vlTOPp->PSam4P 
                                                  >> 0x30U))))));
    vlTOPp->PSHTo2 = ((0xfff0U & (IData)(vlTOPp->PSHTo2)) 
                      | ((2U & vlTOPp->PSQ3Lq) ? (0xcU 
                                                  & ((IData)(vlTOPp->PSvau0) 
                                                     << 2U))
                          : (0xcU | (3U & (IData)(vlTOPp->PSvau0)))));
    vlTOPp->PSHTo2 = ((0xff0fU & (IData)(vlTOPp->PSHTo2)) 
                      | (((0x40U & vlTOPp->PSQ3Lq) ? 
                          (0xcU & (IData)(vlTOPp->PSvau0))
                           : (0xcU | (3U & ((IData)(vlTOPp->PSvau0) 
                                            >> 2U)))) 
                         << 4U));
    vlTOPp->PSHTo2 = ((0xf0ffU & (IData)(vlTOPp->PSHTo2)) 
                      | (((0x800U & vlTOPp->PSQ3Lq)
                           ? (0xcU & ((IData)(vlTOPp->PSvau0) 
                                      >> 2U)) : (0xcU 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PSvau0) 
                                                       >> 4U)))) 
                         << 8U));
    vlTOPp->PSHTo2 = ((0xfffU & (IData)(vlTOPp->PSHTo2)) 
                      | (((0x10000U & vlTOPp->PSQ3Lq)
                           ? (0xcU & ((IData)(vlTOPp->PSvau0) 
                                      >> 4U)) : (0xcU 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PSvau0) 
                                                       >> 6U)))) 
                         << 0xcU));
    vlTOPp->PSmRMi = (((- (IData)(((IData)(vlTOPp->PSP2bt) 
                                   & (~ (IData)(vlTOPp->PSAHHy))))) 
                       & (IData)(vlTOPp->PSam4P)) | 
                      ((- (IData)(((IData)(vlTOPp->PSP2bt) 
                                   & (IData)(vlTOPp->PSAHHy)))) 
                       & ((0xffff0000U & ((IData)(vlTOPp->PSam4P) 
                                          << 0x10U)) 
                          | (0xffffU & (IData)((vlTOPp->PSam4P 
                                                >> 0x10U))))));
    vlTOPp->PSHlDb = ((0xfff0U & (IData)(vlTOPp->PSHlDb)) 
                      | ((2U & vlTOPp->PSO0Aw) ? (0xcU 
                                                  & ((IData)(vlTOPp->PSa9dY) 
                                                     << 2U))
                          : (0xcU | (3U & (IData)(vlTOPp->PSa9dY)))));
    vlTOPp->PSHlDb = ((0xff0fU & (IData)(vlTOPp->PSHlDb)) 
                      | (((0x40U & vlTOPp->PSO0Aw) ? 
                          (0xcU & (IData)(vlTOPp->PSa9dY))
                           : (0xcU | (3U & ((IData)(vlTOPp->PSa9dY) 
                                            >> 2U)))) 
                         << 4U));
    vlTOPp->PSHlDb = ((0xf0ffU & (IData)(vlTOPp->PSHlDb)) 
                      | (((0x800U & vlTOPp->PSO0Aw)
                           ? (0xcU & ((IData)(vlTOPp->PSa9dY) 
                                      >> 2U)) : (0xcU 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PSa9dY) 
                                                       >> 4U)))) 
                         << 8U));
    vlTOPp->PSHlDb = ((0xfffU & (IData)(vlTOPp->PSHlDb)) 
                      | (((0x10000U & vlTOPp->PSO0Aw)
                           ? (0xcU & ((IData)(vlTOPp->PSa9dY) 
                                      >> 4U)) : (0xcU 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PSa9dY) 
                                                       >> 6U)))) 
                         << 0xcU));
    vlTOPp->PSIFUK = (0xfU & (((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x13U)))) 
                                 & (IData)(vlTOPp->PS0TcR)) 
                                | ((- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0x11U)))) 
                                   & (IData)(vlTOPp->PSHeAx))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x12U)))) 
                                  & (~ (IData)(vlTOPp->PS0TcR)))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x10U)))) 
                                 & (~ (IData)(vlTOPp->PSHeAx)))));
    vlTOPp->PStRHg = (0xfU & (((IData)(vlTOPp->PSHeAx) 
                               & (- (IData)((1U & (
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x14U) 
                                                   | (vlTOPp->PSmWu0 
                                                      >> 0xfU)))))) 
                              | ((~ (IData)(vlTOPp->PSHeAx)) 
                                 & (- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0xeU)))))));
    vlTOPp->PSdWct = (0xfU & (((~ (IData)(vlTOPp->PSHeAx)) 
                               & (- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0xfU))))) 
                              | ((IData)(vlTOPp->PSHeAx) 
                                 & (- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0xeU)))))));
    vlTOPp->PSeiNI = (0xfU & ((~ (IData)(vlTOPp->PSHeAx)) 
                              & (- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x14U))))));
    vlTOPp->PStlE0 = (0xfU & (((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x13U)))) 
                                 & (IData)(vlTOPp->PSxuSd)) 
                                | ((- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0x11U)))) 
                                   & (IData)(vlTOPp->PSv3Db))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x12U)))) 
                                  & (~ (IData)(vlTOPp->PSxuSd)))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x10U)))) 
                                 & (~ (IData)(vlTOPp->PSv3Db)))));
    vlTOPp->PSXaNr = (0xfU & (((IData)(vlTOPp->PSv3Db) 
                               & (- (IData)((1U & (
                                                   (vlTOPp->PSmWu0 
                                                    >> 0x14U) 
                                                   | (vlTOPp->PSmWu0 
                                                      >> 0xfU)))))) 
                              | ((~ (IData)(vlTOPp->PSv3Db)) 
                                 & (- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0xeU)))))));
    vlTOPp->PSaPTA = (0xfU & (((~ (IData)(vlTOPp->PSv3Db)) 
                               & (- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0xfU))))) 
                              | ((IData)(vlTOPp->PSv3Db) 
                                 & (- (IData)((1U & 
                                               (vlTOPp->PSmWu0 
                                                >> 0xeU)))))));
    vlTOPp->PSRmAC = (0xfU & ((~ (IData)(vlTOPp->PSv3Db)) 
                              & (- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x14U))))));
    vlTOPp->PS3vjn = ((0x1000000U & vlTOPp->PSmWu0)
                       ? ((0xff00U & vlTOPp->PSraBk) 
                          | (0xffU & (vlTOPp->PSraBk 
                                      >> 0x18U))) : 
                      ((0xff00U & (vlTOPp->PSraBk >> 0x10U)) 
                       | (0xffU & (vlTOPp->PSraBk >> 8U))));
    vlTOPp->PSnfsO = ((0xffffff00U & vlTOPp->PSnfsO) 
                      | ((4U & vlTOPp->PSQ3Lq) ? (0xf0U 
                                                  & ((IData)(vlTOPp->PSHTo2) 
                                                     << 4U))
                          : (0xf0U | (0xfU & (IData)(vlTOPp->PSHTo2)))));
    vlTOPp->PSnfsO = ((0xffff00ffU & vlTOPp->PSnfsO) 
                      | (((0x80U & vlTOPp->PSQ3Lq) ? 
                          (0xf0U & (IData)(vlTOPp->PSHTo2))
                           : (0xf0U | (0xfU & ((IData)(vlTOPp->PSHTo2) 
                                               >> 4U)))) 
                         << 8U));
    vlTOPp->PSnfsO = ((0xff00ffffU & vlTOPp->PSnfsO) 
                      | (((0x1000U & vlTOPp->PSQ3Lq)
                           ? (0xf0U & ((IData)(vlTOPp->PSHTo2) 
                                       >> 4U)) : (0xf0U 
                                                  | (0xfU 
                                                     & ((IData)(vlTOPp->PSHTo2) 
                                                        >> 8U)))) 
                         << 0x10U));
    vlTOPp->PSnfsO = ((0xffffffU & vlTOPp->PSnfsO) 
                      | (((0x20000U & vlTOPp->PSQ3Lq)
                           ? (0xf0U & ((IData)(vlTOPp->PSHTo2) 
                                       >> 8U)) : (0xf0U 
                                                  | (0xfU 
                                                     & ((IData)(vlTOPp->PSHTo2) 
                                                        >> 0xcU)))) 
                         << 0x18U));
    vlTOPp->PSWw84 = ((0x1000000U & vlTOPp->PSmWu0)
                       ? ((0xff00U & vlTOPp->PSmRMi) 
                          | (0xffU & (vlTOPp->PSmRMi 
                                      >> 0x18U))) : 
                      ((0xff00U & (vlTOPp->PSmRMi >> 0x10U)) 
                       | (0xffU & (vlTOPp->PSmRMi >> 8U))));
    vlTOPp->PSq7BZ = ((0xffffff00U & vlTOPp->PSq7BZ) 
                      | ((4U & vlTOPp->PSO0Aw) ? (0xf0U 
                                                  & ((IData)(vlTOPp->PSHlDb) 
                                                     << 4U))
                          : (0xf0U | (0xfU & (IData)(vlTOPp->PSHlDb)))));
    vlTOPp->PSq7BZ = ((0xffff00ffU & vlTOPp->PSq7BZ) 
                      | (((0x80U & vlTOPp->PSO0Aw) ? 
                          (0xf0U & (IData)(vlTOPp->PSHlDb))
                           : (0xf0U | (0xfU & ((IData)(vlTOPp->PSHlDb) 
                                               >> 4U)))) 
                         << 8U));
    vlTOPp->PSq7BZ = ((0xff00ffffU & vlTOPp->PSq7BZ) 
                      | (((0x1000U & vlTOPp->PSO0Aw)
                           ? (0xf0U & ((IData)(vlTOPp->PSHlDb) 
                                       >> 4U)) : (0xf0U 
                                                  | (0xfU 
                                                     & ((IData)(vlTOPp->PSHlDb) 
                                                        >> 8U)))) 
                         << 0x10U));
    vlTOPp->PSq7BZ = ((0xffffffU & vlTOPp->PSq7BZ) 
                      | (((0x20000U & vlTOPp->PSO0Aw)
                           ? (0xf0U & ((IData)(vlTOPp->PSHlDb) 
                                       >> 8U)) : (0xf0U 
                                                  | (0xfU 
                                                     & ((IData)(vlTOPp->PSHlDb) 
                                                        >> 0xcU)))) 
                         << 0x18U));
    vlTOPp->PSMLjC = ((0xffffff00U & vlTOPp->PSMLjC) 
                      | (0xffU & (- (IData)((1U & (IData)(vlTOPp->PSIFUK))))));
    vlTOPp->PSMLjC = ((0xffff00ffU & vlTOPp->PSMLjC) 
                      | (0xff00U & ((- (IData)((1U 
                                                & ((IData)(vlTOPp->PSIFUK) 
                                                   >> 1U)))) 
                                    << 8U)));
    vlTOPp->PSMLjC = ((0xff00ffffU & vlTOPp->PSMLjC) 
                      | (0xff0000U & ((- (IData)((1U 
                                                  & ((IData)(vlTOPp->PSIFUK) 
                                                     >> 2U)))) 
                                      << 0x10U)));
    vlTOPp->PSMLjC = ((0xffffffU & vlTOPp->PSMLjC) 
                      | (0xff000000U & ((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PSIFUK) 
                                                       >> 3U)))) 
                                        << 0x18U)));
    vlTOPp->PS1syh = ((0xffffff00U & vlTOPp->PS1syh) 
                      | (0xffU & ((((- (IData)((1U 
                                                & (IData)(vlTOPp->PStRHg)))) 
                                    & (IData)((vlTOPp->PSam4P 
                                               >> 0x20U))) 
                                   | ((- (IData)((1U 
                                                  & (IData)(vlTOPp->PSeiNI)))) 
                                      & vlTOPp->PSUAsy)) 
                                  | ((- (IData)((1U 
                                                 & (IData)(vlTOPp->PSdWct)))) 
                                     & (IData)((vlTOPp->PSWUee 
                                                >> 0x20U))))));
    vlTOPp->PS1syh = ((0xffff00ffU & vlTOPp->PS1syh) 
                      | (0xff00U & (((((- (IData)((1U 
                                                   & ((IData)(vlTOPp->PStRHg) 
                                                      >> 1U)))) 
                                       & (IData)((vlTOPp->PSam4P 
                                                  >> 0x28U))) 
                                      << 8U) | (0xffffff00U 
                                                & (((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlTOPp->PSeiNI) 
                                                                   >> 1U)))) 
                                                    << 8U) 
                                                   & vlTOPp->PSUAsy))) 
                                    | (((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PSdWct) 
                                                       >> 1U)))) 
                                        & (IData)((vlTOPp->PSWUee 
                                                   >> 0x28U))) 
                                       << 8U))));
    vlTOPp->PS1syh = ((0xff00ffffU & vlTOPp->PS1syh) 
                      | (0xff0000U & (((((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PStRHg) 
                                                        >> 2U)))) 
                                         & (IData)(
                                                   (vlTOPp->PSam4P 
                                                    >> 0x30U))) 
                                        << 0x10U) | 
                                       (0xffff0000U 
                                        & (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSeiNI) 
                                                           >> 2U)))) 
                                            << 0x10U) 
                                           & vlTOPp->PSUAsy))) 
                                      | (((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSdWct) 
                                                         >> 2U)))) 
                                          & (IData)(
                                                    (vlTOPp->PSWUee 
                                                     >> 0x30U))) 
                                         << 0x10U))));
    vlTOPp->PS1syh = ((0xffffffU & vlTOPp->PS1syh) 
                      | (0xff000000U & (((((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PStRHg) 
                                                          >> 3U)))) 
                                           & (IData)(
                                                     (vlTOPp->PSam4P 
                                                      >> 0x38U))) 
                                          << 0x18U) 
                                         | (0xff000000U 
                                            & (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlTOPp->PSeiNI) 
                                                               >> 3U)))) 
                                                << 0x18U) 
                                               & vlTOPp->PSUAsy))) 
                                        | (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSdWct) 
                                                           >> 3U)))) 
                                            & (IData)(
                                                      (vlTOPp->PSWUee 
                                                       >> 0x38U))) 
                                           << 0x18U))));
    vlTOPp->PSTy0B = ((0xffffff00U & vlTOPp->PSTy0B) 
                      | (0xffU & (- (IData)((1U & (IData)(vlTOPp->PStlE0))))));
    vlTOPp->PSTy0B = ((0xffff00ffU & vlTOPp->PSTy0B) 
                      | (0xff00U & ((- (IData)((1U 
                                                & ((IData)(vlTOPp->PStlE0) 
                                                   >> 1U)))) 
                                    << 8U)));
    vlTOPp->PSTy0B = ((0xff00ffffU & vlTOPp->PSTy0B) 
                      | (0xff0000U & ((- (IData)((1U 
                                                  & ((IData)(vlTOPp->PStlE0) 
                                                     >> 2U)))) 
                                      << 0x10U)));
    vlTOPp->PSTy0B = ((0xffffffU & vlTOPp->PSTy0B) 
                      | (0xff000000U & ((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PStlE0) 
                                                       >> 3U)))) 
                                        << 0x18U)));
    vlTOPp->PSlNBp = ((0xffffff00U & vlTOPp->PSlNBp) 
                      | (0xffU & ((((- (IData)((1U 
                                                & (IData)(vlTOPp->PSXaNr)))) 
                                    & (IData)(vlTOPp->PSam4P)) 
                                   | ((- (IData)((1U 
                                                  & (IData)(vlTOPp->PSRmAC)))) 
                                      & vlTOPp->PSxWI1)) 
                                  | ((- (IData)((1U 
                                                 & (IData)(vlTOPp->PSaPTA)))) 
                                     & (IData)(vlTOPp->PSWUee)))));
    vlTOPp->PSlNBp = ((0xffff00ffU & vlTOPp->PSlNBp) 
                      | (0xff00U & (((((- (IData)((1U 
                                                   & ((IData)(vlTOPp->PSXaNr) 
                                                      >> 1U)))) 
                                       & (IData)((vlTOPp->PSam4P 
                                                  >> 8U))) 
                                      << 8U) | (0xffffff00U 
                                                & (((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlTOPp->PSRmAC) 
                                                                   >> 1U)))) 
                                                    << 8U) 
                                                   & vlTOPp->PSxWI1))) 
                                    | (((- (IData)(
                                                   (1U 
                                                    & ((IData)(vlTOPp->PSaPTA) 
                                                       >> 1U)))) 
                                        & (IData)((vlTOPp->PSWUee 
                                                   >> 8U))) 
                                       << 8U))));
    vlTOPp->PSlNBp = ((0xff00ffffU & vlTOPp->PSlNBp) 
                      | (0xff0000U & (((((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSXaNr) 
                                                        >> 2U)))) 
                                         & (IData)(
                                                   (vlTOPp->PSam4P 
                                                    >> 0x10U))) 
                                        << 0x10U) | 
                                       (0xffff0000U 
                                        & (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSRmAC) 
                                                           >> 2U)))) 
                                            << 0x10U) 
                                           & vlTOPp->PSxWI1))) 
                                      | (((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSaPTA) 
                                                         >> 2U)))) 
                                          & (IData)(
                                                    (vlTOPp->PSWUee 
                                                     >> 0x10U))) 
                                         << 0x10U))));
    vlTOPp->PSlNBp = ((0xffffffU & vlTOPp->PSlNBp) 
                      | (0xff000000U & (((((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSXaNr) 
                                                          >> 3U)))) 
                                           & (IData)(
                                                     (vlTOPp->PSam4P 
                                                      >> 0x18U))) 
                                          << 0x18U) 
                                         | (0xff000000U 
                                            & (((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlTOPp->PSRmAC) 
                                                               >> 3U)))) 
                                                << 0x18U) 
                                               & vlTOPp->PSxWI1))) 
                                        | (((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSaPTA) 
                                                           >> 3U)))) 
                                            & (IData)(
                                                      (vlTOPp->PSWUee 
                                                       >> 0x18U))) 
                                           << 0x18U))));
    vlTOPp->PS9UeK = ((0xffff0000U & (((2U & (IData)(vlTOPp->PS73wa))
                                        ? ((0xff00U 
                                            & (vlTOPp->PSraBk 
                                               >> 8U)) 
                                           | (0xffU 
                                              & ((IData)(vlTOPp->PS3vjn) 
                                                 >> 8U)))
                                        : (vlTOPp->PSraBk 
                                           >> 0x10U)) 
                                      << 0x10U)) | 
                      (0xffffU & ((1U & (IData)(vlTOPp->PS73wa))
                                   ? ((0xff00U & (vlTOPp->PSraBk 
                                                  << 8U)) 
                                      | (0xffU & (IData)(vlTOPp->PS3vjn)))
                                   : vlTOPp->PSraBk)));
    vlTOPp->PSbYAs = ((0xffff0000U & vlTOPp->PSbYAs) 
                      | ((0xff00U & ((0xffffff00U & vlTOPp->PSnfsO) 
                                     | ((- (IData)(
                                                   (1U 
                                                    & (~ 
                                                       ((IData)(vlTOPp->PStJuZ) 
                                                        >> 1U))))) 
                                        << 8U))) | 
                         (0xffU & (vlTOPp->PSnfsO & 
                                   (- (IData)((1U & (IData)(vlTOPp->PStJuZ))))))));
    vlTOPp->PSbYAs = ((0xffffU & vlTOPp->PSbYAs) | 
                      ((0xff000000U & ((0xff000000U 
                                        & vlTOPp->PSnfsO) 
                                       | ((- (IData)(
                                                     (1U 
                                                      & (~ 
                                                         ((IData)(vlTOPp->PStJuZ) 
                                                          >> 3U))))) 
                                          << 0x18U))) 
                       | (0xff0000U & (vlTOPp->PSnfsO 
                                       & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PStJuZ) 
                                                         >> 2U)))) 
                                          << 0x10U)))));
    vlTOPp->PSgHTd = ((0xffff0000U & (((2U & (IData)(vlTOPp->PSS0Km))
                                        ? ((0xff00U 
                                            & (vlTOPp->PSmRMi 
                                               >> 8U)) 
                                           | (0xffU 
                                              & ((IData)(vlTOPp->PSWw84) 
                                                 >> 8U)))
                                        : (vlTOPp->PSmRMi 
                                           >> 0x10U)) 
                                      << 0x10U)) | 
                      (0xffffU & ((1U & (IData)(vlTOPp->PSS0Km))
                                   ? ((0xff00U & (vlTOPp->PSmRMi 
                                                  << 8U)) 
                                      | (0xffU & (IData)(vlTOPp->PSWw84)))
                                   : vlTOPp->PSmRMi)));
    vlTOPp->PSTGHS = ((0xffff0000U & vlTOPp->PSTGHS) 
                      | ((0xff00U & ((0xffffff00U & vlTOPp->PSq7BZ) 
                                     | ((- (IData)(
                                                   (1U 
                                                    & (~ 
                                                       ((IData)(vlTOPp->PSAELX) 
                                                        >> 1U))))) 
                                        << 8U))) | 
                         (0xffU & (vlTOPp->PSq7BZ & 
                                   (- (IData)((1U & (IData)(vlTOPp->PSAELX))))))));
    vlTOPp->PSTGHS = ((0xffffU & vlTOPp->PSTGHS) | 
                      ((0xff000000U & ((0xff000000U 
                                        & vlTOPp->PSq7BZ) 
                                       | ((- (IData)(
                                                     (1U 
                                                      & (~ 
                                                         ((IData)(vlTOPp->PSAELX) 
                                                          >> 3U))))) 
                                          << 0x18U))) 
                       | (0xff0000U & (vlTOPp->PSq7BZ 
                                       & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSAELX) 
                                                         >> 2U)))) 
                                          << 0x10U)))));
    vlTOPp->PSxtDz = ((0xffffffU & vlTOPp->PSxtDz) 
                      | (0xff000000U & ((((- (IData)(
                                                     (1U 
                                                      & ((vlTOPp->PSmWu0 
                                                          >> 0x18U) 
                                                         | (vlTOPp->PSmWu0 
                                                            >> 0x19U))))) 
                                          << 0x18U) 
                                         & (vlTOPp->PS9UeK 
                                            << 8U)) 
                                        | (((- (IData)(
                                                       (1U 
                                                        & (vlTOPp->PSmWu0 
                                                           >> 0x1aU)))) 
                                            << 0x18U) 
                                           & vlTOPp->PS9UeK))));
    vlTOPp->PSxtDz = ((0xffff00ffU & vlTOPp->PSxtDz) 
                      | (0xff00U & ((((- (IData)((1U 
                                                  & ((vlTOPp->PSmWu0 
                                                      >> 0x18U) 
                                                     | (vlTOPp->PSmWu0 
                                                        >> 0x19U))))) 
                                      & vlTOPp->PS9UeK) 
                                     << 8U) | (0xffffff00U 
                                               & (((- (IData)(
                                                              (1U 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 0x1aU)))) 
                                                   << 8U) 
                                                  & vlTOPp->PS9UeK)))));
    vlTOPp->PSxtDz = ((0xff00ffffU & vlTOPp->PSxtDz) 
                      | (0xff0000U & (((0xffff0000U 
                                        & (((- (IData)(
                                                       (1U 
                                                        & (vlTOPp->PSmWu0 
                                                           >> 0x18U)))) 
                                            << 0x10U) 
                                           & (vlTOPp->PS9UeK 
                                              << 8U))) 
                                       | (0xff0000U 
                                          & (((- (IData)(
                                                         (1U 
                                                          & (vlTOPp->PSmWu0 
                                                             >> 0x19U)))) 
                                              << 0x10U) 
                                             & (vlTOPp->PS9UeK 
                                                >> 8U)))) 
                                      | (0xffff0000U 
                                         & (((- (IData)(
                                                        (1U 
                                                         & (vlTOPp->PSmWu0 
                                                            >> 0x1aU)))) 
                                             << 0x10U) 
                                            & vlTOPp->PS9UeK)))));
    vlTOPp->PSxtDz = ((0xffffff00U & vlTOPp->PSxtDz) 
                      | (0xffU & ((((- (IData)((1U 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x18U)))) 
                                    & (vlTOPp->PS9UeK 
                                       >> 0x18U)) | 
                                   ((- (IData)((1U 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x19U)))) 
                                    & (vlTOPp->PS9UeK 
                                       >> 8U))) | (
                                                   (- (IData)(
                                                              (1U 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 0x1aU)))) 
                                                   & vlTOPp->PS9UeK))));
    vlTOPp->PSUiMY = ((((0xffff0000U & ((0xffff0000U 
                                         & vlTOPp->PSbYAs) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (~ 
                                                          ((IData)(vlTOPp->PSbQ6j) 
                                                           >> 1U))))) 
                                           << 0x10U))) 
                        | (0xffffU & (vlTOPp->PSbYAs 
                                      & (- (IData)(
                                                   (1U 
                                                    & (IData)(vlTOPp->PSbQ6j))))))) 
                       ^ ((0xff000000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PS6rt8) 
                                                         >> 3U)))) 
                                          << 0x18U)) 
                          | ((0xff0000U & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PS6rt8) 
                                                          >> 2U)))) 
                                           << 0x10U)) 
                             | ((0xff00U & ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PS6rt8) 
                                                           >> 1U)))) 
                                            << 8U)) 
                                | (0xffU & (- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PS6rt8))))))))) 
                      & ((0xff000000U & ((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSnO2I) 
                                                        >> 3U)))) 
                                         << 0x18U)) 
                         | ((0xff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSnO2I) 
                                                         >> 2U)))) 
                                          << 0x10U)) 
                            | ((0xff00U & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSnO2I) 
                                                          >> 1U)))) 
                                           << 8U)) 
                               | (0xffU & (- (IData)(
                                                     (1U 
                                                      & (IData)(vlTOPp->PSnO2I)))))))));
    vlTOPp->PSIJRq = ((0xffffffU & vlTOPp->PSIJRq) 
                      | (0xff000000U & ((((- (IData)(
                                                     (1U 
                                                      & ((vlTOPp->PSmWu0 
                                                          >> 0x18U) 
                                                         | (vlTOPp->PSmWu0 
                                                            >> 0x19U))))) 
                                          << 0x18U) 
                                         & (vlTOPp->PSgHTd 
                                            << 8U)) 
                                        | (((- (IData)(
                                                       (1U 
                                                        & (vlTOPp->PSmWu0 
                                                           >> 0x1aU)))) 
                                            << 0x18U) 
                                           & vlTOPp->PSgHTd))));
    vlTOPp->PSIJRq = ((0xffff00ffU & vlTOPp->PSIJRq) 
                      | (0xff00U & ((((- (IData)((1U 
                                                  & ((vlTOPp->PSmWu0 
                                                      >> 0x18U) 
                                                     | (vlTOPp->PSmWu0 
                                                        >> 0x19U))))) 
                                      & vlTOPp->PSgHTd) 
                                     << 8U) | (0xffffff00U 
                                               & (((- (IData)(
                                                              (1U 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 0x1aU)))) 
                                                   << 8U) 
                                                  & vlTOPp->PSgHTd)))));
    vlTOPp->PSIJRq = ((0xff00ffffU & vlTOPp->PSIJRq) 
                      | (0xff0000U & (((0xffff0000U 
                                        & (((- (IData)(
                                                       (1U 
                                                        & (vlTOPp->PSmWu0 
                                                           >> 0x18U)))) 
                                            << 0x10U) 
                                           & (vlTOPp->PSgHTd 
                                              << 8U))) 
                                       | (0xff0000U 
                                          & (((- (IData)(
                                                         (1U 
                                                          & (vlTOPp->PSmWu0 
                                                             >> 0x19U)))) 
                                              << 0x10U) 
                                             & (vlTOPp->PSgHTd 
                                                >> 8U)))) 
                                      | (0xffff0000U 
                                         & (((- (IData)(
                                                        (1U 
                                                         & (vlTOPp->PSmWu0 
                                                            >> 0x1aU)))) 
                                             << 0x10U) 
                                            & vlTOPp->PSgHTd)))));
    vlTOPp->PSIJRq = ((0xffffff00U & vlTOPp->PSIJRq) 
                      | (0xffU & ((((- (IData)((1U 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x18U)))) 
                                    & (vlTOPp->PSgHTd 
                                       >> 0x18U)) | 
                                   ((- (IData)((1U 
                                                & (vlTOPp->PSmWu0 
                                                   >> 0x19U)))) 
                                    & (vlTOPp->PSgHTd 
                                       >> 8U))) | (
                                                   (- (IData)(
                                                              (1U 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 0x1aU)))) 
                                                   & vlTOPp->PSgHTd))));
    vlTOPp->PSDyZe = ((((0xffff0000U & ((0xffff0000U 
                                         & vlTOPp->PSTGHS) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (~ 
                                                          ((IData)(vlTOPp->PSAVyY) 
                                                           >> 1U))))) 
                                           << 0x10U))) 
                        | (0xffffU & (vlTOPp->PSTGHS 
                                      & (- (IData)(
                                                   (1U 
                                                    & (IData)(vlTOPp->PSAVyY))))))) 
                       ^ ((0xff000000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSQtex) 
                                                         >> 3U)))) 
                                          << 0x18U)) 
                          | ((0xff0000U & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSQtex) 
                                                          >> 2U)))) 
                                           << 0x10U)) 
                             | ((0xff00U & ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSQtex) 
                                                           >> 1U)))) 
                                            << 8U)) 
                                | (0xffU & (- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PSQtex))))))))) 
                      & ((0xff000000U & ((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSqTq3) 
                                                        >> 3U)))) 
                                         << 0x18U)) 
                         | ((0xff0000U & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSqTq3) 
                                                         >> 2U)))) 
                                          << 0x10U)) 
                            | ((0xff00U & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSqTq3) 
                                                          >> 1U)))) 
                                           << 8U)) 
                               | (0xffU & (- (IData)(
                                                     (1U 
                                                      & (IData)(vlTOPp->PSqTq3)))))))));
    vlTOPp->PS7GnX = ((((QData)((IData)((((0xff000000U 
                                           & vlTOPp->PS9UeK) 
                                          | (0xff0000U 
                                             & (vlTOPp->PSxtDz 
                                                >> 8U))) 
                                         | ((0xff00U 
                                             & (vlTOPp->PS9UeK 
                                                >> 8U)) 
                                            | (0xffU 
                                               & (vlTOPp->PSxtDz 
                                                  >> 0x10U)))))) 
                        << 0x20U) | ((QData)((IData)(
                                                     ((0xff00U 
                                                       & vlTOPp->PS9UeK) 
                                                      | (0xffU 
                                                         & (vlTOPp->PSxtDz 
                                                            >> 8U))))) 
                                     << 0x10U)) | (QData)((IData)(
                                                                  ((0xff00U 
                                                                    & (vlTOPp->PS9UeK 
                                                                       << 8U)) 
                                                                   | (0xffU 
                                                                      & vlTOPp->PSxtDz)))));
    vlTOPp->PSGICP = ((0xeU & (IData)(vlTOPp->PSGICP)) 
                      | (1U & ((IData)(vlTOPp->PSIkY9) 
                               & ((0U != (0xffU & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSam4P 
                                                               >> 0x20U))) 
                                                   & vlTOPp->PSUiMY))) 
                                  | (vlTOPp->PSmWu0 
                                     >> 0xbU)))));
    vlTOPp->PSGcYk = ((0xeU & (IData)(vlTOPp->PSGcYk)) 
                      | ((~ (IData)(vlTOPp->PSIkY9)) 
                         & (0U != (0xffU & ((IData)(
                                                    (vlTOPp->PSam4P 
                                                     >> 0x20U)) 
                                            & vlTOPp->PSUiMY)))));
    vlTOPp->PSGICP = ((0xdU & (IData)(vlTOPp->PSGICP)) 
                      | (2U & ((IData)(vlTOPp->PSIkY9) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 0x28U))) 
                                            & (vlTOPp->PSUiMY 
                                               >> 8U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 1U))));
    vlTOPp->PSGcYk = ((0xdU & (IData)(vlTOPp->PSGcYk)) 
                      | (((~ ((IData)(vlTOPp->PSIkY9) 
                              >> 1U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x28U)) 
                                                   & (vlTOPp->PSUiMY 
                                                      >> 8U))))) 
                         << 1U));
    vlTOPp->PSGICP = ((0xbU & (IData)(vlTOPp->PSGICP)) 
                      | (4U & ((IData)(vlTOPp->PSIkY9) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 0x30U))) 
                                            & (vlTOPp->PSUiMY 
                                               >> 0x10U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 2U))));
    vlTOPp->PSGcYk = ((0xbU & (IData)(vlTOPp->PSGcYk)) 
                      | (((~ ((IData)(vlTOPp->PSIkY9) 
                              >> 2U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x30U)) 
                                                   & (vlTOPp->PSUiMY 
                                                      >> 0x10U))))) 
                         << 2U));
    vlTOPp->PSGICP = ((7U & (IData)(vlTOPp->PSGICP)) 
                      | (8U & ((IData)(vlTOPp->PSIkY9) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 0x38U))) 
                                            & (vlTOPp->PSUiMY 
                                               >> 0x18U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 3U))));
    vlTOPp->PSGcYk = ((7U & (IData)(vlTOPp->PSGcYk)) 
                      | (((~ ((IData)(vlTOPp->PSIkY9) 
                              >> 3U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x38U)) 
                                                   & (vlTOPp->PSUiMY 
                                                      >> 0x18U))))) 
                         << 3U));
    vlTOPp->PSdzMj = ((((QData)((IData)((((0xff000000U 
                                           & vlTOPp->PSgHTd) 
                                          | (0xff0000U 
                                             & (vlTOPp->PSIJRq 
                                                >> 8U))) 
                                         | ((0xff00U 
                                             & (vlTOPp->PSgHTd 
                                                >> 8U)) 
                                            | (0xffU 
                                               & (vlTOPp->PSIJRq 
                                                  >> 0x10U)))))) 
                        << 0x20U) | ((QData)((IData)(
                                                     ((0xff00U 
                                                       & vlTOPp->PSgHTd) 
                                                      | (0xffU 
                                                         & (vlTOPp->PSIJRq 
                                                            >> 8U))))) 
                                     << 0x10U)) | (QData)((IData)(
                                                                  ((0xff00U 
                                                                    & (vlTOPp->PSgHTd 
                                                                       << 8U)) 
                                                                   | (0xffU 
                                                                      & vlTOPp->PSIJRq)))));
    vlTOPp->PSBnyd = ((0xeU & (IData)(vlTOPp->PSBnyd)) 
                      | (1U & ((IData)(vlTOPp->PSHO4j) 
                               & ((0U != (0xffU & (
                                                   (~ (IData)(vlTOPp->PSam4P)) 
                                                   & vlTOPp->PSDyZe))) 
                                  | (vlTOPp->PSmWu0 
                                     >> 0xbU)))));
    vlTOPp->PSZDoI = ((0xeU & (IData)(vlTOPp->PSZDoI)) 
                      | ((~ (IData)(vlTOPp->PSHO4j)) 
                         & (0U != (0xffU & ((IData)(vlTOPp->PSam4P) 
                                            & vlTOPp->PSDyZe)))));
    vlTOPp->PSBnyd = ((0xdU & (IData)(vlTOPp->PSBnyd)) 
                      | (2U & ((IData)(vlTOPp->PSHO4j) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 8U))) 
                                            & (vlTOPp->PSDyZe 
                                               >> 8U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 1U))));
    vlTOPp->PSZDoI = ((0xdU & (IData)(vlTOPp->PSZDoI)) 
                      | (((~ ((IData)(vlTOPp->PSHO4j) 
                              >> 1U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 8U)) 
                                                   & (vlTOPp->PSDyZe 
                                                      >> 8U))))) 
                         << 1U));
    vlTOPp->PSBnyd = ((0xbU & (IData)(vlTOPp->PSBnyd)) 
                      | (4U & ((IData)(vlTOPp->PSHO4j) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 0x10U))) 
                                            & (vlTOPp->PSDyZe 
                                               >> 0x10U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 2U))));
    vlTOPp->PSZDoI = ((0xbU & (IData)(vlTOPp->PSZDoI)) 
                      | (((~ ((IData)(vlTOPp->PSHO4j) 
                              >> 2U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x10U)) 
                                                   & (vlTOPp->PSDyZe 
                                                      >> 0x10U))))) 
                         << 2U));
    vlTOPp->PSBnyd = ((7U & (IData)(vlTOPp->PSBnyd)) 
                      | (8U & ((IData)(vlTOPp->PSHO4j) 
                               & (((0U != (0xffU & 
                                           ((~ (IData)(
                                                       (vlTOPp->PSam4P 
                                                        >> 0x18U))) 
                                            & (vlTOPp->PSDyZe 
                                               >> 0x18U)))) 
                                   | (vlTOPp->PSmWu0 
                                      >> 0xbU)) << 3U))));
    vlTOPp->PSZDoI = ((7U & (IData)(vlTOPp->PSZDoI)) 
                      | (((~ ((IData)(vlTOPp->PSHO4j) 
                              >> 3U)) & (0U != (0xffU 
                                                & ((IData)(
                                                           (vlTOPp->PSam4P 
                                                            >> 0x18U)) 
                                                   & (vlTOPp->PSDyZe 
                                                      >> 0x18U))))) 
                         << 3U));
    vlTOPp->PSRZEp = ((((0xff000000U & ((IData)((vlTOPp->PS7GnX 
                                                 >> 
                                                 (0x3fU 
                                                  & ((IData)(0x30U) 
                                                     + 
                                                     (0xfU 
                                                      & ((8U 
                                                          | (7U 
                                                             & (~ 
                                                                (vlTOPp->PSQ3Lq 
                                                                 >> 0xfU)))) 
                                                         - (IData)(7U))))))) 
                                        << 0x18U)) 
                        | ((0xff0000U & ((IData)((vlTOPp->PS7GnX 
                                                  >> 
                                                  (0x3fU 
                                                   & ((IData)(0x20U) 
                                                      + 
                                                      (0xfU 
                                                       & ((8U 
                                                           | (7U 
                                                              & (~ 
                                                                 (vlTOPp->PSQ3Lq 
                                                                  >> 0xaU)))) 
                                                          - (IData)(7U))))))) 
                                         << 0x10U)) 
                           | ((0xff00U & ((IData)((vlTOPp->PS7GnX 
                                                   >> 
                                                   (0x3fU 
                                                    & ((IData)(0x10U) 
                                                       + 
                                                       (0xfU 
                                                        & ((8U 
                                                            | (7U 
                                                               & (~ 
                                                                  (vlTOPp->PSQ3Lq 
                                                                   >> 5U)))) 
                                                           - (IData)(7U))))))) 
                                          << 8U)) | 
                              (0xffU & (IData)((vlTOPp->PS7GnX 
                                                >> 
                                                (0xfU 
                                                 & ((8U 
                                                     | (7U 
                                                        & (~ vlTOPp->PSQ3Lq))) 
                                                    - (IData)(7U))))))))) 
                       & (vlTOPp->PSUiMY | (- (IData)(
                                                      (1U 
                                                       & (vlTOPp->PSmWu0 
                                                          >> 8U)))))) 
                      | ((~ vlTOPp->PSUiMY) & ((0xff000000U 
                                                & ((- (IData)(
                                                              (1U 
                                                               & ((IData)(vlTOPp->PSevQW) 
                                                                  >> 3U)))) 
                                                   << 0x18U)) 
                                               | ((0xff0000U 
                                                   & ((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlTOPp->PSevQW) 
                                                                     >> 2U)))) 
                                                      << 0x10U)) 
                                                  | ((0xff00U 
                                                      & ((- (IData)(
                                                                    (1U 
                                                                     & ((IData)(vlTOPp->PSevQW) 
                                                                        >> 1U)))) 
                                                         << 8U)) 
                                                     | (0xffU 
                                                        & (- (IData)(
                                                                     (1U 
                                                                      & (IData)(vlTOPp->PSevQW))))))))));
    vlTOPp->PShadN = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0U != (IData)(vlTOPp->PSGcYk))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (0U 
                                                          != 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSGcYk) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (0U 
                                                         != 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSGcYk))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSGcYk))));
    vlTOPp->PSXZ0C = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0U != (IData)(vlTOPp->PSGICP))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (0U 
                                                          != 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSGICP) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (0U 
                                                         != 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSGICP))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSGICP))));
    vlTOPp->PSh1Vj = (0xfU & (~ ((IData)(vlTOPp->PSXZ0C) 
                                 | (IData)(vlTOPp->PShadN))));
    vlTOPp->PSdlzx = ((((0xff000000U & ((IData)((vlTOPp->PSdzMj 
                                                 >> 
                                                 (0x3fU 
                                                  & ((IData)(0x30U) 
                                                     + 
                                                     (0xfU 
                                                      & ((8U 
                                                          | (7U 
                                                             & (~ 
                                                                (vlTOPp->PSO0Aw 
                                                                 >> 0xfU)))) 
                                                         - (IData)(7U))))))) 
                                        << 0x18U)) 
                        | ((0xff0000U & ((IData)((vlTOPp->PSdzMj 
                                                  >> 
                                                  (0x3fU 
                                                   & ((IData)(0x20U) 
                                                      + 
                                                      (0xfU 
                                                       & ((8U 
                                                           | (7U 
                                                              & (~ 
                                                                 (vlTOPp->PSO0Aw 
                                                                  >> 0xaU)))) 
                                                          - (IData)(7U))))))) 
                                         << 0x10U)) 
                           | ((0xff00U & ((IData)((vlTOPp->PSdzMj 
                                                   >> 
                                                   (0x3fU 
                                                    & ((IData)(0x10U) 
                                                       + 
                                                       (0xfU 
                                                        & ((8U 
                                                            | (7U 
                                                               & (~ 
                                                                  (vlTOPp->PSO0Aw 
                                                                   >> 5U)))) 
                                                           - (IData)(7U))))))) 
                                          << 8U)) | 
                              (0xffU & (IData)((vlTOPp->PSdzMj 
                                                >> 
                                                (0xfU 
                                                 & ((8U 
                                                     | (7U 
                                                        & (~ vlTOPp->PSO0Aw))) 
                                                    - (IData)(7U))))))))) 
                       & (vlTOPp->PSDyZe | (- (IData)(
                                                      (1U 
                                                       & (vlTOPp->PSmWu0 
                                                          >> 8U)))))) 
                      | ((~ vlTOPp->PSDyZe) & ((0xff000000U 
                                                & ((- (IData)(
                                                              (1U 
                                                               & ((IData)(vlTOPp->PSCfXw) 
                                                                  >> 3U)))) 
                                                   << 0x18U)) 
                                               | ((0xff0000U 
                                                   & ((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlTOPp->PSCfXw) 
                                                                     >> 2U)))) 
                                                      << 0x10U)) 
                                                  | ((0xff00U 
                                                      & ((- (IData)(
                                                                    (1U 
                                                                     & ((IData)(vlTOPp->PSCfXw) 
                                                                        >> 1U)))) 
                                                         << 8U)) 
                                                     | (0xffU 
                                                        & (- (IData)(
                                                                     (1U 
                                                                      & (IData)(vlTOPp->PSCfXw))))))))));
    vlTOPp->PSHxLD = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0U != (IData)(vlTOPp->PSZDoI))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (0U 
                                                          != 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSZDoI) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (0U 
                                                         != 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSZDoI))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSZDoI))));
    vlTOPp->PSB2wR = (0xfU & ((((- (IData)((1U & (vlTOPp->PSmWu0 
                                                  >> 0x18U)))) 
                                & (- (IData)((0U != (IData)(vlTOPp->PSBnyd))))) 
                               | ((- (IData)((1U & 
                                              (vlTOPp->PSmWu0 
                                               >> 0x19U)))) 
                                  & ((0xcU & ((- (IData)(
                                                         (0U 
                                                          != 
                                                          (3U 
                                                           & ((IData)(vlTOPp->PSBnyd) 
                                                              >> 2U))))) 
                                              << 2U)) 
                                     | (3U & (- (IData)(
                                                        (0U 
                                                         != 
                                                         (3U 
                                                          & (IData)(vlTOPp->PSBnyd))))))))) 
                              | ((- (IData)((1U & (vlTOPp->PSmWu0 
                                                   >> 0x1aU)))) 
                                 & (IData)(vlTOPp->PSBnyd))));
    vlTOPp->PS4r6Y = (0xfU & (~ ((IData)(vlTOPp->PSB2wR) 
                                 | (IData)(vlTOPp->PSHxLD))));
    vlTOPp->PS7Yxf = ((0xffffff00U & vlTOPp->PS7Yxf) 
                      | (0xffU & ((((- (IData)(((IData)(vlTOPp->PSfPpK) 
                                                & (IData)(vlTOPp->PSh1Vj)))) 
                                    & (IData)((vlTOPp->PSam4P 
                                               >> 0x20U))) 
                                   | ((- (IData)(((IData)(vlTOPp->PSfPpK) 
                                                  & (IData)(vlTOPp->PShadN)))) 
                                      & (~ vlTOPp->PSUiMY))) 
                                  | ((- (IData)((1U 
                                                 & ((vlTOPp->PSmWu0 
                                                     >> 0xcU) 
                                                    & (IData)(vlTOPp->PSXZ0C))))) 
                                     & vlTOPp->PSUiMY))));
    vlTOPp->PS7Yxf = ((0xffff00ffU & vlTOPp->PS7Yxf) 
                      | (0xff00U & (((((- (IData)(((IData)(vlTOPp->PSfPpK) 
                                                   & ((IData)(vlTOPp->PSh1Vj) 
                                                      >> 1U)))) 
                                       & (IData)((vlTOPp->PSam4P 
                                                  >> 0x28U))) 
                                      | ((- (IData)(
                                                    ((IData)(vlTOPp->PSfPpK) 
                                                     & ((IData)(vlTOPp->PShadN) 
                                                        >> 1U)))) 
                                         & (~ (vlTOPp->PSUiMY 
                                               >> 8U)))) 
                                     << 8U) | (0xffffff00U 
                                               & (((- (IData)(
                                                              (1U 
                                                               & ((vlTOPp->PSmWu0 
                                                                   >> 0xcU) 
                                                                  & ((IData)(vlTOPp->PSXZ0C) 
                                                                     >> 1U))))) 
                                                   << 8U) 
                                                  & vlTOPp->PSUiMY)))));
    vlTOPp->PS7Yxf = ((0xff00ffffU & vlTOPp->PS7Yxf) 
                      | (0xff0000U & (((((- (IData)(
                                                    ((IData)(vlTOPp->PSfPpK) 
                                                     & ((IData)(vlTOPp->PSh1Vj) 
                                                        >> 2U)))) 
                                         & (IData)(
                                                   (vlTOPp->PSam4P 
                                                    >> 0x30U))) 
                                        | ((- (IData)(
                                                      ((IData)(vlTOPp->PSfPpK) 
                                                       & ((IData)(vlTOPp->PShadN) 
                                                          >> 2U)))) 
                                           & (~ (vlTOPp->PSUiMY 
                                                 >> 0x10U)))) 
                                       << 0x10U) | 
                                      (0xffff0000U 
                                       & (((- (IData)(
                                                      (1U 
                                                       & ((vlTOPp->PSmWu0 
                                                           >> 0xcU) 
                                                          & ((IData)(vlTOPp->PSXZ0C) 
                                                             >> 2U))))) 
                                           << 0x10U) 
                                          & vlTOPp->PSUiMY)))));
    vlTOPp->PS7Yxf = ((0xffffffU & vlTOPp->PS7Yxf) 
                      | (0xff000000U & (((((- (IData)(
                                                      ((IData)(vlTOPp->PSfPpK) 
                                                       & ((IData)(vlTOPp->PSh1Vj) 
                                                          >> 3U)))) 
                                           & (IData)(
                                                     (vlTOPp->PSam4P 
                                                      >> 0x38U))) 
                                          | ((- (IData)(
                                                        ((IData)(vlTOPp->PSfPpK) 
                                                         & ((IData)(vlTOPp->PShadN) 
                                                            >> 3U)))) 
                                             & (~ (vlTOPp->PSUiMY 
                                                   >> 0x18U)))) 
                                         << 0x18U) 
                                        | (0xff000000U 
                                           & (((- (IData)(
                                                          (1U 
                                                           & ((vlTOPp->PSmWu0 
                                                               >> 0xcU) 
                                                              & ((IData)(vlTOPp->PSXZ0C) 
                                                                 >> 3U))))) 
                                               << 0x18U) 
                                              & vlTOPp->PSUiMY)))));
    vlTOPp->PS1eRH = ((0xffffff00U & vlTOPp->PS1eRH) 
                      | (0xffU & ((((- (IData)(((IData)(vlTOPp->PSC1Ie) 
                                                & (IData)(vlTOPp->PS4r6Y)))) 
                                    & (IData)(vlTOPp->PSam4P)) 
                                   | ((- (IData)(((IData)(vlTOPp->PSC1Ie) 
                                                  & (IData)(vlTOPp->PSHxLD)))) 
                                      & (~ vlTOPp->PSDyZe))) 
                                  | ((- (IData)((1U 
                                                 & ((vlTOPp->PSmWu0 
                                                     >> 0xcU) 
                                                    & (IData)(vlTOPp->PSB2wR))))) 
                                     & vlTOPp->PSDyZe))));
    vlTOPp->PS1eRH = ((0xffff00ffU & vlTOPp->PS1eRH) 
                      | (0xff00U & (((((- (IData)(((IData)(vlTOPp->PSC1Ie) 
                                                   & ((IData)(vlTOPp->PS4r6Y) 
                                                      >> 1U)))) 
                                       & (IData)((vlTOPp->PSam4P 
                                                  >> 8U))) 
                                      | ((- (IData)(
                                                    ((IData)(vlTOPp->PSC1Ie) 
                                                     & ((IData)(vlTOPp->PSHxLD) 
                                                        >> 1U)))) 
                                         & (~ (vlTOPp->PSDyZe 
                                               >> 8U)))) 
                                     << 8U) | (0xffffff00U 
                                               & (((- (IData)(
                                                              (1U 
                                                               & ((vlTOPp->PSmWu0 
                                                                   >> 0xcU) 
                                                                  & ((IData)(vlTOPp->PSB2wR) 
                                                                     >> 1U))))) 
                                                   << 8U) 
                                                  & vlTOPp->PSDyZe)))));
    vlTOPp->PS1eRH = ((0xff00ffffU & vlTOPp->PS1eRH) 
                      | (0xff0000U & (((((- (IData)(
                                                    ((IData)(vlTOPp->PSC1Ie) 
                                                     & ((IData)(vlTOPp->PS4r6Y) 
                                                        >> 2U)))) 
                                         & (IData)(
                                                   (vlTOPp->PSam4P 
                                                    >> 0x10U))) 
                                        | ((- (IData)(
                                                      ((IData)(vlTOPp->PSC1Ie) 
                                                       & ((IData)(vlTOPp->PSHxLD) 
                                                          >> 2U)))) 
                                           & (~ (vlTOPp->PSDyZe 
                                                 >> 0x10U)))) 
                                       << 0x10U) | 
                                      (0xffff0000U 
                                       & (((- (IData)(
                                                      (1U 
                                                       & ((vlTOPp->PSmWu0 
                                                           >> 0xcU) 
                                                          & ((IData)(vlTOPp->PSB2wR) 
                                                             >> 2U))))) 
                                           << 0x10U) 
                                          & vlTOPp->PSDyZe)))));
    vlTOPp->PS1eRH = ((0xffffffU & vlTOPp->PS1eRH) 
                      | (0xff000000U & (((((- (IData)(
                                                      ((IData)(vlTOPp->PSC1Ie) 
                                                       & ((IData)(vlTOPp->PS4r6Y) 
                                                          >> 3U)))) 
                                           & (IData)(
                                                     (vlTOPp->PSam4P 
                                                      >> 0x18U))) 
                                          | ((- (IData)(
                                                        ((IData)(vlTOPp->PSC1Ie) 
                                                         & ((IData)(vlTOPp->PSHxLD) 
                                                            >> 3U)))) 
                                             & (~ (vlTOPp->PSDyZe 
                                                   >> 0x18U)))) 
                                         << 0x18U) 
                                        | (0xff000000U 
                                           & (((- (IData)(
                                                          (1U 
                                                           & ((vlTOPp->PSmWu0 
                                                               >> 0xcU) 
                                                              & ((IData)(vlTOPp->PSB2wR) 
                                                                 >> 3U))))) 
                                               << 0x18U) 
                                              & vlTOPp->PSDyZe)))));
    vlTOPp->PSBUp7 = (((QData)((IData)((((((((((- (IData)(
                                                          (1U 
                                                           & (vlTOPp->PSmWu0 
                                                              >> 0xaU)))) 
                                               & vlTOPp->PSUiMY) 
                                              | ((- (IData)(
                                                            (1U 
                                                             & (((vlTOPp->PSmWu0 
                                                                  >> 0x17U) 
                                                                 | (vlTOPp->PSmWu0 
                                                                    >> 0x16U)) 
                                                                | (vlTOPp->PSmWu0 
                                                                   >> 0x15U))))) 
                                                 & vlTOPp->PSUAsy)) 
                                             | vlTOPp->PSRZEp) 
                                            | vlTOPp->PSnIW1) 
                                           | (((((- (IData)(
                                                            (1U 
                                                             & vlTOPp->PSmWu0))) 
                                                 & ((IData)(
                                                            (vlTOPp->PSam4P 
                                                             >> 0x20U)) 
                                                    & (IData)(
                                                              (vlTOPp->PSWUee 
                                                               >> 0x20U)))) 
                                                | ((- (IData)(
                                                              (1U 
                                                               & (vlTOPp->PSmWu0 
                                                                  >> 1U)))) 
                                                   & ((~ (IData)(
                                                                 (vlTOPp->PSam4P 
                                                                  >> 0x20U))) 
                                                      & (IData)(
                                                                (vlTOPp->PSWUee 
                                                                 >> 0x20U))))) 
                                               | ((- (IData)(
                                                             (1U 
                                                              & (vlTOPp->PSmWu0 
                                                                 >> 2U)))) 
                                                  & ((IData)(
                                                             (vlTOPp->PSam4P 
                                                              >> 0x20U)) 
                                                     & (~ (IData)(
                                                                  (vlTOPp->PSWUee 
                                                                   >> 0x20U)))))) 
                                              | ((- (IData)(
                                                            (1U 
                                                             & (vlTOPp->PSmWu0 
                                                                >> 3U)))) 
                                                 & ((~ (IData)(
                                                               (vlTOPp->PSam4P 
                                                                >> 0x20U))) 
                                                    & (~ (IData)(
                                                                 (vlTOPp->PSWUee 
                                                                  >> 0x20U))))))) 
                                          | vlTOPp->PS7Yxf) 
                                         | vlTOPp->PSMLjC) 
                                        | vlTOPp->PS1syh))) 
                       << 0x20U) | (QData)((IData)(
                                                   (((((((((- (IData)(
                                                                      (1U 
                                                                       & (vlTOPp->PSmWu0 
                                                                          >> 0xaU)))) 
                                                           & vlTOPp->PSDyZe) 
                                                          | ((- (IData)(
                                                                        (1U 
                                                                         & (((vlTOPp->PSmWu0 
                                                                              >> 0x17U) 
                                                                             | (vlTOPp->PSmWu0 
                                                                                >> 0x16U)) 
                                                                            | (vlTOPp->PSmWu0 
                                                                               >> 0x15U))))) 
                                                             & vlTOPp->PSxWI1)) 
                                                         | vlTOPp->PSdlzx) 
                                                        | vlTOPp->PSXwfT) 
                                                       | (((((- (IData)(
                                                                        (1U 
                                                                         & vlTOPp->PSmWu0))) 
                                                             & ((IData)(vlTOPp->PSam4P) 
                                                                & (IData)(vlTOPp->PSWUee))) 
                                                            | ((- (IData)(
                                                                          (1U 
                                                                           & (vlTOPp->PSmWu0 
                                                                              >> 1U)))) 
                                                               & ((~ (IData)(vlTOPp->PSam4P)) 
                                                                  & (IData)(vlTOPp->PSWUee)))) 
                                                           | ((- (IData)(
                                                                         (1U 
                                                                          & (vlTOPp->PSmWu0 
                                                                             >> 2U)))) 
                                                              & ((IData)(vlTOPp->PSam4P) 
                                                                 & (~ (IData)(vlTOPp->PSWUee))))) 
                                                          | ((- (IData)(
                                                                        (1U 
                                                                         & (vlTOPp->PSmWu0 
                                                                            >> 3U)))) 
                                                             & ((~ (IData)(vlTOPp->PSam4P)) 
                                                                & (~ (IData)(vlTOPp->PSWUee)))))) 
                                                      | vlTOPp->PS1eRH) 
                                                     | vlTOPp->PSTy0B) 
                                                    | vlTOPp->PSlNBp))));
    vlTOPp->PSxfoL[0U] = (IData)(vlTOPp->PSam4P);
    vlTOPp->PSxfoL[1U] = (IData)((vlTOPp->PSam4P >> 0x20U));
    vlTOPp->PSxfoL[2U] = (IData)(vlTOPp->PSlgOQ);
    vlTOPp->PSxfoL[3U] = (IData)((vlTOPp->PSlgOQ >> 0x20U));
    vlTOPp->PSOBCM = ((IData)(vlTOPp->PSl9qC) << 3U);
    vlTOPp->PSiVZ8 = (3U & (IData)(vlTOPp->PSl9qC));
    vlTOPp->PSxnBA = (((0U == (0x1fU & (IData)(vlTOPp->PSOBCM)))
                        ? 0ULL : ((QData)((IData)(vlTOPp->PSxfoL[
                                                  ((IData)(2U) 
                                                   + 
                                                   ((IData)(vlTOPp->PSOBCM) 
                                                    >> 5U))])) 
                                  << ((IData)(0x40U) 
                                      - (0x1fU & (IData)(vlTOPp->PSOBCM))))) 
                      | (((QData)((IData)(vlTOPp->PSxfoL[
                                          ((IData)(1U) 
                                           + ((IData)(vlTOPp->PSOBCM) 
                                              >> 5U))])) 
                          << ((0U == (0x1fU & (IData)(vlTOPp->PSOBCM)))
                               ? 0x20U : ((IData)(0x20U) 
                                          - (0x1fU 
                                             & (IData)(vlTOPp->PSOBCM))))) 
                         | ((QData)((IData)(vlTOPp->PSxfoL[
                                            ((IData)(vlTOPp->PSOBCM) 
                                             >> 5U)])) 
                            >> (0x1fU & (IData)(vlTOPp->PSOBCM)))));
    if ((1U & (IData)((vlTOPp->PSgGSt >> 0x11U)))) {
        if ((1U & (IData)((vlTOPp->PSgGSt >> 0x10U)))) {
            vlTOPp->PSNP0b = vlTOPp->PSiVZ8;
            vlTOPp->PSTnhv[0U] = vlTOPp->PSxfoL[0U];
            vlTOPp->PSTnhv[1U] = vlTOPp->PSxfoL[1U];
            vlTOPp->PSTnhv[2U] = vlTOPp->PSxfoL[2U];
            vlTOPp->PSTnhv[3U] = vlTOPp->PSxfoL[3U];
            vlTOPp->PSVF8q = ((0U == (IData)(vlTOPp->PSNP0b)) 
                              | (2U == (IData)(vlTOPp->PSNP0b)));
            vlTOPp->PSvGUY = (1U == (IData)(vlTOPp->PSNP0b));
            vlTOPp->PSvlAK = (3U == (IData)(vlTOPp->PSNP0b));
            vlTOPp->PSoA1J = (2U == (IData)(vlTOPp->PSNP0b));
            vlTOPp->PSPyq3 = (0U == (IData)(vlTOPp->PSNP0b));
            vlTOPp->PSHEz4 = ((1U == (IData)(vlTOPp->PSNP0b)) 
                              | (3U == (IData)(vlTOPp->PSNP0b)));
            vlTOPp->PSDJLI = ((0xffffffffffffff00ULL 
                               & vlTOPp->PSDJLI) | (IData)((IData)(
                                                                   (0xffU 
                                                                    & ((((- (IData)((IData)(vlTOPp->PSVF8q))) 
                                                                         & vlTOPp->PSTnhv[0U]) 
                                                                        | ((- (IData)((IData)(vlTOPp->PSvGUY))) 
                                                                           & ((vlTOPp->PSTnhv[1U] 
                                                                               << 0x18U) 
                                                                              | (vlTOPp->PSTnhv[0U] 
                                                                                >> 8U)))) 
                                                                       | ((- (IData)((IData)(vlTOPp->PSvlAK))) 
                                                                          & ((vlTOPp->PSTnhv[1U] 
                                                                              << 0x10U) 
                                                                             | (vlTOPp->PSTnhv[0U] 
                                                                                >> 0x10U))))))));
            vlTOPp->PSDJLI = ((0xffffffffffff00ffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSoA1J))) 
                                                     & ((vlTOPp->PSTnhv[1U] 
                                                         << 0x18U) 
                                                        | (vlTOPp->PSTnhv[0U] 
                                                           >> 8U))) 
                                                    | ((- (IData)((IData)(vlTOPp->PSPyq3))) 
                                                       & ((vlTOPp->PSTnhv[1U] 
                                                           << 0x10U) 
                                                          | (vlTOPp->PSTnhv[0U] 
                                                             >> 0x10U)))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSHEz4))) 
                                                      & ((vlTOPp->PSTnhv[1U] 
                                                          << 8U) 
                                                         | (vlTOPp->PSTnhv[0U] 
                                                            >> 0x18U))))))) 
                               << 8U));
            vlTOPp->PSDJLI = ((0xffffffffff00ffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSVF8q))) 
                                                     & vlTOPp->PSTnhv[1U]) 
                                                    | ((- (IData)((IData)(vlTOPp->PSvGUY))) 
                                                       & ((vlTOPp->PSTnhv[2U] 
                                                           << 0x18U) 
                                                          | (vlTOPp->PSTnhv[1U] 
                                                             >> 8U)))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSvlAK))) 
                                                      & ((vlTOPp->PSTnhv[2U] 
                                                          << 0x10U) 
                                                         | (vlTOPp->PSTnhv[1U] 
                                                            >> 0x10U))))))) 
                               << 0x10U));
            vlTOPp->PSDJLI = ((0xffffffff00ffffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSoA1J))) 
                                                     & ((vlTOPp->PSTnhv[2U] 
                                                         << 0x18U) 
                                                        | (vlTOPp->PSTnhv[1U] 
                                                           >> 8U))) 
                                                    | ((- (IData)((IData)(vlTOPp->PSPyq3))) 
                                                       & ((vlTOPp->PSTnhv[2U] 
                                                           << 0x10U) 
                                                          | (vlTOPp->PSTnhv[1U] 
                                                             >> 0x10U)))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSHEz4))) 
                                                      & ((vlTOPp->PSTnhv[2U] 
                                                          << 8U) 
                                                         | (vlTOPp->PSTnhv[1U] 
                                                            >> 0x18U))))))) 
                               << 0x18U));
            vlTOPp->PSDJLI = ((0xffffff00ffffffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSVF8q))) 
                                                     & vlTOPp->PSTnhv[2U]) 
                                                    | ((- (IData)((IData)(vlTOPp->PSvGUY))) 
                                                       & ((vlTOPp->PSTnhv[3U] 
                                                           << 0x18U) 
                                                          | (vlTOPp->PSTnhv[2U] 
                                                             >> 8U)))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSvlAK))) 
                                                      & ((vlTOPp->PSTnhv[3U] 
                                                          << 0x10U) 
                                                         | (vlTOPp->PSTnhv[2U] 
                                                            >> 0x10U))))))) 
                               << 0x20U));
            vlTOPp->PSDJLI = ((0xffff00ffffffffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSoA1J))) 
                                                     & ((vlTOPp->PSTnhv[3U] 
                                                         << 0x18U) 
                                                        | (vlTOPp->PSTnhv[2U] 
                                                           >> 8U))) 
                                                    | ((- (IData)((IData)(vlTOPp->PSPyq3))) 
                                                       & ((vlTOPp->PSTnhv[3U] 
                                                           << 0x10U) 
                                                          | (vlTOPp->PSTnhv[2U] 
                                                             >> 0x10U)))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSHEz4))) 
                                                      & ((vlTOPp->PSTnhv[3U] 
                                                          << 8U) 
                                                         | (vlTOPp->PSTnhv[2U] 
                                                            >> 0x18U))))))) 
                               << 0x28U));
            vlTOPp->PSDJLI = ((0xff00ffffffffffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSVF8q))) 
                                                     & vlTOPp->PSTnhv[3U]) 
                                                    | ((- (IData)((IData)(vlTOPp->PSvGUY))) 
                                                       & (vlTOPp->PSTnhv[3U] 
                                                          >> 8U))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSvlAK))) 
                                                      & (vlTOPp->PSTnhv[3U] 
                                                         >> 0x10U)))))) 
                               << 0x30U));
            vlTOPp->PSDJLI = ((0xffffffffffffffULL 
                               & vlTOPp->PSDJLI) | 
                              ((QData)((IData)((0xffU 
                                                & ((((- (IData)((IData)(vlTOPp->PSoA1J))) 
                                                     & (vlTOPp->PSTnhv[3U] 
                                                        >> 8U)) 
                                                    | ((- (IData)((IData)(vlTOPp->PSPyq3))) 
                                                       & (vlTOPp->PSTnhv[3U] 
                                                          >> 0x10U))) 
                                                   | ((- (IData)((IData)(vlTOPp->PSHEz4))) 
                                                      & (vlTOPp->PSTnhv[3U] 
                                                         >> 0x18U)))))) 
                               << 0x38U));
            vlTOPp->PSQvvB = vlTOPp->PSDJLI;
            vlTOPp->PStzlh = vlTOPp->PSQvvB;
        } else {
            vlTOPp->PStzlh = vlTOPp->PSxnBA;
        }
    } else {
        vlTOPp->PStzlh = ((1U & (IData)((vlTOPp->PSgGSt 
                                         >> 0x10U)))
                           ? vlTOPp->PSBUp7 : 0ULL);
    }
    vlTOPp->PSadJb = ((1U & (IData)((vlTOPp->PS9O7F 
                                     >> 0xaU))) ? vlTOPp->PSlgOQ
                       : (QData)((IData)(((1U & vlTOPp->PSkRBo)
                                           ? (IData)(
                                                     (vlTOPp->PSlgOQ 
                                                      >> 0x20U))
                                           : (IData)(vlTOPp->PSlgOQ)))));
    vlTOPp->PSARDA = ((1U & (IData)((vlTOPp->PSgGSt 
                                     >> 5U))) ? ((1U 
                                                  & (IData)(
                                                            (vlTOPp->PSgGSt 
                                                             >> 4U)))
                                                  ? vlTOPp->PSadJb
                                                  : vlTOPp->PSxnBA)
                       : ((1U & (IData)((vlTOPp->PSgGSt 
                                         >> 4U))) ? (QData)((IData)(
                                                                    (vlTOPp->PSuviw 
                                                                     >> 0x20U)))
                           : 0ULL));
    if ((1U & (IData)((vlTOPp->PS9O7F >> 0x12U)))) {
        if ((1U & (IData)((vlTOPp->PS9O7F >> 0xaU)))) {
            vlTOPp->PSM2uE[0U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[1U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x20U)));
            vlTOPp->PSM2uE[2U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x10U)));
            vlTOPp->PSM2uE[3U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x30U)));
        } else {
            vlTOPp->PSM2uE[0U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[1U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[2U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[3U] = (0xffffU & (IData)(vlTOPp->PSARDA));
        }
    } else {
        if ((1U & (IData)((vlTOPp->PS9O7F >> 0xaU)))) {
            vlTOPp->PSM2uE[0U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[1U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x10U)));
            vlTOPp->PSM2uE[2U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x20U)));
            vlTOPp->PSM2uE[3U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x30U)));
        } else {
            vlTOPp->PSM2uE[0U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[1U] = (0xffffU & (IData)(vlTOPp->PSARDA));
            vlTOPp->PSM2uE[2U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x10U)));
            vlTOPp->PSM2uE[3U] = (0xffffU & (IData)(
                                                    (vlTOPp->PSARDA 
                                                     >> 0x10U)));
        }
    }
    vlTOPp->PS9BAk[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xfU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSXWiA
                                          [0U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSXWiA
                                      [0U] >> 8U)));
    vlTOPp->PS9BAk[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSXWiA
                                           [0U] << 1U))) 
                          | (0xffU & vlTOPp->PSXWiA
                             [0U]));
    vlTOPp->PSZwND[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xdU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSM2uE
                                          [0U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSM2uE
                                      [0U] >> 8U)));
    vlTOPp->PSZwND[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSM2uE
                                           [0U] << 1U))) 
                          | (0xffU & vlTOPp->PSM2uE
                             [0U]));
    vlTOPp->PSBQBr = ((2U == vlTOPp->PSctA0[0U]) ? 
                      (0xfU & (IData)(vlTOPp->PSBOlZ))
                       : 0U);
    vlTOPp->PS9Ats[0U] = ((- (IData)((1U & (IData)(vlTOPp->PSBQBr)))) 
                          & vlTOPp->PSZwND[0U]);
    vlTOPp->PS9Ats[1U] = ((- (IData)((1U & ((IData)(vlTOPp->PSBQBr) 
                                            >> 1U)))) 
                          & vlTOPp->PSZwND[0U]);
    vlTOPp->PS9Ats[2U] = ((- (IData)((1U & ((IData)(vlTOPp->PSBQBr) 
                                            >> 2U)))) 
                          & vlTOPp->PSZwND[1U]);
    vlTOPp->PS9Ats[3U] = ((- (IData)((1U & ((IData)(vlTOPp->PSBQBr) 
                                            >> 3U)))) 
                          & vlTOPp->PSZwND[1U]);
    vlTOPp->PSgEVg[0U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9BAk
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9Ats
                                                                  [0U]))));
    vlTOPp->PSgEVg[1U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9BAk
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9Ats
                                                                  [1U]))));
    vlTOPp->PSgEVg[2U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9BAk
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9Ats
                                                                  [2U]))));
    vlTOPp->PSgEVg[3U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9BAk
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9Ats
                                                                  [3U]))));
    vlTOPp->PSohXP[0U] = vlTOPp->PSBlnK[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][0U];
    vlTOPp->PSohXP[1U] = vlTOPp->PSBlnK[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][1U];
    vlTOPp->PSohXP[2U] = vlTOPp->PSBlnK[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][2U];
    vlTOPp->PSohXP[3U] = vlTOPp->PSBlnK[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][3U];
    vlTOPp->PSDdIe[0U] = (IData)((((QData)((IData)(
                                                   (0x7ffffffU 
                                                    & (((vlTOPp->PSohXP[1U] 
                                                         << 5U) 
                                                        | (vlTOPp->PSohXP[0U] 
                                                           >> 0x1bU)) 
                                                       + 
                                                       VL_EXTENDS_II(27,18, 
                                                                     vlTOPp->PSgEVg
                                                                     [1U]))))) 
                                   << 0x1bU) | (QData)((IData)(
                                                               (0x7ffffffU 
                                                                & (vlTOPp->PSohXP[0U] 
                                                                   + 
                                                                   VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSgEVg
                                                                                [0U])))))));
    vlTOPp->PSDdIe[1U] = ((0xffc00000U & ((((vlTOPp->PSohXP[2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSohXP[1U] 
                                               >> 0x16U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSgEVg
                                                           [2U])) 
                                          << 0x16U)) 
                          | (IData)(((((QData)((IData)(
                                                       (0x7ffffffU 
                                                        & (((vlTOPp->PSohXP[1U] 
                                                             << 5U) 
                                                            | (vlTOPp->PSohXP[0U] 
                                                               >> 0x1bU)) 
                                                           + 
                                                           VL_EXTENDS_II(27,18, 
                                                                         vlTOPp->PSgEVg
                                                                         [1U]))))) 
                                       << 0x1bU) | (QData)((IData)(
                                                                   (0x7ffffffU 
                                                                    & (vlTOPp->PSohXP[0U] 
                                                                       + 
                                                                       VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSgEVg
                                                                                [0U])))))) 
                                     >> 0x20U)));
    vlTOPp->PSDdIe[2U] = ((0xfffe0000U & ((((vlTOPp->PSohXP[3U] 
                                             << 0xfU) 
                                            | (vlTOPp->PSohXP[2U] 
                                               >> 0x11U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSgEVg
                                                           [3U])) 
                                          << 0x11U)) 
                          | (0x1ffffU & ((((vlTOPp->PSohXP[2U] 
                                            << 0xaU) 
                                           | (vlTOPp->PSohXP[1U] 
                                              >> 0x16U)) 
                                          + VL_EXTENDS_II(27,18, 
                                                          vlTOPp->PSgEVg
                                                          [2U])) 
                                         >> 0xaU)));
    vlTOPp->PSDdIe[3U] = (0xfffU & ((((vlTOPp->PSohXP[3U] 
                                       << 0xfU) | (
                                                   vlTOPp->PSohXP[2U] 
                                                   >> 0x11U)) 
                                     + VL_EXTENDS_II(27,18, 
                                                     vlTOPp->PSgEVg
                                                     [3U])) 
                                    >> 0xfU));
    vlTOPp->PSWGUw[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xfU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSXWiA
                                          [1U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSXWiA
                                      [1U] >> 8U)));
    vlTOPp->PSWGUw[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSXWiA
                                           [1U] << 1U))) 
                          | (0xffU & vlTOPp->PSXWiA
                             [1U]));
    vlTOPp->PS8GjL[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xdU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSM2uE
                                          [1U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSM2uE
                                      [1U] >> 8U)));
    vlTOPp->PS8GjL[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSM2uE
                                           [1U] << 1U))) 
                          | (0xffU & vlTOPp->PSM2uE
                             [1U]));
    vlTOPp->PS3t72 = ((2U == vlTOPp->PSctA0[1U]) ? 
                      (0xfU & ((IData)(vlTOPp->PSBOlZ) 
                               >> 4U)) : 0U);
    vlTOPp->PSPwPS[0U] = ((- (IData)((1U & (IData)(vlTOPp->PS3t72)))) 
                          & vlTOPp->PS8GjL[0U]);
    vlTOPp->PSPwPS[1U] = ((- (IData)((1U & ((IData)(vlTOPp->PS3t72) 
                                            >> 1U)))) 
                          & vlTOPp->PS8GjL[0U]);
    vlTOPp->PSPwPS[2U] = ((- (IData)((1U & ((IData)(vlTOPp->PS3t72) 
                                            >> 2U)))) 
                          & vlTOPp->PS8GjL[1U]);
    vlTOPp->PSPwPS[3U] = ((- (IData)((1U & ((IData)(vlTOPp->PS3t72) 
                                            >> 3U)))) 
                          & vlTOPp->PS8GjL[1U]);
    vlTOPp->PStE0V[0U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSWGUw
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSPwPS
                                                                  [0U]))));
    vlTOPp->PStE0V[1U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSWGUw
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSPwPS
                                                                  [1U]))));
    vlTOPp->PStE0V[2U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSWGUw
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSPwPS
                                                                  [2U]))));
    vlTOPp->PStE0V[3U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSWGUw
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSPwPS
                                                                  [3U]))));
    vlTOPp->PSVuKE[0U] = vlTOPp->PSSjDU[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][0U];
    vlTOPp->PSVuKE[1U] = vlTOPp->PSSjDU[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][1U];
    vlTOPp->PSVuKE[2U] = vlTOPp->PSSjDU[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][2U];
    vlTOPp->PSVuKE[3U] = vlTOPp->PSSjDU[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][3U];
    vlTOPp->PSzMBW[0U] = (IData)((((QData)((IData)(
                                                   (0x7ffffffU 
                                                    & (((vlTOPp->PSVuKE[1U] 
                                                         << 5U) 
                                                        | (vlTOPp->PSVuKE[0U] 
                                                           >> 0x1bU)) 
                                                       + 
                                                       VL_EXTENDS_II(27,18, 
                                                                     vlTOPp->PStE0V
                                                                     [1U]))))) 
                                   << 0x1bU) | (QData)((IData)(
                                                               (0x7ffffffU 
                                                                & (vlTOPp->PSVuKE[0U] 
                                                                   + 
                                                                   VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PStE0V
                                                                                [0U])))))));
    vlTOPp->PSzMBW[1U] = ((0xffc00000U & ((((vlTOPp->PSVuKE[2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSVuKE[1U] 
                                               >> 0x16U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PStE0V
                                                           [2U])) 
                                          << 0x16U)) 
                          | (IData)(((((QData)((IData)(
                                                       (0x7ffffffU 
                                                        & (((vlTOPp->PSVuKE[1U] 
                                                             << 5U) 
                                                            | (vlTOPp->PSVuKE[0U] 
                                                               >> 0x1bU)) 
                                                           + 
                                                           VL_EXTENDS_II(27,18, 
                                                                         vlTOPp->PStE0V
                                                                         [1U]))))) 
                                       << 0x1bU) | (QData)((IData)(
                                                                   (0x7ffffffU 
                                                                    & (vlTOPp->PSVuKE[0U] 
                                                                       + 
                                                                       VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PStE0V
                                                                                [0U])))))) 
                                     >> 0x20U)));
    vlTOPp->PSzMBW[2U] = ((0xfffe0000U & ((((vlTOPp->PSVuKE[3U] 
                                             << 0xfU) 
                                            | (vlTOPp->PSVuKE[2U] 
                                               >> 0x11U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PStE0V
                                                           [3U])) 
                                          << 0x11U)) 
                          | (0x1ffffU & ((((vlTOPp->PSVuKE[2U] 
                                            << 0xaU) 
                                           | (vlTOPp->PSVuKE[1U] 
                                              >> 0x16U)) 
                                          + VL_EXTENDS_II(27,18, 
                                                          vlTOPp->PStE0V
                                                          [2U])) 
                                         >> 0xaU)));
    vlTOPp->PSzMBW[3U] = (0xfffU & ((((vlTOPp->PSVuKE[3U] 
                                       << 0xfU) | (
                                                   vlTOPp->PSVuKE[2U] 
                                                   >> 0x11U)) 
                                     + VL_EXTENDS_II(27,18, 
                                                     vlTOPp->PStE0V
                                                     [3U])) 
                                    >> 0xfU));
    vlTOPp->PSytNo[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xfU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSXWiA
                                          [2U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSXWiA
                                      [2U] >> 8U)));
    vlTOPp->PSytNo[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSXWiA
                                           [2U] << 1U))) 
                          | (0xffU & vlTOPp->PSXWiA
                             [2U]));
    vlTOPp->PSuKor[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xdU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSM2uE
                                          [2U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSM2uE
                                      [2U] >> 8U)));
    vlTOPp->PSuKor[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSM2uE
                                           [2U] << 1U))) 
                          | (0xffU & vlTOPp->PSM2uE
                             [2U]));
    vlTOPp->PSAAvn = ((2U == vlTOPp->PSctA0[2U]) ? 
                      (0xfU & ((IData)(vlTOPp->PSBOlZ) 
                               >> 8U)) : 0U);
    vlTOPp->PSl6IP[0U] = ((- (IData)((1U & (IData)(vlTOPp->PSAAvn)))) 
                          & vlTOPp->PSuKor[0U]);
    vlTOPp->PSl6IP[1U] = ((- (IData)((1U & ((IData)(vlTOPp->PSAAvn) 
                                            >> 1U)))) 
                          & vlTOPp->PSuKor[0U]);
    vlTOPp->PSl6IP[2U] = ((- (IData)((1U & ((IData)(vlTOPp->PSAAvn) 
                                            >> 2U)))) 
                          & vlTOPp->PSuKor[1U]);
    vlTOPp->PSl6IP[3U] = ((- (IData)((1U & ((IData)(vlTOPp->PSAAvn) 
                                            >> 3U)))) 
                          & vlTOPp->PSuKor[1U]);
    vlTOPp->PSI1Gv[0U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSytNo
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSl6IP
                                                                  [0U]))));
    vlTOPp->PSI1Gv[1U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSytNo
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSl6IP
                                                                  [1U]))));
    vlTOPp->PSI1Gv[2U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSytNo
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSl6IP
                                                                  [2U]))));
    vlTOPp->PSI1Gv[3U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSytNo
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSl6IP
                                                                  [3U]))));
    vlTOPp->PSNpB0[0U] = vlTOPp->PS6kKV[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][0U];
    vlTOPp->PSNpB0[1U] = vlTOPp->PS6kKV[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][1U];
    vlTOPp->PSNpB0[2U] = vlTOPp->PS6kKV[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][2U];
    vlTOPp->PSNpB0[3U] = vlTOPp->PS6kKV[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][3U];
    vlTOPp->PSNdcx[0U] = (IData)((((QData)((IData)(
                                                   (0x7ffffffU 
                                                    & (((vlTOPp->PSNpB0[1U] 
                                                         << 5U) 
                                                        | (vlTOPp->PSNpB0[0U] 
                                                           >> 0x1bU)) 
                                                       + 
                                                       VL_EXTENDS_II(27,18, 
                                                                     vlTOPp->PSI1Gv
                                                                     [1U]))))) 
                                   << 0x1bU) | (QData)((IData)(
                                                               (0x7ffffffU 
                                                                & (vlTOPp->PSNpB0[0U] 
                                                                   + 
                                                                   VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSI1Gv
                                                                                [0U])))))));
    vlTOPp->PSNdcx[1U] = ((0xffc00000U & ((((vlTOPp->PSNpB0[2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSNpB0[1U] 
                                               >> 0x16U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSI1Gv
                                                           [2U])) 
                                          << 0x16U)) 
                          | (IData)(((((QData)((IData)(
                                                       (0x7ffffffU 
                                                        & (((vlTOPp->PSNpB0[1U] 
                                                             << 5U) 
                                                            | (vlTOPp->PSNpB0[0U] 
                                                               >> 0x1bU)) 
                                                           + 
                                                           VL_EXTENDS_II(27,18, 
                                                                         vlTOPp->PSI1Gv
                                                                         [1U]))))) 
                                       << 0x1bU) | (QData)((IData)(
                                                                   (0x7ffffffU 
                                                                    & (vlTOPp->PSNpB0[0U] 
                                                                       + 
                                                                       VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSI1Gv
                                                                                [0U])))))) 
                                     >> 0x20U)));
    vlTOPp->PSNdcx[2U] = ((0xfffe0000U & ((((vlTOPp->PSNpB0[3U] 
                                             << 0xfU) 
                                            | (vlTOPp->PSNpB0[2U] 
                                               >> 0x11U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSI1Gv
                                                           [3U])) 
                                          << 0x11U)) 
                          | (0x1ffffU & ((((vlTOPp->PSNpB0[2U] 
                                            << 0xaU) 
                                           | (vlTOPp->PSNpB0[1U] 
                                              >> 0x16U)) 
                                          + VL_EXTENDS_II(27,18, 
                                                          vlTOPp->PSI1Gv
                                                          [2U])) 
                                         >> 0xaU)));
    vlTOPp->PSNdcx[3U] = (0xfffU & ((((vlTOPp->PSNpB0[3U] 
                                       << 0xfU) | (
                                                   vlTOPp->PSNpB0[2U] 
                                                   >> 0x11U)) 
                                     + VL_EXTENDS_II(27,18, 
                                                     vlTOPp->PSI1Gv
                                                     [3U])) 
                                    >> 0xfU));
    vlTOPp->PS9GIq[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xfU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSXWiA
                                          [3U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSXWiA
                                      [3U] >> 8U)));
    vlTOPp->PS9GIq[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xfU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSXWiA
                                           [3U] << 1U))) 
                          | (0xffU & vlTOPp->PSXWiA
                             [3U]));
    vlTOPp->PSlto3[1U] = ((0x1ffff00U & ((((3U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           | (2U == 
                                              (3U & (IData)(
                                                            (vlTOPp->PS9O7F 
                                                             >> 0xdU))))) 
                                          << 8U) & 
                                         (vlTOPp->PSM2uE
                                          [3U] >> 7U))) 
                          | (0xffU & (vlTOPp->PSM2uE
                                      [3U] >> 8U)));
    vlTOPp->PSlto3[0U] = ((0xffffff00U & (((2U == (3U 
                                                   & (IData)(
                                                             (vlTOPp->PS9O7F 
                                                              >> 0xdU)))) 
                                           << 8U) & 
                                          (vlTOPp->PSM2uE
                                           [3U] << 1U))) 
                          | (0xffU & vlTOPp->PSM2uE
                             [3U]));
    vlTOPp->PScm90 = ((2U == vlTOPp->PSctA0[3U]) ? 
                      (0xfU & ((IData)(vlTOPp->PSBOlZ) 
                               >> 0xcU)) : 0U);
    vlTOPp->PSHvcv[0U] = ((- (IData)((1U & (IData)(vlTOPp->PScm90)))) 
                          & vlTOPp->PSlto3[0U]);
    vlTOPp->PSHvcv[1U] = ((- (IData)((1U & ((IData)(vlTOPp->PScm90) 
                                            >> 1U)))) 
                          & vlTOPp->PSlto3[0U]);
    vlTOPp->PSHvcv[2U] = ((- (IData)((1U & ((IData)(vlTOPp->PScm90) 
                                            >> 2U)))) 
                          & vlTOPp->PSlto3[1U]);
    vlTOPp->PSHvcv[3U] = ((- (IData)((1U & ((IData)(vlTOPp->PScm90) 
                                            >> 3U)))) 
                          & vlTOPp->PSlto3[1U]);
    vlTOPp->PSppCk[0U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9GIq
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSHvcv
                                                                  [0U]))));
    vlTOPp->PSppCk[1U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9GIq
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSHvcv
                                                                  [1U]))));
    vlTOPp->PSppCk[2U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9GIq
                                                                  [0U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSHvcv
                                                                  [2U]))));
    vlTOPp->PSppCk[3U] = (0x3ffffU & VL_MULS_III(18,18,18, 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PS9GIq
                                                                  [1U])), 
                                                 (0x3ffffU 
                                                  & VL_EXTENDS_II(18,9, 
                                                                  vlTOPp->PSHvcv
                                                                  [3U]))));
    vlTOPp->PSdCNN[0U] = vlTOPp->PS5y7A[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][0U];
    vlTOPp->PSdCNN[1U] = vlTOPp->PS5y7A[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][1U];
    vlTOPp->PSdCNN[2U] = vlTOPp->PS5y7A[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][2U];
    vlTOPp->PSdCNN[3U] = vlTOPp->PS5y7A[(3U & (vlTOPp->PSkRBo 
                                               >> 0x16U))][3U];
    vlTOPp->PSnC35[0U] = (IData)((((QData)((IData)(
                                                   (0x7ffffffU 
                                                    & (((vlTOPp->PSdCNN[1U] 
                                                         << 5U) 
                                                        | (vlTOPp->PSdCNN[0U] 
                                                           >> 0x1bU)) 
                                                       + 
                                                       VL_EXTENDS_II(27,18, 
                                                                     vlTOPp->PSppCk
                                                                     [1U]))))) 
                                   << 0x1bU) | (QData)((IData)(
                                                               (0x7ffffffU 
                                                                & (vlTOPp->PSdCNN[0U] 
                                                                   + 
                                                                   VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSppCk
                                                                                [0U])))))));
    vlTOPp->PSnC35[1U] = ((0xffc00000U & ((((vlTOPp->PSdCNN[2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSdCNN[1U] 
                                               >> 0x16U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSppCk
                                                           [2U])) 
                                          << 0x16U)) 
                          | (IData)(((((QData)((IData)(
                                                       (0x7ffffffU 
                                                        & (((vlTOPp->PSdCNN[1U] 
                                                             << 5U) 
                                                            | (vlTOPp->PSdCNN[0U] 
                                                               >> 0x1bU)) 
                                                           + 
                                                           VL_EXTENDS_II(27,18, 
                                                                         vlTOPp->PSppCk
                                                                         [1U]))))) 
                                       << 0x1bU) | (QData)((IData)(
                                                                   (0x7ffffffU 
                                                                    & (vlTOPp->PSdCNN[0U] 
                                                                       + 
                                                                       VL_EXTENDS_II(27,18, 
                                                                                vlTOPp->PSppCk
                                                                                [0U])))))) 
                                     >> 0x20U)));
    vlTOPp->PSnC35[2U] = ((0xfffe0000U & ((((vlTOPp->PSdCNN[3U] 
                                             << 0xfU) 
                                            | (vlTOPp->PSdCNN[2U] 
                                               >> 0x11U)) 
                                           + VL_EXTENDS_II(27,18, 
                                                           vlTOPp->PSppCk
                                                           [3U])) 
                                          << 0x11U)) 
                          | (0x1ffffU & ((((vlTOPp->PSdCNN[2U] 
                                            << 0xaU) 
                                           | (vlTOPp->PSdCNN[1U] 
                                              >> 0x16U)) 
                                          + VL_EXTENDS_II(27,18, 
                                                          vlTOPp->PSppCk
                                                          [2U])) 
                                         >> 0xaU)));
    vlTOPp->PSnC35[3U] = (0xfffU & ((((vlTOPp->PSdCNN[3U] 
                                       << 0xfU) | (
                                                   vlTOPp->PSdCNN[2U] 
                                                   >> 0x11U)) 
                                     + VL_EXTENDS_II(27,18, 
                                                     vlTOPp->PSppCk
                                                     [3U])) 
                                    >> 0xfU));
    vlTOPp->PSwX2i[0U][0U] = vlTOPp->PSohXP[0U];
    vlTOPp->PSwX2i[0U][1U] = vlTOPp->PSohXP[1U];
    vlTOPp->PSwX2i[0U][2U] = vlTOPp->PSohXP[2U];
    vlTOPp->PSwX2i[0U][3U] = vlTOPp->PSohXP[3U];
    vlTOPp->PSwX2i[1U][0U] = vlTOPp->PSVuKE[0U];
    vlTOPp->PSwX2i[1U][1U] = vlTOPp->PSVuKE[1U];
    vlTOPp->PSwX2i[1U][2U] = vlTOPp->PSVuKE[2U];
    vlTOPp->PSwX2i[1U][3U] = vlTOPp->PSVuKE[3U];
    vlTOPp->PSwX2i[2U][0U] = vlTOPp->PSNpB0[0U];
    vlTOPp->PSwX2i[2U][1U] = vlTOPp->PSNpB0[1U];
    vlTOPp->PSwX2i[2U][2U] = vlTOPp->PSNpB0[2U];
    vlTOPp->PSwX2i[2U][3U] = vlTOPp->PSNpB0[3U];
    vlTOPp->PSwX2i[3U][0U] = vlTOPp->PSdCNN[0U];
    vlTOPp->PSwX2i[3U][1U] = vlTOPp->PSdCNN[1U];
    vlTOPp->PSwX2i[3U][2U] = vlTOPp->PSdCNN[2U];
    vlTOPp->PSwX2i[3U][3U] = vlTOPp->PSdCNN[3U];
    vlTOPp->PSpEfY[3U] = (0x7ffffffU & ((- (IData)((IData)(vlTOPp->PSdexP))) 
                                        & ((vlTOPp->PSwX2i
                                            [0U][3U] 
                                            << 0xfU) 
                                           | (vlTOPp->PSwX2i
                                              [0U][2U] 
                                              >> 0x11U))));
    vlTOPp->PSpEfY[2U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSCNEK) 
                                                         >> 3U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [0U][3U] 
                                              << 0xfU) 
                                             | (vlTOPp->PSwX2i
                                                [0U][2U] 
                                                >> 0x11U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSCNEK) 
                                                           >> 2U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [0U][2U] 
                                                << 0xaU) 
                                               | (vlTOPp->PSwX2i
                                                  [0U][1U] 
                                                  >> 0x16U)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSCNEK) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [0U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [0U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSpEfY[1U] = (0x7ffffffU & (((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSdeqH) 
                                                        >> 2U)))) 
                                         & ((vlTOPp->PSwX2i
                                             [0U][2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSwX2i
                                               [0U][1U] 
                                               >> 0x16U))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSdeqH) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [0U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [0U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSpEfY[0U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSMNgS) 
                                                         >> 2U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [0U][2U] 
                                              << 0xaU) 
                                             | (vlTOPp->PSwX2i
                                                [0U][1U] 
                                                >> 0x16U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSMNgS) 
                                                           >> 1U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [0U][1U] 
                                                << 5U) 
                                               | (vlTOPp->PSwX2i
                                                  [0U][0U] 
                                                  >> 0x1bU)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PSMNgS)))) 
                                           & vlTOPp->PSwX2i
                                           [0U][0U])));
    vlTOPp->PS7rZC = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSpEfY
                                                 [0U] 
                                                 >> 0x1aU));
    vlTOPp->PSUQ2p = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSpEfY
                                                 [2U] 
                                                 >> 0x1aU));
    vlTOPp->PSYpCy = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSpEfY
                                                 [1U] 
                                                 >> 0x1aU));
    vlTOPp->PSDVPX = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSpEfY
                                                 [3U] 
                                                 >> 0x1aU));
    vlTOPp->PSZQpd[0U] = (IData)((((QData)((IData)(
                                                   (0xfffffffU 
                                                    & ((((IData)(vlTOPp->PSYpCy) 
                                                         << 0x1bU) 
                                                        | vlTOPp->PSpEfY
                                                        [1U]) 
                                                       + 
                                                       ((0xff80000U 
                                                         & ((- (IData)((IData)(vlTOPp->PS7rZC))) 
                                                            << 0x13U)) 
                                                        | (0x7ffffU 
                                                           & (vlTOPp->PSpEfY
                                                              [0U] 
                                                              >> 8U))))))) 
                                   << 8U) | (QData)((IData)(
                                                            (0xffU 
                                                             & vlTOPp->PSpEfY
                                                             [0U])))));
    vlTOPp->PSZQpd[1U] = ((0xfffffff0U & vlTOPp->PSZQpd[1U]) 
                          | (IData)(((((QData)((IData)(
                                                       (0xfffffffU 
                                                        & ((((IData)(vlTOPp->PSYpCy) 
                                                             << 0x1bU) 
                                                            | vlTOPp->PSpEfY
                                                            [1U]) 
                                                           + 
                                                           ((0xff80000U 
                                                             & ((- (IData)((IData)(vlTOPp->PS7rZC))) 
                                                                << 0x13U)) 
                                                            | (0x7ffffU 
                                                               & (vlTOPp->PSpEfY
                                                                  [0U] 
                                                                  >> 8U))))))) 
                                       << 8U) | (QData)((IData)(
                                                                (0xffU 
                                                                 & vlTOPp->PSpEfY
                                                                 [0U])))) 
                                     >> 0x20U)));
    vlTOPp->PSZQpd[1U] = ((0xfU & vlTOPp->PSZQpd[1U]) 
                          | (0xfffffff0U & ((IData)(
                                                    (((QData)((IData)(
                                                                      (0xfffffffU 
                                                                       & ((((IData)(vlTOPp->PSDVPX) 
                                                                            << 0x1bU) 
                                                                           | vlTOPp->PSpEfY
                                                                           [3U]) 
                                                                          + 
                                                                          ((0xff80000U 
                                                                            & ((- (IData)((IData)(vlTOPp->PSUQ2p))) 
                                                                               << 0x13U)) 
                                                                           | (0x7ffffU 
                                                                              & (vlTOPp->PSpEfY
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                      << 8U) 
                                                     | (QData)((IData)(
                                                                       (0xffU 
                                                                        & vlTOPp->PSpEfY
                                                                        [2U]))))) 
                                            << 4U)));
    vlTOPp->PSZQpd[2U] = ((0xfU & ((IData)((((QData)((IData)(
                                                             (0xfffffffU 
                                                              & ((((IData)(vlTOPp->PSDVPX) 
                                                                   << 0x1bU) 
                                                                  | vlTOPp->PSpEfY
                                                                  [3U]) 
                                                                 + 
                                                                 ((0xff80000U 
                                                                   & ((- (IData)((IData)(vlTOPp->PSUQ2p))) 
                                                                      << 0x13U)) 
                                                                  | (0x7ffffU 
                                                                     & (vlTOPp->PSpEfY
                                                                        [2U] 
                                                                        >> 8U))))))) 
                                             << 8U) 
                                            | (QData)((IData)(
                                                              (0xffU 
                                                               & vlTOPp->PSpEfY
                                                               [2U]))))) 
                                   >> 0x1cU)) | (0xfffffff0U 
                                                 & ((IData)(
                                                            ((((QData)((IData)(
                                                                               (0xfffffffU 
                                                                                & ((((IData)(vlTOPp->PSDVPX) 
                                                                                << 0x1bU) 
                                                                                | vlTOPp->PSpEfY
                                                                                [3U]) 
                                                                                + 
                                                                                ((0xff80000U 
                                                                                & ((- (IData)((IData)(vlTOPp->PSUQ2p))) 
                                                                                << 0x13U)) 
                                                                                | (0x7ffffU 
                                                                                & (vlTOPp->PSpEfY
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                               << 8U) 
                                                              | (QData)((IData)(
                                                                                (0xffU 
                                                                                & vlTOPp->PSpEfY
                                                                                [2U])))) 
                                                             >> 0x20U)) 
                                                    << 4U)));
    vlTOPp->PSPYai[3U] = (0x7ffffffU & ((- (IData)((IData)(vlTOPp->PSr4Yb))) 
                                        & ((vlTOPp->PSwX2i
                                            [1U][3U] 
                                            << 0xfU) 
                                           | (vlTOPp->PSwX2i
                                              [1U][2U] 
                                              >> 0x11U))));
    vlTOPp->PSPYai[2U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSuaB6) 
                                                         >> 3U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [1U][3U] 
                                              << 0xfU) 
                                             | (vlTOPp->PSwX2i
                                                [1U][2U] 
                                                >> 0x11U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSuaB6) 
                                                           >> 2U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [1U][2U] 
                                                << 0xaU) 
                                               | (vlTOPp->PSwX2i
                                                  [1U][1U] 
                                                  >> 0x16U)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSuaB6) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [1U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [1U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSPYai[1U] = (0x7ffffffU & (((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSnipo) 
                                                        >> 2U)))) 
                                         & ((vlTOPp->PSwX2i
                                             [1U][2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSwX2i
                                               [1U][1U] 
                                               >> 0x16U))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSnipo) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [1U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [1U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSPYai[0U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PS9kUw) 
                                                         >> 2U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [1U][2U] 
                                              << 0xaU) 
                                             | (vlTOPp->PSwX2i
                                                [1U][1U] 
                                                >> 0x16U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PS9kUw) 
                                                           >> 1U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [1U][1U] 
                                                << 5U) 
                                               | (vlTOPp->PSwX2i
                                                  [1U][0U] 
                                                  >> 0x1bU)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PS9kUw)))) 
                                           & vlTOPp->PSwX2i
                                           [1U][0U])));
    vlTOPp->PSfn7o = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSPYai
                                                 [0U] 
                                                 >> 0x1aU));
    vlTOPp->PSuHr6 = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSPYai
                                                 [2U] 
                                                 >> 0x1aU));
    vlTOPp->PS8n2F = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSPYai
                                                 [1U] 
                                                 >> 0x1aU));
    vlTOPp->PSEnoe = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSPYai
                                                 [3U] 
                                                 >> 0x1aU));
    vlTOPp->PSjPOi[0U] = (IData)((((QData)((IData)(
                                                   (0xfffffffU 
                                                    & ((((IData)(vlTOPp->PS8n2F) 
                                                         << 0x1bU) 
                                                        | vlTOPp->PSPYai
                                                        [1U]) 
                                                       + 
                                                       ((0xff80000U 
                                                         & ((- (IData)((IData)(vlTOPp->PSfn7o))) 
                                                            << 0x13U)) 
                                                        | (0x7ffffU 
                                                           & (vlTOPp->PSPYai
                                                              [0U] 
                                                              >> 8U))))))) 
                                   << 8U) | (QData)((IData)(
                                                            (0xffU 
                                                             & vlTOPp->PSPYai
                                                             [0U])))));
    vlTOPp->PSjPOi[1U] = ((0xfffffff0U & vlTOPp->PSjPOi[1U]) 
                          | (IData)(((((QData)((IData)(
                                                       (0xfffffffU 
                                                        & ((((IData)(vlTOPp->PS8n2F) 
                                                             << 0x1bU) 
                                                            | vlTOPp->PSPYai
                                                            [1U]) 
                                                           + 
                                                           ((0xff80000U 
                                                             & ((- (IData)((IData)(vlTOPp->PSfn7o))) 
                                                                << 0x13U)) 
                                                            | (0x7ffffU 
                                                               & (vlTOPp->PSPYai
                                                                  [0U] 
                                                                  >> 8U))))))) 
                                       << 8U) | (QData)((IData)(
                                                                (0xffU 
                                                                 & vlTOPp->PSPYai
                                                                 [0U])))) 
                                     >> 0x20U)));
    vlTOPp->PSjPOi[1U] = ((0xfU & vlTOPp->PSjPOi[1U]) 
                          | (0xfffffff0U & ((IData)(
                                                    (((QData)((IData)(
                                                                      (0xfffffffU 
                                                                       & ((((IData)(vlTOPp->PSEnoe) 
                                                                            << 0x1bU) 
                                                                           | vlTOPp->PSPYai
                                                                           [3U]) 
                                                                          + 
                                                                          ((0xff80000U 
                                                                            & ((- (IData)((IData)(vlTOPp->PSuHr6))) 
                                                                               << 0x13U)) 
                                                                           | (0x7ffffU 
                                                                              & (vlTOPp->PSPYai
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                      << 8U) 
                                                     | (QData)((IData)(
                                                                       (0xffU 
                                                                        & vlTOPp->PSPYai
                                                                        [2U]))))) 
                                            << 4U)));
    vlTOPp->PSjPOi[2U] = ((0xfU & ((IData)((((QData)((IData)(
                                                             (0xfffffffU 
                                                              & ((((IData)(vlTOPp->PSEnoe) 
                                                                   << 0x1bU) 
                                                                  | vlTOPp->PSPYai
                                                                  [3U]) 
                                                                 + 
                                                                 ((0xff80000U 
                                                                   & ((- (IData)((IData)(vlTOPp->PSuHr6))) 
                                                                      << 0x13U)) 
                                                                  | (0x7ffffU 
                                                                     & (vlTOPp->PSPYai
                                                                        [2U] 
                                                                        >> 8U))))))) 
                                             << 8U) 
                                            | (QData)((IData)(
                                                              (0xffU 
                                                               & vlTOPp->PSPYai
                                                               [2U]))))) 
                                   >> 0x1cU)) | (0xfffffff0U 
                                                 & ((IData)(
                                                            ((((QData)((IData)(
                                                                               (0xfffffffU 
                                                                                & ((((IData)(vlTOPp->PSEnoe) 
                                                                                << 0x1bU) 
                                                                                | vlTOPp->PSPYai
                                                                                [3U]) 
                                                                                + 
                                                                                ((0xff80000U 
                                                                                & ((- (IData)((IData)(vlTOPp->PSuHr6))) 
                                                                                << 0x13U)) 
                                                                                | (0x7ffffU 
                                                                                & (vlTOPp->PSPYai
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                               << 8U) 
                                                              | (QData)((IData)(
                                                                                (0xffU 
                                                                                & vlTOPp->PSPYai
                                                                                [2U])))) 
                                                             >> 0x20U)) 
                                                    << 4U)));
    vlTOPp->PSGFAp[3U] = (0x7ffffffU & ((- (IData)((IData)(vlTOPp->PSbiBT))) 
                                        & ((vlTOPp->PSwX2i
                                            [2U][3U] 
                                            << 0xfU) 
                                           | (vlTOPp->PSwX2i
                                              [2U][2U] 
                                              >> 0x11U))));
    vlTOPp->PSGFAp[2U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PScA6b) 
                                                         >> 3U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [2U][3U] 
                                              << 0xfU) 
                                             | (vlTOPp->PSwX2i
                                                [2U][2U] 
                                                >> 0x11U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PScA6b) 
                                                           >> 2U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [2U][2U] 
                                                << 0xaU) 
                                               | (vlTOPp->PSwX2i
                                                  [2U][1U] 
                                                  >> 0x16U)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PScA6b) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [2U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [2U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSGFAp[1U] = (0x7ffffffU & (((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PShx8v) 
                                                        >> 2U)))) 
                                         & ((vlTOPp->PSwX2i
                                             [2U][2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSwX2i
                                               [2U][1U] 
                                               >> 0x16U))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PShx8v) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [2U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [2U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSGFAp[0U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSiyhc) 
                                                         >> 2U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [2U][2U] 
                                              << 0xaU) 
                                             | (vlTOPp->PSwX2i
                                                [2U][1U] 
                                                >> 0x16U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSiyhc) 
                                                           >> 1U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [2U][1U] 
                                                << 5U) 
                                               | (vlTOPp->PSwX2i
                                                  [2U][0U] 
                                                  >> 0x1bU)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PSiyhc)))) 
                                           & vlTOPp->PSwX2i
                                           [2U][0U])));
    vlTOPp->PSAaoP = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSGFAp
                                                 [0U] 
                                                 >> 0x1aU));
    vlTOPp->PSF9zV = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSGFAp
                                                 [2U] 
                                                 >> 0x1aU));
    vlTOPp->PSQBMk = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSGFAp
                                                 [1U] 
                                                 >> 0x1aU));
    vlTOPp->PSe1l8 = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSGFAp
                                                 [3U] 
                                                 >> 0x1aU));
    vlTOPp->PSKdle[0U] = (IData)((((QData)((IData)(
                                                   (0xfffffffU 
                                                    & ((((IData)(vlTOPp->PSQBMk) 
                                                         << 0x1bU) 
                                                        | vlTOPp->PSGFAp
                                                        [1U]) 
                                                       + 
                                                       ((0xff80000U 
                                                         & ((- (IData)((IData)(vlTOPp->PSAaoP))) 
                                                            << 0x13U)) 
                                                        | (0x7ffffU 
                                                           & (vlTOPp->PSGFAp
                                                              [0U] 
                                                              >> 8U))))))) 
                                   << 8U) | (QData)((IData)(
                                                            (0xffU 
                                                             & vlTOPp->PSGFAp
                                                             [0U])))));
    vlTOPp->PSKdle[1U] = ((0xfffffff0U & vlTOPp->PSKdle[1U]) 
                          | (IData)(((((QData)((IData)(
                                                       (0xfffffffU 
                                                        & ((((IData)(vlTOPp->PSQBMk) 
                                                             << 0x1bU) 
                                                            | vlTOPp->PSGFAp
                                                            [1U]) 
                                                           + 
                                                           ((0xff80000U 
                                                             & ((- (IData)((IData)(vlTOPp->PSAaoP))) 
                                                                << 0x13U)) 
                                                            | (0x7ffffU 
                                                               & (vlTOPp->PSGFAp
                                                                  [0U] 
                                                                  >> 8U))))))) 
                                       << 8U) | (QData)((IData)(
                                                                (0xffU 
                                                                 & vlTOPp->PSGFAp
                                                                 [0U])))) 
                                     >> 0x20U)));
    vlTOPp->PSKdle[1U] = ((0xfU & vlTOPp->PSKdle[1U]) 
                          | (0xfffffff0U & ((IData)(
                                                    (((QData)((IData)(
                                                                      (0xfffffffU 
                                                                       & ((((IData)(vlTOPp->PSe1l8) 
                                                                            << 0x1bU) 
                                                                           | vlTOPp->PSGFAp
                                                                           [3U]) 
                                                                          + 
                                                                          ((0xff80000U 
                                                                            & ((- (IData)((IData)(vlTOPp->PSF9zV))) 
                                                                               << 0x13U)) 
                                                                           | (0x7ffffU 
                                                                              & (vlTOPp->PSGFAp
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                      << 8U) 
                                                     | (QData)((IData)(
                                                                       (0xffU 
                                                                        & vlTOPp->PSGFAp
                                                                        [2U]))))) 
                                            << 4U)));
    vlTOPp->PSKdle[2U] = ((0xfU & ((IData)((((QData)((IData)(
                                                             (0xfffffffU 
                                                              & ((((IData)(vlTOPp->PSe1l8) 
                                                                   << 0x1bU) 
                                                                  | vlTOPp->PSGFAp
                                                                  [3U]) 
                                                                 + 
                                                                 ((0xff80000U 
                                                                   & ((- (IData)((IData)(vlTOPp->PSF9zV))) 
                                                                      << 0x13U)) 
                                                                  | (0x7ffffU 
                                                                     & (vlTOPp->PSGFAp
                                                                        [2U] 
                                                                        >> 8U))))))) 
                                             << 8U) 
                                            | (QData)((IData)(
                                                              (0xffU 
                                                               & vlTOPp->PSGFAp
                                                               [2U]))))) 
                                   >> 0x1cU)) | (0xfffffff0U 
                                                 & ((IData)(
                                                            ((((QData)((IData)(
                                                                               (0xfffffffU 
                                                                                & ((((IData)(vlTOPp->PSe1l8) 
                                                                                << 0x1bU) 
                                                                                | vlTOPp->PSGFAp
                                                                                [3U]) 
                                                                                + 
                                                                                ((0xff80000U 
                                                                                & ((- (IData)((IData)(vlTOPp->PSF9zV))) 
                                                                                << 0x13U)) 
                                                                                | (0x7ffffU 
                                                                                & (vlTOPp->PSGFAp
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                               << 8U) 
                                                              | (QData)((IData)(
                                                                                (0xffU 
                                                                                & vlTOPp->PSGFAp
                                                                                [2U])))) 
                                                             >> 0x20U)) 
                                                    << 4U)));
    vlTOPp->PSyyFe[3U] = (0x7ffffffU & ((- (IData)((IData)(vlTOPp->PS7wBP))) 
                                        & ((vlTOPp->PSwX2i
                                            [3U][3U] 
                                            << 0xfU) 
                                           | (vlTOPp->PSwX2i
                                              [3U][2U] 
                                              >> 0x11U))));
    vlTOPp->PSyyFe[2U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PSdXQ4) 
                                                         >> 3U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [3U][3U] 
                                              << 0xfU) 
                                             | (vlTOPp->PSwX2i
                                                [3U][2U] 
                                                >> 0x11U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSdXQ4) 
                                                           >> 2U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [3U][2U] 
                                                << 0xaU) 
                                               | (vlTOPp->PSwX2i
                                                  [3U][1U] 
                                                  >> 0x16U)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSdXQ4) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [3U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [3U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSyyFe[1U] = (0x7ffffffU & (((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PSMLQP) 
                                                        >> 2U)))) 
                                         & ((vlTOPp->PSwX2i
                                             [3U][2U] 
                                             << 0xaU) 
                                            | (vlTOPp->PSwX2i
                                               [3U][1U] 
                                               >> 0x16U))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlTOPp->PSMLQP) 
                                                          >> 1U)))) 
                                           & ((vlTOPp->PSwX2i
                                               [3U][1U] 
                                               << 5U) 
                                              | (vlTOPp->PSwX2i
                                                 [3U][0U] 
                                                 >> 0x1bU)))));
    vlTOPp->PSyyFe[0U] = (0x7ffffffU & ((((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlTOPp->PS1Cew) 
                                                         >> 2U)))) 
                                          & ((vlTOPp->PSwX2i
                                              [3U][2U] 
                                              << 0xaU) 
                                             | (vlTOPp->PSwX2i
                                                [3U][1U] 
                                                >> 0x16U))) 
                                         | ((- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PS1Cew) 
                                                           >> 1U)))) 
                                            & ((vlTOPp->PSwX2i
                                                [3U][1U] 
                                                << 5U) 
                                               | (vlTOPp->PSwX2i
                                                  [3U][0U] 
                                                  >> 0x1bU)))) 
                                        | ((- (IData)(
                                                      (1U 
                                                       & (IData)(vlTOPp->PS1Cew)))) 
                                           & vlTOPp->PSwX2i
                                           [3U][0U])));
    vlTOPp->PSJeIN = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSyyFe
                                                 [0U] 
                                                 >> 0x1aU));
    vlTOPp->PSVO7y = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSyyFe
                                                 [2U] 
                                                 >> 0x1aU));
    vlTOPp->PSVNnD = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSyyFe
                                                 [1U] 
                                                 >> 0x1aU));
    vlTOPp->PSPzFh = ((IData)(vlTOPp->PSB7Mx) & (vlTOPp->PSyyFe
                                                 [3U] 
                                                 >> 0x1aU));
    vlTOPp->PSmkTV[0U] = (IData)((((QData)((IData)(
                                                   (0xfffffffU 
                                                    & ((((IData)(vlTOPp->PSVNnD) 
                                                         << 0x1bU) 
                                                        | vlTOPp->PSyyFe
                                                        [1U]) 
                                                       + 
                                                       ((0xff80000U 
                                                         & ((- (IData)((IData)(vlTOPp->PSJeIN))) 
                                                            << 0x13U)) 
                                                        | (0x7ffffU 
                                                           & (vlTOPp->PSyyFe
                                                              [0U] 
                                                              >> 8U))))))) 
                                   << 8U) | (QData)((IData)(
                                                            (0xffU 
                                                             & vlTOPp->PSyyFe
                                                             [0U])))));
    vlTOPp->PSmkTV[1U] = ((0xfffffff0U & vlTOPp->PSmkTV[1U]) 
                          | (IData)(((((QData)((IData)(
                                                       (0xfffffffU 
                                                        & ((((IData)(vlTOPp->PSVNnD) 
                                                             << 0x1bU) 
                                                            | vlTOPp->PSyyFe
                                                            [1U]) 
                                                           + 
                                                           ((0xff80000U 
                                                             & ((- (IData)((IData)(vlTOPp->PSJeIN))) 
                                                                << 0x13U)) 
                                                            | (0x7ffffU 
                                                               & (vlTOPp->PSyyFe
                                                                  [0U] 
                                                                  >> 8U))))))) 
                                       << 8U) | (QData)((IData)(
                                                                (0xffU 
                                                                 & vlTOPp->PSyyFe
                                                                 [0U])))) 
                                     >> 0x20U)));
    vlTOPp->PSmkTV[1U] = ((0xfU & vlTOPp->PSmkTV[1U]) 
                          | (0xfffffff0U & ((IData)(
                                                    (((QData)((IData)(
                                                                      (0xfffffffU 
                                                                       & ((((IData)(vlTOPp->PSPzFh) 
                                                                            << 0x1bU) 
                                                                           | vlTOPp->PSyyFe
                                                                           [3U]) 
                                                                          + 
                                                                          ((0xff80000U 
                                                                            & ((- (IData)((IData)(vlTOPp->PSVO7y))) 
                                                                               << 0x13U)) 
                                                                           | (0x7ffffU 
                                                                              & (vlTOPp->PSyyFe
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                      << 8U) 
                                                     | (QData)((IData)(
                                                                       (0xffU 
                                                                        & vlTOPp->PSyyFe
                                                                        [2U]))))) 
                                            << 4U)));
    vlTOPp->PSmkTV[2U] = ((0xfU & ((IData)((((QData)((IData)(
                                                             (0xfffffffU 
                                                              & ((((IData)(vlTOPp->PSPzFh) 
                                                                   << 0x1bU) 
                                                                  | vlTOPp->PSyyFe
                                                                  [3U]) 
                                                                 + 
                                                                 ((0xff80000U 
                                                                   & ((- (IData)((IData)(vlTOPp->PSVO7y))) 
                                                                      << 0x13U)) 
                                                                  | (0x7ffffU 
                                                                     & (vlTOPp->PSyyFe
                                                                        [2U] 
                                                                        >> 8U))))))) 
                                             << 8U) 
                                            | (QData)((IData)(
                                                              (0xffU 
                                                               & vlTOPp->PSyyFe
                                                               [2U]))))) 
                                   >> 0x1cU)) | (0xfffffff0U 
                                                 & ((IData)(
                                                            ((((QData)((IData)(
                                                                               (0xfffffffU 
                                                                                & ((((IData)(vlTOPp->PSPzFh) 
                                                                                << 0x1bU) 
                                                                                | vlTOPp->PSyyFe
                                                                                [3U]) 
                                                                                + 
                                                                                ((0xff80000U 
                                                                                & ((- (IData)((IData)(vlTOPp->PSVO7y))) 
                                                                                << 0x13U)) 
                                                                                | (0x7ffffU 
                                                                                & (vlTOPp->PSyyFe
                                                                                [2U] 
                                                                                >> 8U))))))) 
                                                               << 8U) 
                                                              | (QData)((IData)(
                                                                                (0xffU 
                                                                                & vlTOPp->PSyyFe
                                                                                [2U])))) 
                                                             >> 0x20U)) 
                                                    << 4U)));
    vlTOPp->PSGdUL[0U][0U] = vlTOPp->PSZQpd[0U];
    vlTOPp->PSGdUL[0U][1U] = vlTOPp->PSZQpd[1U];
    vlTOPp->PSGdUL[0U][2U] = vlTOPp->PSZQpd[2U];
    vlTOPp->PSGdUL[1U][0U] = vlTOPp->PSjPOi[0U];
    vlTOPp->PSGdUL[1U][1U] = vlTOPp->PSjPOi[1U];
    vlTOPp->PSGdUL[1U][2U] = vlTOPp->PSjPOi[2U];
    vlTOPp->PSGdUL[2U][0U] = vlTOPp->PSKdle[0U];
    vlTOPp->PSGdUL[2U][1U] = vlTOPp->PSKdle[1U];
    vlTOPp->PSGdUL[2U][2U] = vlTOPp->PSKdle[2U];
    vlTOPp->PSGdUL[3U][0U] = vlTOPp->PSmkTV[0U];
    vlTOPp->PSGdUL[3U][1U] = vlTOPp->PSmkTV[1U];
    vlTOPp->PSGdUL[3U][2U] = vlTOPp->PSmkTV[2U];
    vlTOPp->PSGkme[0U][0U] = vlTOPp->PSGdUL[0U][0U];
    vlTOPp->PSGkme[0U][1U] = vlTOPp->PSGdUL[0U][1U];
    vlTOPp->PSGkme[0U][2U] = vlTOPp->PSGdUL[0U][2U];
    vlTOPp->PSGkme[1U][0U] = vlTOPp->PSGdUL[1U][0U];
    vlTOPp->PSGkme[1U][1U] = vlTOPp->PSGdUL[1U][1U];
    vlTOPp->PSGkme[1U][2U] = vlTOPp->PSGdUL[1U][2U];
    vlTOPp->PSGkme[2U][0U] = vlTOPp->PSGdUL[2U][0U];
    vlTOPp->PSGkme[2U][1U] = vlTOPp->PSGdUL[2U][1U];
    vlTOPp->PSGkme[2U][2U] = vlTOPp->PSGdUL[2U][2U];
    vlTOPp->PSGkme[3U][0U] = vlTOPp->PSGdUL[3U][0U];
    vlTOPp->PSGkme[3U][1U] = vlTOPp->PSGdUL[3U][1U];
    vlTOPp->PSGkme[3U][2U] = vlTOPp->PSGdUL[3U][2U];
    vlTOPp->PSm8SB[0U][0U] = vlTOPp->PSGkme[0U][0U];
    vlTOPp->PSm8SB[0U][1U] = vlTOPp->PSGkme[0U][1U];
    vlTOPp->PSm8SB[0U][2U] = vlTOPp->PSGkme[0U][2U];
    vlTOPp->PSm8SB[1U][0U] = vlTOPp->PSGkme[1U][0U];
    vlTOPp->PSm8SB[1U][1U] = vlTOPp->PSGkme[1U][1U];
    vlTOPp->PSm8SB[1U][2U] = vlTOPp->PSGkme[1U][2U];
    vlTOPp->PSm8SB[2U][0U] = vlTOPp->PSGkme[2U][0U];
    vlTOPp->PSm8SB[2U][1U] = vlTOPp->PSGkme[2U][1U];
    vlTOPp->PSm8SB[2U][2U] = vlTOPp->PSGkme[2U][2U];
    vlTOPp->PSm8SB[3U][0U] = vlTOPp->PSGkme[3U][0U];
    vlTOPp->PSm8SB[3U][1U] = vlTOPp->PSGkme[3U][1U];
    vlTOPp->PSm8SB[3U][2U] = vlTOPp->PSGkme[3U][2U];
    vlTOPp->PSDFBF[0U][0U] = vlTOPp->PSm8SB[0U][0U];
    vlTOPp->PSDFBF[0U][1U] = vlTOPp->PSm8SB[0U][1U];
    vlTOPp->PSDFBF[0U][2U] = vlTOPp->PSm8SB[0U][2U];
    vlTOPp->PSDFBF[1U][0U] = vlTOPp->PSm8SB[1U][0U];
    vlTOPp->PSDFBF[1U][1U] = vlTOPp->PSm8SB[1U][1U];
    vlTOPp->PSDFBF[1U][2U] = vlTOPp->PSm8SB[1U][2U];
    vlTOPp->PSDFBF[2U][0U] = vlTOPp->PSm8SB[2U][0U];
    vlTOPp->PSDFBF[2U][1U] = vlTOPp->PSm8SB[2U][1U];
    vlTOPp->PSDFBF[2U][2U] = vlTOPp->PSm8SB[2U][2U];
    vlTOPp->PSDFBF[3U][0U] = vlTOPp->PSm8SB[3U][0U];
    vlTOPp->PSDFBF[3U][1U] = vlTOPp->PSm8SB[3U][1U];
    vlTOPp->PSDFBF[3U][2U] = vlTOPp->PSm8SB[3U][2U];
    vlTOPp->PSBEyA[0U] = (((vlTOPp->PSDFBF[0U][0U] 
                            & (- (IData)((0U == (IData)(vlTOPp->PS7TJU))))) 
                           | (vlTOPp->PSDFBF[1U][0U] 
                              & (- (IData)((1U == (IData)(vlTOPp->PS7TJU)))))) 
                          | (vlTOPp->PSDFBF[2U][0U] 
                             & (- (IData)((2U == (IData)(vlTOPp->PS7TJU))))));
    vlTOPp->PSBEyA[1U] = (((vlTOPp->PSDFBF[0U][1U] 
                            & (- (IData)((0U == (IData)(vlTOPp->PS7TJU))))) 
                           | (vlTOPp->PSDFBF[1U][1U] 
                              & (- (IData)((1U == (IData)(vlTOPp->PS7TJU)))))) 
                          | (vlTOPp->PSDFBF[2U][1U] 
                             & (- (IData)((2U == (IData)(vlTOPp->PS7TJU))))));
    vlTOPp->PSBEyA[2U] = (((vlTOPp->PSDFBF[0U][2U] 
                            & (- (IData)((0U == (IData)(vlTOPp->PS7TJU))))) 
                           | (vlTOPp->PSDFBF[1U][2U] 
                              & (- (IData)((1U == (IData)(vlTOPp->PS7TJU)))))) 
                          | (vlTOPp->PSDFBF[2U][2U] 
                             & (- (IData)((2U == (IData)(vlTOPp->PS7TJU))))));
    vlTOPp->PS6jUe[0U] = (((vlTOPp->PSDFBF[1U][0U] 
                            & (- (IData)((1U == (IData)(vlTOPp->PSbBp6))))) 
                           | (vlTOPp->PSDFBF[2U][0U] 
                              & (- (IData)((2U == (IData)(vlTOPp->PSbBp6)))))) 
                          | (vlTOPp->PSDFBF[3U][0U] 
                             & (- (IData)((3U == (IData)(vlTOPp->PSbBp6))))));
    vlTOPp->PS6jUe[1U] = (((vlTOPp->PSDFBF[1U][1U] 
                            & (- (IData)((1U == (IData)(vlTOPp->PSbBp6))))) 
                           | (vlTOPp->PSDFBF[2U][1U] 
                              & (- (IData)((2U == (IData)(vlTOPp->PSbBp6)))))) 
                          | (vlTOPp->PSDFBF[3U][1U] 
                             & (- (IData)((3U == (IData)(vlTOPp->PSbBp6))))));
    vlTOPp->PS6jUe[2U] = (((vlTOPp->PSDFBF[1U][2U] 
                            & (- (IData)((1U == (IData)(vlTOPp->PSbBp6))))) 
                           | (vlTOPp->PSDFBF[2U][2U] 
                              & (- (IData)((2U == (IData)(vlTOPp->PSbBp6)))))) 
                          | (vlTOPp->PSDFBF[3U][2U] 
                             & (- (IData)((3U == (IData)(vlTOPp->PSbBp6))))));
    vlTOPp->PSryQ1 = ((IData)(vlTOPp->PSeBQU) & (vlTOPp->PSBEyA[1U] 
                                                 >> 3U));
    vlTOPp->PSDYxL = ((IData)(vlTOPp->PSeBQU) & (vlTOPp->PS6jUe[1U] 
                                                 >> 3U));
    vlTOPp->PS5DsT[0U] = ((0xfffffffff00ULL & (((((QData)((IData)(
                                                                  vlTOPp->PSBEyA[2U])) 
                                                  << 0x1cU) 
                                                 | ((QData)((IData)(
                                                                    vlTOPp->PSBEyA[1U])) 
                                                    >> 4U)) 
                                                + (
                                                   ((QData)((IData)(
                                                                    (0xffU 
                                                                     & (- (IData)((IData)(vlTOPp->PSryQ1)))))) 
                                                    << 0x1cU) 
                                                   | (QData)((IData)(
                                                                     (0xfffffffU 
                                                                      & ((vlTOPp->PSBEyA[1U] 
                                                                          << 0x18U) 
                                                                         | (vlTOPp->PSBEyA[0U] 
                                                                            >> 8U))))))) 
                                               << 8U)) 
                          | (QData)((IData)((0xffU 
                                             & vlTOPp->PSBEyA[0U]))));
    vlTOPp->PS5DsT[1U] = ((0xfffffffff00ULL & (((((QData)((IData)(
                                                                  vlTOPp->PS6jUe[2U])) 
                                                  << 0x1cU) 
                                                 | ((QData)((IData)(
                                                                    vlTOPp->PS6jUe[1U])) 
                                                    >> 4U)) 
                                                + (
                                                   ((QData)((IData)(
                                                                    (0xffU 
                                                                     & (- (IData)((IData)(vlTOPp->PSDYxL)))))) 
                                                    << 0x1cU) 
                                                   | (QData)((IData)(
                                                                     (0xfffffffU 
                                                                      & ((vlTOPp->PS6jUe[1U] 
                                                                          << 0x18U) 
                                                                         | (vlTOPp->PS6jUe[0U] 
                                                                            >> 8U))))))) 
                                               << 8U)) 
                          | (QData)((IData)((0xffU 
                                             & vlTOPp->PS6jUe[0U]))));
    PSdUzG[3U] = ((0xfffff000U & ((IData)((0xfffffffffULL 
                                           & (((QData)((IData)(
                                                               vlTOPp->PSDFBF
                                                               [3U][2U])) 
                                               << 0x1cU) 
                                              | ((QData)((IData)(
                                                                 vlTOPp->PSDFBF
                                                                 [3U][1U])) 
                                                 >> 4U)))) 
                                  << 0xcU)) | ((0xffU 
                                                & ((IData)(
                                                           (0xfffffffffULL 
                                                            & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[2U])) 
                                                                << 0x1cU) 
                                                               | ((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                  >> 4U)))) 
                                                   >> 0x18U)) 
                                               | (0xffffff00U 
                                                  & ((IData)(
                                                             ((0xfffffffffULL 
                                                               & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[2U])) 
                                                                   << 0x1cU) 
                                                                  | ((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                     >> 4U))) 
                                                              >> 0x20U)) 
                                                     << 8U))));
    if ((1U & (IData)(vlTOPp->PSBBDt))) {
        PST5Qn[1U] = ((0xfffffff0U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PSBEyA[2U])) 
                                                   << 0x1cU) 
                                                  | ((QData)((IData)(
                                                                     vlTOPp->PSBEyA[1U])) 
                                                     >> 4U)))) 
                                      << 4U)) | (IData)(
                                                        ((0xfffffffffULL 
                                                          & (((QData)((IData)(
                                                                              vlTOPp->PSDFBF
                                                                              [0U][2U])) 
                                                              << 0x1cU) 
                                                             | ((QData)((IData)(
                                                                                vlTOPp->PSDFBF
                                                                                [0U][1U])) 
                                                                >> 4U))) 
                                                         >> 0x20U)));
        PST5Qn[2U] = ((0xffffff00U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PS6jUe[2U])) 
                                                   << 0x1cU) 
                                                  | ((QData)((IData)(
                                                                     vlTOPp->PS6jUe[1U])) 
                                                     >> 4U)))) 
                                      << 8U)) | ((0xfU 
                                                  & ((IData)(
                                                             (0xfffffffffULL 
                                                              & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[2U])) 
                                                                  << 0x1cU) 
                                                                 | ((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                    >> 4U)))) 
                                                     >> 0x1cU)) 
                                                 | (0xfffffff0U 
                                                    & ((IData)(
                                                               ((0xfffffffffULL 
                                                                 & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[2U])) 
                                                                     << 0x1cU) 
                                                                    | ((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                       >> 4U))) 
                                                                >> 0x20U)) 
                                                       << 4U))));
        PST5Qn[3U] = PSdUzG[3U];
        PST5Qn[4U] = ((0xfffU & ((IData)((0xfffffffffULL 
                                          & (((QData)((IData)(
                                                              vlTOPp->PSDFBF
                                                              [3U][2U])) 
                                              << 0x1cU) 
                                             | ((QData)((IData)(
                                                                vlTOPp->PSDFBF
                                                                [3U][1U])) 
                                                >> 4U)))) 
                                 >> 0x14U)) | (0xfffff000U 
                                               & ((IData)(
                                                          ((0xfffffffffULL 
                                                            & (((QData)((IData)(
                                                                                vlTOPp->PSDFBF
                                                                                [3U][2U])) 
                                                                << 0x1cU) 
                                                               | ((QData)((IData)(
                                                                                vlTOPp->PSDFBF
                                                                                [3U][1U])) 
                                                                  >> 4U))) 
                                                           >> 0x20U)) 
                                                  << 0xcU)));
        PS4XEr[2U] = ((0xffffff00U & (vlTOPp->PS6jUe[0U] 
                                      << 8U)) | vlTOPp->PSBEyA[2U]);
        PS4XEr[3U] = ((0xffU & (vlTOPp->PS6jUe[0U] 
                                >> 0x18U)) | (0xffffff00U 
                                              & (vlTOPp->PS6jUe[1U] 
                                                 << 8U)));
    } else {
        PST5Qn[1U] = ((0xfffffff0U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PSBEyA[1U])) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(
                                                                    vlTOPp->PSBEyA[0U]))))) 
                                      << 4U)) | (IData)(
                                                        ((0xfffffffffULL 
                                                          & (((QData)((IData)(
                                                                              vlTOPp->PSDFBF
                                                                              [0U][1U])) 
                                                              << 0x20U) 
                                                             | (QData)((IData)(
                                                                               vlTOPp->PSDFBF
                                                                               [0U][0U])))) 
                                                         >> 0x20U)));
        PST5Qn[2U] = ((0xffffff00U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PS6jUe[1U])) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(
                                                                    vlTOPp->PS6jUe[0U]))))) 
                                      << 8U)) | ((0xfU 
                                                  & ((IData)(
                                                             (0xfffffffffULL 
                                                              & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                  << 0x20U) 
                                                                 | (QData)((IData)(
                                                                                vlTOPp->PSBEyA[0U]))))) 
                                                     >> 0x1cU)) 
                                                 | (0xfffffff0U 
                                                    & ((IData)(
                                                               ((0xfffffffffULL 
                                                                 & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                     << 0x20U) 
                                                                    | (QData)((IData)(
                                                                                vlTOPp->PSBEyA[0U])))) 
                                                                >> 0x20U)) 
                                                       << 4U))));
        PST5Qn[3U] = ((0xfffff000U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PSDFBF
                                                                   [3U][1U])) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(
                                                                    vlTOPp->PSDFBF
                                                                    [3U][0U]))))) 
                                      << 0xcU)) | (
                                                   (0xffU 
                                                    & ((IData)(
                                                               (0xfffffffffULL 
                                                                & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                    << 0x20U) 
                                                                   | (QData)((IData)(
                                                                                vlTOPp->PS6jUe[0U]))))) 
                                                       >> 0x18U)) 
                                                   | (0xffffff00U 
                                                      & ((IData)(
                                                                 ((0xfffffffffULL 
                                                                   & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                       << 0x20U) 
                                                                      | (QData)((IData)(
                                                                                vlTOPp->PS6jUe[0U])))) 
                                                                  >> 0x20U)) 
                                                         << 8U))));
        PST5Qn[4U] = ((0xfffU & ((IData)((0xfffffffffULL 
                                          & (((QData)((IData)(
                                                              vlTOPp->PSDFBF
                                                              [3U][1U])) 
                                              << 0x20U) 
                                             | (QData)((IData)(
                                                               vlTOPp->PSDFBF
                                                               [3U][0U]))))) 
                                 >> 0x14U)) | (0xfffff000U 
                                               & ((IData)(
                                                          ((0xfffffffffULL 
                                                            & (((QData)((IData)(
                                                                                vlTOPp->PSDFBF
                                                                                [3U][1U])) 
                                                                << 0x20U) 
                                                               | (QData)((IData)(
                                                                                vlTOPp->PSDFBF
                                                                                [3U][0U])))) 
                                                           >> 0x20U)) 
                                                  << 0xcU)));
        PS4XEr[2U] = ((0xffffff00U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PSBEyA[2U])) 
                                                   << 0x1cU) 
                                                  | ((QData)((IData)(
                                                                     vlTOPp->PSBEyA[1U])) 
                                                     >> 4U)))) 
                                      << 8U)) | ((0xfU 
                                                  & ((IData)(
                                                             (0xfffffffffULL 
                                                              & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                  << 0x20U) 
                                                                 | (QData)((IData)(
                                                                                vlTOPp->PS6jUe[0U]))))) 
                                                     >> 0x1cU)) 
                                                 | (0xfffffff0U 
                                                    & ((IData)(
                                                               ((0xfffffffffULL 
                                                                 & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                     << 0x20U) 
                                                                    | (QData)((IData)(
                                                                                vlTOPp->PS6jUe[0U])))) 
                                                                >> 0x20U)) 
                                                       << 4U))));
        PS4XEr[3U] = ((0xfffff000U & ((IData)((0xfffffffffULL 
                                               & (((QData)((IData)(
                                                                   vlTOPp->PS6jUe[2U])) 
                                                   << 0x1cU) 
                                                  | ((QData)((IData)(
                                                                     vlTOPp->PS6jUe[1U])) 
                                                     >> 4U)))) 
                                      << 0xcU)) | (
                                                   (0xffU 
                                                    & ((IData)(
                                                               (0xfffffffffULL 
                                                                & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[2U])) 
                                                                    << 0x1cU) 
                                                                   | ((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                      >> 4U)))) 
                                                       >> 0x18U)) 
                                                   | (0xffffff00U 
                                                      & ((IData)(
                                                                 ((0xfffffffffULL 
                                                                   & (((QData)((IData)(
                                                                                vlTOPp->PSBEyA[2U])) 
                                                                       << 0x1cU) 
                                                                      | ((QData)((IData)(
                                                                                vlTOPp->PSBEyA[1U])) 
                                                                         >> 4U))) 
                                                                  >> 0x20U)) 
                                                         << 8U))));
    }
    if ((2U & (IData)(vlTOPp->PSBBDt))) {
        vlTOPp->PSS3As[0U] = ((1U & (IData)(vlTOPp->PSBBDt))
                               ? (IData)((0xfffffffffULL 
                                          & (((QData)((IData)(
                                                              vlTOPp->PSDFBF
                                                              [0U][2U])) 
                                              << 0x1cU) 
                                             | ((QData)((IData)(
                                                                vlTOPp->PSDFBF
                                                                [0U][1U])) 
                                                >> 4U))))
                               : (IData)((0xfffffffffULL 
                                          & (((QData)((IData)(
                                                              vlTOPp->PSDFBF
                                                              [0U][1U])) 
                                              << 0x20U) 
                                             | (QData)((IData)(
                                                               vlTOPp->PSDFBF
                                                               [0U][0U]))))));
        vlTOPp->PSS3As[1U] = PST5Qn[1U];
        vlTOPp->PSS3As[2U] = PST5Qn[2U];
        vlTOPp->PSS3As[3U] = PST5Qn[3U];
        vlTOPp->PSS3As[4U] = PST5Qn[4U];
    } else {
        vlTOPp->PSS3As[0U] = ((1U & (IData)(vlTOPp->PSBBDt))
                               ? vlTOPp->PSBEyA[0U]
                               : (IData)((0xfffffffffULL 
                                          & (((QData)((IData)(
                                                              vlTOPp->PSBEyA[1U])) 
                                              << 0x20U) 
                                             | (QData)((IData)(
                                                               vlTOPp->PSBEyA[0U]))))));
        vlTOPp->PSS3As[1U] = ((1U & (IData)(vlTOPp->PSBBDt))
                               ? vlTOPp->PSBEyA[1U]
                               : ((0xfffffff0U & ((IData)(
                                                          (0xfffffffffULL 
                                                           & (((QData)((IData)(
                                                                               vlTOPp->PS6jUe[1U])) 
                                                               << 0x20U) 
                                                              | (QData)((IData)(
                                                                                vlTOPp->PS6jUe[0U]))))) 
                                                  << 4U)) 
                                  | (IData)(((0xfffffffffULL 
                                              & (((QData)((IData)(
                                                                  vlTOPp->PSBEyA[1U])) 
                                                  << 0x20U) 
                                                 | (QData)((IData)(
                                                                   vlTOPp->PSBEyA[0U])))) 
                                             >> 0x20U))));
        vlTOPp->PSS3As[2U] = PS4XEr[2U];
        vlTOPp->PSS3As[3U] = PS4XEr[3U];
        vlTOPp->PSS3As[4U] = ((1U & (IData)(vlTOPp->PSBBDt))
                               ? ((0xffU & (vlTOPp->PS6jUe[1U] 
                                            >> 0x18U)) 
                                  | (0xffffff00U & 
                                     (vlTOPp->PS6jUe[2U] 
                                      << 8U))) : ((0xfffU 
                                                   & ((IData)(
                                                              (0xfffffffffULL 
                                                               & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[2U])) 
                                                                   << 0x1cU) 
                                                                  | ((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                     >> 4U)))) 
                                                      >> 0x14U)) 
                                                  | (0xfffff000U 
                                                     & ((IData)(
                                                                ((0xfffffffffULL 
                                                                  & (((QData)((IData)(
                                                                                vlTOPp->PS6jUe[2U])) 
                                                                      << 0x1cU) 
                                                                     | ((QData)((IData)(
                                                                                vlTOPp->PS6jUe[1U])) 
                                                                        >> 4U))) 
                                                                 >> 0x20U)) 
                                                        << 0xcU))));
    }
    vlTOPp->PSfXdo = ((IData)(vlTOPp->PSeBQU) & (vlTOPp->PSS3As[1U] 
                                                 >> 3U));
    vlTOPp->PSFY3A = ((IData)(vlTOPp->PSeBQU) & (vlTOPp->PSS3As[3U] 
                                                 >> 0xbU));
    vlTOPp->PSJyGT = ((IData)(vlTOPp->PSeBQU) & (IData)(
                                                        (vlTOPp->PS5DsT
                                                         [0U] 
                                                         >> 0x2bU)));
    vlTOPp->PSJig2 = ((IData)(vlTOPp->PSeBQU) & (IData)(
                                                        (vlTOPp->PS5DsT
                                                         [1U] 
                                                         >> 0x2bU)));
    vlTOPp->PSDyBj = ((0xeU & (IData)(vlTOPp->PSDyBj)) 
                      | ((IData)(vlTOPp->PSFzyt) ? (IData)(vlTOPp->PSJyGT)
                          : (IData)(vlTOPp->PSfXdo)));
    vlTOPp->PSDyBj = ((0xbU & (IData)(vlTOPp->PSDyBj)) 
                      | (((IData)(vlTOPp->PSFzyt) ? (IData)(vlTOPp->PSJig2)
                           : (IData)(vlTOPp->PSFY3A)) 
                         << 2U));
    vlTOPp->PSDyBj = ((0xdU & (IData)(vlTOPp->PSDyBj)) 
                      | (0x3fffffeU & (((IData)(vlTOPp->PSeBQU) 
                                        << 1U) & (vlTOPp->PSS3As[2U] 
                                                  >> 6U))));
    vlTOPp->PSDyBj = ((7U & (IData)(vlTOPp->PSDyBj)) 
                      | (0xffff8U & (((IData)(vlTOPp->PSeBQU) 
                                      << 3U) & (vlTOPp->PSS3As[4U] 
                                                >> 0xcU))));
    if (vlTOPp->PSFzyt) {
        vlTOPp->PSRIEn = (((QData)((IData)(vlTOPp->PSJyGT)) 
                           << 0x2cU) | vlTOPp->PS5DsT
                          [0U]);
        vlTOPp->PSVajq = (((QData)((IData)(vlTOPp->PSJig2)) 
                           << 0x2cU) | vlTOPp->PS5DsT
                          [1U]);
    } else {
        vlTOPp->PSRIEn = (((QData)((IData)((0x1ffU 
                                            & (- (IData)((IData)(vlTOPp->PSfXdo)))))) 
                           << 0x24U) | (0xfffffffffULL 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSS3As[1U])) 
                                            << 0x20U) 
                                           | (QData)((IData)(
                                                             vlTOPp->PSS3As[0U])))));
        vlTOPp->PSVajq = (((QData)((IData)((0x1ffU 
                                            & (- (IData)((IData)(vlTOPp->PSFY3A)))))) 
                           << 0x24U) | (0xfffffffffULL 
                                        & (((QData)((IData)(
                                                            vlTOPp->PSS3As[4U])) 
                                            << 0x38U) 
                                           | (((QData)((IData)(
                                                               vlTOPp->PSS3As[3U])) 
                                               << 0x18U) 
                                              | ((QData)((IData)(
                                                                 vlTOPp->PSS3As[2U])) 
                                                 >> 8U)))));
    }
    vlTOPp->PSHBr0 = (((QData)((IData)((1U & ((IData)(vlTOPp->PSDyBj) 
                                              >> 1U)))) 
                       << 0x24U) | (0xfffffffffULL 
                                    & (((QData)((IData)(
                                                        vlTOPp->PSS3As[3U])) 
                                        << 0x3cU) | 
                                       (((QData)((IData)(
                                                         vlTOPp->PSS3As[2U])) 
                                         << 0x1cU) 
                                        | ((QData)((IData)(
                                                           vlTOPp->PSS3As[1U])) 
                                           >> 4U)))));
    vlTOPp->PSYBp6 = (((QData)((IData)((1U & ((IData)(vlTOPp->PSDyBj) 
                                              >> 3U)))) 
                       << 0x24U) | (0xfffffffffULL 
                                    & (((QData)((IData)(
                                                        vlTOPp->PSS3As[4U])) 
                                        << 0x14U) | 
                                       ((QData)((IData)(
                                                        vlTOPp->PSS3As[3U])) 
                                        >> 0xcU))));
    vlTOPp->PS0CgG = (0x1fU & (IData)((vlTOPp->PS9O7F 
                                       >> 2U)));
    vlTOPp->PS4QrF = (IData)((0x1fffffffffffULL & VL_SHIFTRS_QQI(45,45,5, vlTOPp->PSRIEn, (IData)(vlTOPp->PS0CgG))));
    vlTOPp->PSZlO4 = (IData)((0x1fffffffffULL & VL_SHIFTRS_QQI(37,37,5, vlTOPp->PSHBr0, (IData)(vlTOPp->PS0CgG))));
    vlTOPp->PSE6m1 = (IData)((0x1fffffffffffULL & VL_SHIFTRS_QQI(45,45,5, vlTOPp->PSVajq, (IData)(vlTOPp->PS0CgG))));
    vlTOPp->PShjyR = (IData)((0x1fffffffffULL & VL_SHIFTRS_QQI(37,37,5, vlTOPp->PSYBp6, (IData)(vlTOPp->PS0CgG))));
    vlTOPp->PSW6ex = ((7U & (IData)(vlTOPp->PSW6ex)) 
                      | (8U & (((IData)(vlTOPp->PSeK6w) 
                                << 2U) & ((IData)(vlTOPp->PSeK6w) 
                                          << 3U))));
    vlTOPp->PSW6ex = ((0xbU & (IData)(vlTOPp->PSW6ex)) 
                      | (4U & (((((IData)(vlTOPp->PSFzyt) 
                                  & (~ ((IData)(vlTOPp->PSeK6w) 
                                        >> 1U))) & (IData)(vlTOPp->PSeK6w)) 
                                << 2U) | (0xfffffffcU 
                                          & (((IData)(vlTOPp->PSeK6w) 
                                              << 1U) 
                                             & ((~ (IData)(vlTOPp->PSeK6w)) 
                                                << 2U))))));
    vlTOPp->PSW6ex = ((0xdU & (IData)(vlTOPp->PSW6ex)) 
                      | (2U & ((((~ (IData)(vlTOPp->PSFzyt)) 
                                 & (~ ((IData)(vlTOPp->PSeK6w) 
                                       >> 1U))) & (IData)(vlTOPp->PSeK6w)) 
                               << 1U)));
    vlTOPp->PSW6ex = ((0xeU & (IData)(vlTOPp->PSW6ex)) 
                      | (1U & ((~ ((IData)(vlTOPp->PSeK6w) 
                                   >> 1U)) & (~ (IData)(vlTOPp->PSeK6w)))));
    vlTOPp->PSJXL6 = (0xfffffffffffULL & (((((- (QData)((IData)(
                                                                (1U 
                                                                 & (IData)(vlTOPp->PSW6ex))))) 
                                             & vlTOPp->PSRIEn) 
                                            | ((- (QData)((IData)(
                                                                  (1U 
                                                                   & ((IData)(vlTOPp->PSW6ex) 
                                                                      >> 1U))))) 
                                               & (((QData)((IData)(
                                                                   (0x7fU 
                                                                    & (- (IData)(
                                                                                (1U 
                                                                                & ((IData)(vlTOPp->PSDyBj) 
                                                                                >> 1U))))))) 
                                                   << 0x25U) 
                                                  | vlTOPp->PSHBr0))) 
                                           | ((- (QData)((IData)(
                                                                 (1U 
                                                                  & ((IData)(vlTOPp->PSW6ex) 
                                                                     >> 2U))))) 
                                              & vlTOPp->PSVajq)) 
                                          | ((- (QData)((IData)(
                                                                (1U 
                                                                 & ((IData)(vlTOPp->PSW6ex) 
                                                                    >> 3U))))) 
                                             & (((QData)((IData)(
                                                                 (0x7fU 
                                                                  & (- (IData)(
                                                                               (1U 
                                                                                & ((IData)(vlTOPp->PSDyBj) 
                                                                                >> 3U))))))) 
                                                 << 0x25U) 
                                                | vlTOPp->PSYBp6))));
    if ((1U & (~ VL_ONEHOT0_I(((((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                              >> 3U))) 
                                 == (1U | ((2U == (3U 
                                                   & (IData)(vlTOPp->PS9O7F))) 
                                           << 2U))) 
                                << 9U) | ((((4U | (3U 
                                                   & ((IData)(vlTOPp->PS0CgG) 
                                                      >> 3U))) 
                                            == ((2U 
                                                 == 
                                                 (3U 
                                                  & (IData)(vlTOPp->PS9O7F))) 
                                                << 2U)) 
                                           << 8U) | 
                                          ((((4U | 
                                              (3U & 
                                               ((IData)(vlTOPp->PS0CgG) 
                                                >> 3U))) 
                                             == (3U 
                                                 | ((1U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlTOPp->PS9O7F))) 
                                                    << 2U))) 
                                            << 7U) 
                                           | ((((4U 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PS0CgG) 
                                                       >> 3U))) 
                                                == 
                                                (2U 
                                                 | ((1U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlTOPp->PS9O7F))) 
                                                    << 2U))) 
                                               << 6U) 
                                              | ((((4U 
                                                    | (3U 
                                                       & ((IData)(vlTOPp->PS0CgG) 
                                                          >> 3U))) 
                                                   == 
                                                   (1U 
                                                    | ((1U 
                                                        == 
                                                        (3U 
                                                         & (IData)(vlTOPp->PS9O7F))) 
                                                       << 2U))) 
                                                  << 5U) 
                                                 | ((((4U 
                                                       | (3U 
                                                          & ((IData)(vlTOPp->PS0CgG) 
                                                             >> 3U))) 
                                                      == 
                                                      ((1U 
                                                        == 
                                                        (3U 
                                                         & (IData)(vlTOPp->PS9O7F))) 
                                                       << 2U)) 
                                                     << 4U) 
                                                    | ((((4U 
                                                          | (3U 
                                                             & ((IData)(vlTOPp->PS0CgG) 
                                                                >> 3U))) 
                                                         == 
                                                         (3U 
                                                          | ((0U 
                                                              == 
                                                              (3U 
                                                               & (IData)(vlTOPp->PS9O7F))) 
                                                             << 2U))) 
                                                        << 3U) 
                                                       | ((((4U 
                                                             | (3U 
                                                                & ((IData)(vlTOPp->PS0CgG) 
                                                                   >> 3U))) 
                                                            == 
                                                            (2U 
                                                             | ((0U 
                                                                 == 
                                                                 (3U 
                                                                  & (IData)(vlTOPp->PS9O7F))) 
                                                                << 2U))) 
                                                           << 2U) 
                                                          | ((((4U 
                                                                | (3U 
                                                                   & ((IData)(vlTOPp->PS0CgG) 
                                                                      >> 3U))) 
                                                               == 
                                                               (1U 
                                                                | ((0U 
                                                                    == 
                                                                    (3U 
                                                                     & (IData)(vlTOPp->PS9O7F))) 
                                                                   << 2U))) 
                                                              << 1U) 
                                                             | ((4U 
                                                                 | (3U 
                                                                    & ((IData)(vlTOPp->PS0CgG) 
                                                                       >> 3U))) 
                                                                == 
                                                                ((0U 
                                                                  == 
                                                                  (3U 
                                                                   & (IData)(vlTOPp->PS9O7F))) 
                                                                 << 2U))))))))))))))) {
        if (VL_UNLIKELY(Verilated::assertOn())) {
            VL_WRITEF("[%0t] %%Error: beco_sum_pack.sv:829: Assertion failed in %Ntop.bescoproc.u_beco_execute.u_psum.b_gen_clip_mask_multicycle: synthesis parallel_case, but multiple matches found\n",
                      64,VL_TIME_UNITED_Q(1),vlSymsp->name());
            VL_STOP_MT("PSyWAC", 829, "");
        }
    }
    vlTOPp->PSQ02I = ((IData)(vlTOPp->PSermv) ? 0xbU
                       : 2U);
    vlTOPp->PSY95q = (3U & ((1U & (IData)(vlTOPp->PS0CgG))
                             ? ((IData)(vlTOPp->PSQ02I) 
                                >> 2U) : (IData)(vlTOPp->PSQ02I)));
    vlTOPp->PSn4iI = ((2U & (IData)(vlTOPp->PS0CgG))
                       ? ((IData)(vlTOPp->PSY95q) << 2U)
                       : (0xcU | (IData)(vlTOPp->PSY95q)));
    vlTOPp->PSEDix = ((4U & (IData)(vlTOPp->PS0CgG))
                       ? ((IData)(vlTOPp->PSn4iI) << 4U)
                       : (0xf0U | (IData)(vlTOPp->PSn4iI)));
    vlTOPp->PSyt1a = ((((((((((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                           >> 3U))) 
                              == ((0U == (3U & (IData)(vlTOPp->PS9O7F))) 
                                  << 2U)) | ((4U | 
                                              (3U & 
                                               ((IData)(vlTOPp->PS0CgG) 
                                                >> 3U))) 
                                             == (1U 
                                                 | ((0U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlTOPp->PS9O7F))) 
                                                    << 2U)))) 
                            | ((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                            >> 3U))) 
                               == (2U | ((0U == (3U 
                                                 & (IData)(vlTOPp->PS9O7F))) 
                                         << 2U)))) 
                           | ((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                           >> 3U))) 
                              == (3U | ((0U == (3U 
                                                & (IData)(vlTOPp->PS9O7F))) 
                                        << 2U)))) | 
                          ((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                        >> 3U))) == 
                           ((1U == (3U & (IData)(vlTOPp->PS9O7F))) 
                            << 2U))) | ((4U | (3U & 
                                               ((IData)(vlTOPp->PS0CgG) 
                                                >> 3U))) 
                                        == (1U | ((1U 
                                                   == 
                                                   (3U 
                                                    & (IData)(vlTOPp->PS9O7F))) 
                                                  << 2U)))) 
                        | ((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                        >> 3U))) == 
                           (2U | ((1U == (3U & (IData)(vlTOPp->PS9O7F))) 
                                  << 2U)))) | ((4U 
                                                | (3U 
                                                   & ((IData)(vlTOPp->PS0CgG) 
                                                      >> 3U))) 
                                               == (3U 
                                                   | ((1U 
                                                       == 
                                                       (3U 
                                                        & (IData)(vlTOPp->PS9O7F))) 
                                                      << 2U))))
                       ? (((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                        >> 3U))) == 
                           ((0U == (3U & (IData)(vlTOPp->PS9O7F))) 
                            << 2U)) ? 0x1fU : (((4U 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PS0CgG) 
                                                       >> 3U))) 
                                                == 
                                                (1U 
                                                 | ((0U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlTOPp->PS9O7F))) 
                                                    << 2U)))
                                                ? 0x1eU
                                                : (
                                                   ((4U 
                                                     | (3U 
                                                        & ((IData)(vlTOPp->PS0CgG) 
                                                           >> 3U))) 
                                                    == 
                                                    (2U 
                                                     | ((0U 
                                                         == 
                                                         (3U 
                                                          & (IData)(vlTOPp->PS9O7F))) 
                                                        << 2U)))
                                                    ? 0x1cU
                                                    : 
                                                   (((4U 
                                                      | (3U 
                                                         & ((IData)(vlTOPp->PS0CgG) 
                                                            >> 3U))) 
                                                     == 
                                                     (3U 
                                                      | ((0U 
                                                          == 
                                                          (3U 
                                                           & (IData)(vlTOPp->PS9O7F))) 
                                                         << 2U)))
                                                     ? 0x18U
                                                     : 
                                                    (((4U 
                                                       | (3U 
                                                          & ((IData)(vlTOPp->PS0CgG) 
                                                             >> 3U))) 
                                                      == 
                                                      ((1U 
                                                        == 
                                                        (3U 
                                                         & (IData)(vlTOPp->PS9O7F))) 
                                                       << 2U))
                                                      ? 0x1eU
                                                      : 
                                                     (((4U 
                                                        | (3U 
                                                           & ((IData)(vlTOPp->PS0CgG) 
                                                              >> 3U))) 
                                                       == 
                                                       (1U 
                                                        | ((1U 
                                                            == 
                                                            (3U 
                                                             & (IData)(vlTOPp->PS9O7F))) 
                                                           << 2U)))
                                                       ? 0x1cU
                                                       : 
                                                      (((4U 
                                                         | (3U 
                                                            & ((IData)(vlTOPp->PS0CgG) 
                                                               >> 3U))) 
                                                        == 
                                                        (2U 
                                                         | ((1U 
                                                             == 
                                                             (3U 
                                                              & (IData)(vlTOPp->PS9O7F))) 
                                                            << 2U)))
                                                        ? 0x18U
                                                        : 0x10U)))))))
                       : (((4U | (3U & ((IData)(vlTOPp->PS0CgG) 
                                        >> 3U))) == 
                           ((2U == (3U & (IData)(vlTOPp->PS9O7F))) 
                            << 2U)) ? 0x18U : (((4U 
                                                 | (3U 
                                                    & ((IData)(vlTOPp->PS0CgG) 
                                                       >> 3U))) 
                                                == 
                                                (1U 
                                                 | ((2U 
                                                     == 
                                                     (3U 
                                                      & (IData)(vlTOPp->PS9O7F))) 
                                                    << 2U)))
                                                ? 0x10U
                                                : 0U)));
    vlTOPp->PSto9J = (((((QData)((IData)(vlTOPp->PSEDix)) 
                         << 0x20U) | (((QData)((IData)(vlTOPp->PSEDix)) 
                                       << 0x18U) | 
                                      (((QData)((IData)(vlTOPp->PSEDix)) 
                                        << 0x10U) | 
                                       (((QData)((IData)(vlTOPp->PSEDix)) 
                                         << 8U) | (QData)((IData)(vlTOPp->PSEDix)))))) 
                       & (((QData)((IData)(((0xff000000U 
                                             & ((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlTOPp->PSyt1a) 
                                                               >> 4U)))) 
                                                << 0x18U)) 
                                            | ((0xff0000U 
                                                & ((- (IData)(
                                                              (1U 
                                                               & ((IData)(vlTOPp->PSyt1a) 
                                                                  >> 3U)))) 
                                                   << 0x10U)) 
                                               | ((0xff00U 
                                                   & ((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlTOPp->PSyt1a) 
                                                                     >> 2U)))) 
                                                      << 8U)) 
                                                  | (0xffU 
                                                     & (- (IData)(
                                                                  (1U 
                                                                   & ((IData)(vlTOPp->PSyt1a) 
                                                                      >> 1U)))))))))) 
                           << 8U) | (QData)((IData)(
                                                    (0xffU 
                                                     & (- (IData)(
                                                                  (1U 
                                                                   & (IData)(vlTOPp->PSyt1a))))))))) 
                      | ((QData)((IData)(((0xff000000U 
                                           & ((- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PSyt1a) 
                                                             >> 3U)))) 
                                              << 0x18U)) 
                                          | ((0xff0000U 
                                              & ((- (IData)(
                                                            (1U 
                                                             & ((IData)(vlTOPp->PSyt1a) 
                                                                >> 2U)))) 
                                                 << 0x10U)) 
                                             | ((0xff00U 
                                                 & ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlTOPp->PSyt1a) 
                                                                   >> 1U)))) 
                                                    << 8U)) 
                                                | (0xffU 
                                                   & (- (IData)(
                                                                (1U 
                                                                 & (IData)(vlTOPp->PSyt1a)))))))))) 
                         << 8U));
    vlTOPp->PSFcBw[0U] = vlTOPp->PS4QrF;
    vlTOPp->PSFcBw[1U] = vlTOPp->PSZlO4;
    vlTOPp->PSFcBw[2U] = vlTOPp->PSE6m1;
    vlTOPp->PSFcBw[3U] = vlTOPp->PShjyR;
    vlTOPp->PSKNFO = ((IData)((vlTOPp->PSJXL6 >> 0x2bU)) 
                      & (IData)(vlTOPp->PSeBQU));
    vlTOPp->PSYAXb = ((0xeU & (IData)(vlTOPp->PSYAXb)) 
                      | ((~ (IData)(vlTOPp->PSDyBj)) 
                         & (0U != (0x1fffffffffULL 
                                   & ((vlTOPp->PSRIEn 
                                       >> 7U) & vlTOPp->PSto9J)))));
    vlTOPp->PSYAXb = ((0xdU & (IData)(vlTOPp->PSYAXb)) 
                      | (((~ ((IData)(vlTOPp->PSDyBj) 
                              >> 1U)) & (0U != (0x1fffffffU 
                                                & ((IData)(
                                                           (vlTOPp->PSHBr0 
                                                            >> 7U)) 
                                                   & (IData)(vlTOPp->PSto9J))))) 
                         << 1U));
    vlTOPp->PSYAXb = ((0xbU & (IData)(vlTOPp->PSYAXb)) 
                      | (((~ ((IData)(vlTOPp->PSDyBj) 
                              >> 2U)) & (0U != (0x1fffffffffULL 
                                                & ((vlTOPp->PSVajq 
                                                    >> 7U) 
                                                   & vlTOPp->PSto9J)))) 
                         << 2U));
    vlTOPp->PSYAXb = ((7U & (IData)(vlTOPp->PSYAXb)) 
                      | (((~ ((IData)(vlTOPp->PSDyBj) 
                              >> 3U)) & (0U != (0x1fffffffU 
                                                & ((IData)(
                                                           (vlTOPp->PSYBp6 
                                                            >> 7U)) 
                                                   & (IData)(vlTOPp->PSto9J))))) 
                         << 3U));
    vlTOPp->PSns0D = ((0xeU & (IData)(vlTOPp->PSns0D)) 
                      | ((IData)(vlTOPp->PSDyBj) & 
                         ((0U != (0x1fffffffffULL & 
                                  ((~ (vlTOPp->PSRIEn 
                                       >> 7U)) & vlTOPp->PSto9J))) 
                          | (IData)(vlTOPp->PSUtOV))));
    vlTOPp->PSns0D = ((0xdU & (IData)(vlTOPp->PSns0D)) 
                      | (0xfffffffeU & ((IData)(vlTOPp->PSDyBj) 
                                        & (((0U != 
                                             (0x1fffffffU 
                                              & ((~ (IData)(
                                                            (vlTOPp->PSHBr0 
                                                             >> 7U))) 
                                                 & (IData)(vlTOPp->PSto9J)))) 
                                            | (IData)(vlTOPp->PSUtOV)) 
                                           << 1U))));
    vlTOPp->PSns0D = ((0xbU & (IData)(vlTOPp->PSns0D)) 
                      | (0xfffffffcU & ((IData)(vlTOPp->PSDyBj) 
                                        & (((0U != 
                                             (0x1fffffffffULL 
                                              & ((~ 
                                                  (vlTOPp->PSVajq 
                                                   >> 7U)) 
                                                 & vlTOPp->PSto9J))) 
                                            | (IData)(vlTOPp->PSUtOV)) 
                                           << 2U))));
    vlTOPp->PSns0D = ((7U & (IData)(vlTOPp->PSns0D)) 
                      | (0xfffffff8U & ((IData)(vlTOPp->PSDyBj) 
                                        & (((0U != 
                                             (0x1fffffffU 
                                              & ((~ (IData)(
                                                            (vlTOPp->PSYBp6 
                                                             >> 7U))) 
                                                 & (IData)(vlTOPp->PSto9J)))) 
                                            | (IData)(vlTOPp->PSUtOV)) 
                                           << 3U))));
    vlTOPp->PSZqtE[0U] = vlTOPp->PSFcBw[0U];
    vlTOPp->PSZqtE[1U] = vlTOPp->PSFcBw[1U];
    vlTOPp->PSZqtE[2U] = vlTOPp->PSFcBw[2U];
    vlTOPp->PSZqtE[3U] = vlTOPp->PSFcBw[3U];
    vlTOPp->PSDvg7 = (0xfffffffffffULL & ((IData)(vlTOPp->PSKNFO)
                                           ? (- vlTOPp->PSJXL6)
                                           : vlTOPp->PSJXL6));
    vlTOPp->PScr3v = ((7U & (IData)(vlTOPp->PScr3v)) 
                      | (0xfffffff8U & ((((2U == (3U 
                                                  & (IData)(vlTOPp->PS9O7F))) 
                                          << 3U) & 
                                         ((IData)(vlTOPp->PSeK6w) 
                                          << 2U)) & 
                                        ((IData)(vlTOPp->PSeK6w) 
                                         << 3U))));
    vlTOPp->PScr3v = ((0xbU & (IData)(vlTOPp->PScr3v)) 
                      | (0xfffffffcU & ((((2U == (3U 
                                                  & (IData)(vlTOPp->PS9O7F))) 
                                          << 2U) & 
                                         ((IData)(vlTOPp->PSeK6w) 
                                          << 1U)) & 
                                        ((~ (IData)(vlTOPp->PSeK6w)) 
                                         << 2U))));
    vlTOPp->PScr3v = ((0xdU & (IData)(vlTOPp->PScr3v)) 
                      | ((((2U == (3U & (IData)(vlTOPp->PS9O7F))) 
                           & (~ ((IData)(vlTOPp->PSeK6w) 
                                 >> 1U))) & (IData)(vlTOPp->PSeK6w)) 
                         << 1U));
    vlTOPp->PScr3v = ((0xeU & (IData)(vlTOPp->PScr3v)) 
                      | (((2U == (3U & (IData)(vlTOPp->PS9O7F))) 
                          & (~ ((IData)(vlTOPp->PSeK6w) 
                                >> 1U))) & (~ (IData)(vlTOPp->PSeK6w))));
    vlTOPp->PSBN6x = ((7U & (IData)(vlTOPp->PSBN6x)) 
                      | (0xfffffff8U & (((1U == (3U 
                                                 & (IData)(vlTOPp->PS9O7F))) 
                                         << 3U) & (
                                                   ((~ (IData)(vlTOPp->PSFzyt)) 
                                                    << 3U) 
                                                   & ((IData)(vlTOPp->PSeK6w) 
                                                      << 2U)))));
    vlTOPp->PSBN6x = ((0xbU & (IData)(vlTOPp->PSBN6x)) 
                      | (((1U == (3U & (IData)(vlTOPp->PS9O7F))) 
                          << 2U) & ((0xfffffffcU & 
                                     ((IData)(vlTOPp->PSeK6w) 
                                      << 1U)) | ((IData)(vlTOPp->PSFzyt) 
                                                 << 2U))));
    vlTOPp->PSBN6x = ((0xdU & (IData)(vlTOPp->PSBN6x)) 
                      | (((1U == (3U & (IData)(vlTOPp->PS9O7F))) 
                          & ((~ (IData)(vlTOPp->PSFzyt)) 
                             & (~ ((IData)(vlTOPp->PSeK6w) 
                                   >> 1U)))) << 1U));
    vlTOPp->PSBN6x = ((0xeU & (IData)(vlTOPp->PSBN6x)) 
                      | ((1U == (3U & (IData)(vlTOPp->PS9O7F))) 
                         & ((~ ((IData)(vlTOPp->PSeK6w) 
                                >> 1U)) | (IData)(vlTOPp->PSFzyt))));
    vlTOPp->PSAWo4 = ((- (IData)((0U == (3U & (IData)(vlTOPp->PS9O7F))))) 
                      & (5U | ((8U & ((~ (IData)(vlTOPp->PSFzyt)) 
                                      << 3U)) | (2U 
                                                 & ((~ (IData)(vlTOPp->PSFzyt)) 
                                                    << 1U)))));
    vlTOPp->PSArNG = (0xfU & (~ (IData)(vlTOPp->PSns0D)));
    vlTOPp->PSuymv = ((0x3ffeU & (IData)(vlTOPp->PSuymv)) 
                      | (1U & ((IData)(vlTOPp->PSArNG) 
                               & (((IData)(vlTOPp->PSAWo4) 
                                   | (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PSuymv = ((0x3ffdU & (IData)(vlTOPp->PSuymv)) 
                      | (2U & ((IData)(vlTOPp->PSArNG) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PSuymv = ((0x3ffbU & (IData)(vlTOPp->PSuymv)) 
                      | (4U & ((IData)(vlTOPp->PSArNG) 
                               & ((((~ (IData)(vlTOPp->PSFzyt)) 
                                    << 2U) & (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PSuymv = ((0x3ff7U & (IData)(vlTOPp->PSuymv)) 
                      | (8U & ((IData)(vlTOPp->PSArNG) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PSuymv = ((0x3fefU & (IData)(vlTOPp->PSuymv)) 
                      | (0x10U & (((IData)(vlTOPp->PSArNG) 
                                   & ((IData)(vlTOPp->PSBN6x) 
                                      | (IData)(vlTOPp->PScr3v))) 
                                  << 4U)));
    vlTOPp->PSuymv = ((0x3fdfU & (IData)(vlTOPp->PSuymv)) 
                      | (0x20U & (((IData)(vlTOPp->PSArNG) 
                                   & (IData)(vlTOPp->PSAWo4)) 
                                  << 4U)));
    vlTOPp->PSuymv = ((0x3fbfU & (IData)(vlTOPp->PSuymv)) 
                      | (0x40U & (((IData)(vlTOPp->PSArNG) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 5U)));
    vlTOPp->PSuymv = ((0x3f7fU & (IData)(vlTOPp->PSuymv)) 
                      | (0x80U & (((IData)(vlTOPp->PSArNG) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 7U)));
    vlTOPp->PSuymv = ((0x3effU & (IData)(vlTOPp->PSuymv)) 
                      | (0x100U & (((IData)(vlTOPp->PSArNG) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 7U)));
    vlTOPp->PSuymv = ((0x3dffU & (IData)(vlTOPp->PSuymv)) 
                      | (0x200U & (((IData)(vlTOPp->PSArNG) 
                                    << 7U) & (((IData)(vlTOPp->PSAWo4) 
                                               << 7U) 
                                              | (((IData)(vlTOPp->PSFzyt) 
                                                  << 9U) 
                                                 & ((IData)(vlTOPp->PSBN6x) 
                                                    << 7U))))));
    vlTOPp->PSuymv = ((0x3bffU & (IData)(vlTOPp->PSuymv)) 
                      | (0x400U & (((IData)(vlTOPp->PSArNG) 
                                    & (IData)(vlTOPp->PScr3v)) 
                                   << 8U)));
    vlTOPp->PSuymv = ((0x37ffU & (IData)(vlTOPp->PSuymv)) 
                      | (0x800U & (((IData)(vlTOPp->PSArNG) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 8U)));
    vlTOPp->PSuymv = ((0x2fffU & (IData)(vlTOPp->PSuymv)) 
                      | (0xfffff000U & (((IData)(vlTOPp->PSArNG) 
                                         << 0xaU) & 
                                        (((IData)(vlTOPp->PSFzyt) 
                                          << 0xcU) 
                                         & ((IData)(vlTOPp->PSBN6x) 
                                            << 0xaU)))));
    vlTOPp->PSuymv = ((0x1fffU & (IData)(vlTOPp->PSuymv)) 
                      | (0x2000U & (((IData)(vlTOPp->PSArNG) 
                                     & (IData)(vlTOPp->PSAWo4)) 
                                    << 0xaU)));
    vlTOPp->PS2rzW = vlTOPp->PSuymv;
    vlTOPp->PSK6TY = vlTOPp->PS2rzW;
    vlTOPp->PSYTFS = vlTOPp->PSYAXb;
    vlTOPp->PSHF64 = vlTOPp->PSYTFS;
    vlTOPp->PS0KzH = ((0x3ffeU & (IData)(vlTOPp->PS0KzH)) 
                      | (1U & ((IData)(vlTOPp->PSHF64) 
                               & (((IData)(vlTOPp->PSAWo4) 
                                   | (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PS0KzH = ((0x3ffdU & (IData)(vlTOPp->PS0KzH)) 
                      | (2U & ((IData)(vlTOPp->PSHF64) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PS0KzH = ((0x3ffbU & (IData)(vlTOPp->PS0KzH)) 
                      | (4U & ((IData)(vlTOPp->PSHF64) 
                               & ((((~ (IData)(vlTOPp->PSFzyt)) 
                                    << 2U) & (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PS0KzH = ((0x3ff7U & (IData)(vlTOPp->PS0KzH)) 
                      | (8U & ((IData)(vlTOPp->PSHF64) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PS0KzH = ((0x3fefU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x10U & (((IData)(vlTOPp->PSHF64) 
                                   & ((IData)(vlTOPp->PSBN6x) 
                                      | (IData)(vlTOPp->PScr3v))) 
                                  << 4U)));
    vlTOPp->PS0KzH = ((0x3fdfU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x20U & (((IData)(vlTOPp->PSHF64) 
                                   & (IData)(vlTOPp->PSAWo4)) 
                                  << 4U)));
    vlTOPp->PS0KzH = ((0x3fbfU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x40U & (((IData)(vlTOPp->PSHF64) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 5U)));
    vlTOPp->PS0KzH = ((0x3f7fU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x80U & (((IData)(vlTOPp->PSHF64) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 7U)));
    vlTOPp->PS0KzH = ((0x3effU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x100U & (((IData)(vlTOPp->PSHF64) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 7U)));
    vlTOPp->PS0KzH = ((0x3dffU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x200U & (((IData)(vlTOPp->PSHF64) 
                                    << 7U) & (((IData)(vlTOPp->PSAWo4) 
                                               << 7U) 
                                              | (((IData)(vlTOPp->PSFzyt) 
                                                  << 9U) 
                                                 & ((IData)(vlTOPp->PSBN6x) 
                                                    << 7U))))));
    vlTOPp->PS0KzH = ((0x3bffU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x400U & (((IData)(vlTOPp->PSHF64) 
                                    & (IData)(vlTOPp->PScr3v)) 
                                   << 8U)));
    vlTOPp->PS0KzH = ((0x37ffU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x800U & (((IData)(vlTOPp->PSHF64) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 8U)));
    vlTOPp->PS0KzH = ((0x2fffU & (IData)(vlTOPp->PS0KzH)) 
                      | (0xfffff000U & (((IData)(vlTOPp->PSHF64) 
                                         << 0xaU) & 
                                        (((IData)(vlTOPp->PSFzyt) 
                                          << 0xcU) 
                                         & ((IData)(vlTOPp->PSBN6x) 
                                            << 0xaU)))));
    vlTOPp->PS0KzH = ((0x1fffU & (IData)(vlTOPp->PS0KzH)) 
                      | (0x2000U & (((IData)(vlTOPp->PSHF64) 
                                     & (IData)(vlTOPp->PSAWo4)) 
                                    << 0xaU)));
    vlTOPp->PSAdT6 = vlTOPp->PS0KzH;
    vlTOPp->PS1RT8 = vlTOPp->PSAdT6;
    vlTOPp->PS7tU0 = ((8U & ((0xffffff8U & ((IData)(vlTOPp->PS1RT8) 
                                            >> 4U)) 
                             | ((0x7fffff8U & ((IData)(vlTOPp->PS1RT8) 
                                               >> 5U)) 
                                | ((0x1fffff8U & ((IData)(vlTOPp->PS1RT8) 
                                                  >> 7U)) 
                                   | ((0xfffff8U & 
                                       ((IData)(vlTOPp->PS1RT8) 
                                        >> 8U)) | (
                                                   (0x7ffff8U 
                                                    & ((IData)(vlTOPp->PS1RT8) 
                                                       >> 9U)) 
                                                   | ((0x3ffff8U 
                                                       & ((IData)(vlTOPp->PS1RT8) 
                                                          >> 0xaU)) 
                                                      | (0xfffffff8U 
                                                         & (((IData)(vlTOPp->PS1RT8) 
                                                             << 2U) 
                                                            | (IData)(vlTOPp->PS1RT8)))))))))) 
                      | ((4U & ((0x7fffffcU & ((IData)(vlTOPp->PS1RT8) 
                                               >> 5U)) 
                                | ((0x3fffffcU & ((IData)(vlTOPp->PS1RT8) 
                                                  >> 6U)) 
                                   | ((0x1fffffcU & 
                                       ((IData)(vlTOPp->PS1RT8) 
                                        >> 7U)) | (
                                                   (0xfffffcU 
                                                    & ((IData)(vlTOPp->PS1RT8) 
                                                       >> 8U)) 
                                                   | ((0x7ffffcU 
                                                       & ((IData)(vlTOPp->PS1RT8) 
                                                          >> 9U)) 
                                                      | ((0xfffffffcU 
                                                          & ((IData)(vlTOPp->PS1RT8) 
                                                             << 1U)) 
                                                         | (0x7ffffffcU 
                                                            & ((IData)(vlTOPp->PS1RT8) 
                                                               >> 1U))))))))) 
                         | ((2U & ((0x1ffffffeU & ((IData)(vlTOPp->PS1RT8) 
                                                   >> 3U)) 
                                   | ((0xffffffeU & 
                                       ((IData)(vlTOPp->PS1RT8) 
                                        >> 4U)) | (
                                                   (0x7fffffeU 
                                                    & ((IData)(vlTOPp->PS1RT8) 
                                                       >> 5U)) 
                                                   | ((0x7ffffffeU 
                                                       & ((IData)(vlTOPp->PS1RT8) 
                                                          >> 1U)) 
                                                      | (0x3ffffffeU 
                                                         & ((IData)(vlTOPp->PS1RT8) 
                                                            >> 2U))))))) 
                            | (1U & ((IData)(vlTOPp->PS1RT8) 
                                     | (((IData)(vlTOPp->PS1RT8) 
                                         >> 1U) | (
                                                   ((IData)(vlTOPp->PS1RT8) 
                                                    >> 2U) 
                                                   | ((IData)(vlTOPp->PS1RT8) 
                                                      >> 3U))))))));
    vlTOPp->PS3yij = vlTOPp->PS7tU0;
    vlTOPp->PS175U = vlTOPp->PSDyBj;
    vlTOPp->PSUAQz = vlTOPp->PS175U;
    vlTOPp->PSgZ6p = ((0x3ffeU & (IData)(vlTOPp->PSgZ6p)) 
                      | (1U & ((IData)(vlTOPp->PSUAQz) 
                               & (((IData)(vlTOPp->PSAWo4) 
                                   | (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PSgZ6p = ((0x3ffdU & (IData)(vlTOPp->PSgZ6p)) 
                      | (2U & ((IData)(vlTOPp->PSUAQz) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PSgZ6p = ((0x3ffbU & (IData)(vlTOPp->PSgZ6p)) 
                      | (4U & ((IData)(vlTOPp->PSUAQz) 
                               & ((((~ (IData)(vlTOPp->PSFzyt)) 
                                    << 2U) & (IData)(vlTOPp->PSBN6x)) 
                                  | (IData)(vlTOPp->PScr3v)))));
    vlTOPp->PSgZ6p = ((0x3ff7U & (IData)(vlTOPp->PSgZ6p)) 
                      | (8U & ((IData)(vlTOPp->PSUAQz) 
                               & (IData)(vlTOPp->PScr3v))));
    vlTOPp->PSgZ6p = ((0x3fefU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x10U & (((IData)(vlTOPp->PSUAQz) 
                                   & ((IData)(vlTOPp->PSBN6x) 
                                      | (IData)(vlTOPp->PScr3v))) 
                                  << 4U)));
    vlTOPp->PSgZ6p = ((0x3fdfU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x20U & (((IData)(vlTOPp->PSUAQz) 
                                   & (IData)(vlTOPp->PSAWo4)) 
                                  << 4U)));
    vlTOPp->PSgZ6p = ((0x3fbfU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x40U & (((IData)(vlTOPp->PSUAQz) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 5U)));
    vlTOPp->PSgZ6p = ((0x3f7fU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x80U & (((IData)(vlTOPp->PSUAQz) 
                                   & (IData)(vlTOPp->PScr3v)) 
                                  << 7U)));
    vlTOPp->PSgZ6p = ((0x3effU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x100U & (((IData)(vlTOPp->PSUAQz) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 7U)));
    vlTOPp->PSgZ6p = ((0x3dffU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x200U & (((IData)(vlTOPp->PSUAQz) 
                                    << 7U) & (((IData)(vlTOPp->PSAWo4) 
                                               << 7U) 
                                              | (((IData)(vlTOPp->PSFzyt) 
                                                  << 9U) 
                                                 & ((IData)(vlTOPp->PSBN6x) 
                                                    << 7U))))));
    vlTOPp->PSgZ6p = ((0x3bffU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x400U & (((IData)(vlTOPp->PSUAQz) 
                                    & (IData)(vlTOPp->PScr3v)) 
                                   << 8U)));
    vlTOPp->PSgZ6p = ((0x37ffU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x800U & (((IData)(vlTOPp->PSUAQz) 
                                    & (IData)(vlTOPp->PSBN6x)) 
                                   << 8U)));
    vlTOPp->PSgZ6p = ((0x2fffU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0xfffff000U & (((IData)(vlTOPp->PSUAQz) 
                                         << 0xaU) & 
                                        (((IData)(vlTOPp->PSFzyt) 
                                          << 0xcU) 
                                         & ((IData)(vlTOPp->PSBN6x) 
                                            << 0xaU)))));
    vlTOPp->PSgZ6p = ((0x1fffU & (IData)(vlTOPp->PSgZ6p)) 
                      | (0x2000U & (((IData)(vlTOPp->PSUAQz) 
                                     & (IData)(vlTOPp->PSAWo4)) 
                                    << 0xaU)));
    vlTOPp->PSf3na = vlTOPp->PSgZ6p;
    vlTOPp->PSIh0c = vlTOPp->PSf3na;
    vlTOPp->PSVgn1 = ((8U & ((0xffffff8U & ((IData)(vlTOPp->PSIh0c) 
                                            >> 4U)) 
                             | ((0x7fffff8U & ((IData)(vlTOPp->PSIh0c) 
                                               >> 5U)) 
                                | ((0x1fffff8U & ((IData)(vlTOPp->PSIh0c) 
                                                  >> 7U)) 
                                   | ((0xfffff8U & 
                                       ((IData)(vlTOPp->PSIh0c) 
                                        >> 8U)) | (
                                                   (0x7ffff8U 
                                                    & ((IData)(vlTOPp->PSIh0c) 
                                                       >> 9U)) 
                                                   | ((0x3ffff8U 
                                                       & ((IData)(vlTOPp->PSIh0c) 
                                                          >> 0xaU)) 
                                                      | (0xfffffff8U 
                                                         & (((IData)(vlTOPp->PSIh0c) 
                                                             << 2U) 
                                                            | (IData)(vlTOPp->PSIh0c)))))))))) 
                      | ((4U & ((0x7fffffcU & ((IData)(vlTOPp->PSIh0c) 
                                               >> 5U)) 
                                | ((0x3fffffcU & ((IData)(vlTOPp->PSIh0c) 
                                                  >> 6U)) 
                                   | ((0x1fffffcU & 
                                       ((IData)(vlTOPp->PSIh0c) 
                                        >> 7U)) | (
                                                   (0xfffffcU 
                                                    & ((IData)(vlTOPp->PSIh0c) 
                                                       >> 8U)) 
                                                   | ((0x7ffffcU 
                                                       & ((IData)(vlTOPp->PSIh0c) 
                                                          >> 9U)) 
                                                      | ((0xfffffffcU 
                                                          & ((IData)(vlTOPp->PSIh0c) 
                                                             << 1U)) 
                                                         | (0x7ffffffcU 
                                                            & ((IData)(vlTOPp->PSIh0c) 
                                                               >> 1U))))))))) 
                         | ((2U & ((0x1ffffffeU & ((IData)(vlTOPp->PSIh0c) 
                                                   >> 3U)) 
                                   | ((0xffffffeU & 
                                       ((IData)(vlTOPp->PSIh0c) 
                                        >> 4U)) | (
                                                   (0x7fffffeU 
                                                    & ((IData)(vlTOPp->PSIh0c) 
                                                       >> 5U)) 
                                                   | ((0x7ffffffeU 
                                                       & ((IData)(vlTOPp->PSIh0c) 
                                                          >> 1U)) 
                                                      | (0x3ffffffeU 
                                                         & ((IData)(vlTOPp->PSIh0c) 
                                                            >> 2U))))))) 
                            | (1U & ((IData)(vlTOPp->PSIh0c) 
                                     | (((IData)(vlTOPp->PSIh0c) 
                                         >> 1U) | (
                                                   ((IData)(vlTOPp->PSIh0c) 
                                                    >> 2U) 
                                                   | ((IData)(vlTOPp->PSIh0c) 
                                                      >> 3U))))))));
    vlTOPp->PSsYj0 = vlTOPp->PSVgn1;
    vlTOPp->PSL7Zk = ((0xffffff00U & vlTOPp->PSL7Zk) 
                      | (0xffU & (((((- (IData)((1U 
                                                 & (IData)(vlTOPp->PS3yij)))) 
                                     | (vlTOPp->PSZqtE
                                        [0U] & (- (IData)(
                                                          (1U 
                                                           & (IData)(vlTOPp->PSK6TY)))))) 
                                    | (vlTOPp->PSZqtE
                                       [1U] & (- (IData)(
                                                         (1U 
                                                          & ((IData)(vlTOPp->PSK6TY) 
                                                             >> 1U)))))) 
                                   | (vlTOPp->PSZqtE
                                      [2U] & (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSK6TY) 
                                                            >> 2U)))))) 
                                  | (vlTOPp->PSZqtE
                                     [3U] & (- (IData)(
                                                       (1U 
                                                        & ((IData)(vlTOPp->PSK6TY) 
                                                           >> 3U))))))));
    vlTOPp->PSL7Zk = ((0xffff00ffU & vlTOPp->PSL7Zk) 
                      | (0xff00U & (((((((- (IData)(
                                                    (1U 
                                                     & ((IData)(vlTOPp->PS3yij) 
                                                        >> 1U)))) 
                                         << 8U) | (0xffffff00U 
                                                   & (vlTOPp->PSZqtE
                                                      [0U] 
                                                      & ((- (IData)(
                                                                    (1U 
                                                                     & ((IData)(vlTOPp->PSK6TY) 
                                                                        >> 4U)))) 
                                                         << 8U)))) 
                                       | ((vlTOPp->PSZqtE
                                           [1U] & (- (IData)(
                                                             (1U 
                                                              & ((IData)(vlTOPp->PSK6TY) 
                                                                 >> 5U))))) 
                                          << 8U)) | 
                                      (0xffffff00U 
                                       & (vlTOPp->PSZqtE
                                          [1U] & ((- (IData)(
                                                             (1U 
                                                              & ((IData)(vlTOPp->PSK6TY) 
                                                                 >> 6U)))) 
                                                  << 8U)))) 
                                     | (0xffffff00U 
                                        & (vlTOPp->PSZqtE
                                           [2U] & (
                                                   (- (IData)(
                                                              (1U 
                                                               & ((IData)(vlTOPp->PSK6TY) 
                                                                  >> 2U)))) 
                                                   << 8U)))) 
                                    | (0xffffff00U 
                                       & (vlTOPp->PSZqtE
                                          [3U] & ((- (IData)(
                                                             (1U 
                                                              & ((IData)(vlTOPp->PSK6TY) 
                                                                 >> 3U)))) 
                                                  << 8U))))));
    vlTOPp->PSL7Zk = ((0xff00ffffU & vlTOPp->PSL7Zk) 
                      | (0xff0000U & (((((((((- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PS3yij) 
                                                            >> 2U)))) 
                                             << 0x10U) 
                                            | (0xffff0000U 
                                               & (vlTOPp->PSZqtE
                                                  [0U] 
                                                  & ((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlTOPp->PSK6TY) 
                                                                    >> 7U)))) 
                                                     << 0x10U)))) 
                                           | ((vlTOPp->PSZqtE
                                               [1U] 
                                               & (- (IData)(
                                                            (1U 
                                                             & ((IData)(vlTOPp->PSK6TY) 
                                                                >> 8U))))) 
                                              << 0x10U)) 
                                          | (0xffff0000U 
                                             & (vlTOPp->PSZqtE
                                                [1U] 
                                                & ((- (IData)(
                                                              (1U 
                                                               & ((IData)(vlTOPp->PSK6TY) 
                                                                  >> 1U)))) 
                                                   << 0x10U)))) 
                                         | ((vlTOPp->PSZqtE
                                             [2U] & 
                                             (- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSK6TY) 
                                                            >> 9U))))) 
                                            << 0x10U)) 
                                        | (0xffff0000U 
                                           & (vlTOPp->PSZqtE
                                              [2U] 
                                              & ((- (IData)(
                                                            (1U 
                                                             & ((IData)(vlTOPp->PSK6TY) 
                                                                >> 0xaU)))) 
                                                 << 0x10U)))) 
                                       | ((vlTOPp->PSZqtE
                                           [3U] & (- (IData)(
                                                             (1U 
                                                              & ((IData)(vlTOPp->PSK6TY) 
                                                                 >> 0xbU))))) 
                                          << 0x10U)) 
                                      | (0xffff0000U 
                                         & (vlTOPp->PSZqtE
                                            [3U] & 
                                            ((- (IData)(
                                                        (1U 
                                                         & ((IData)(vlTOPp->PSK6TY) 
                                                            >> 3U)))) 
                                             << 0x10U))))));
    vlTOPp->PSL7Zk = ((0xffffffU & vlTOPp->PSL7Zk) 
                      | (0xff000000U & ((((((((((- (IData)(
                                                           (1U 
                                                            & ((IData)(vlTOPp->PS3yij) 
                                                               >> 3U)))) 
                                                << 0x18U) 
                                               | (0xff000000U 
                                                  & (vlTOPp->PSZqtE
                                                     [0U] 
                                                     & ((- (IData)(
                                                                   (1U 
                                                                    & ((IData)(vlTOPp->PSK6TY) 
                                                                       >> 7U)))) 
                                                        << 0x18U)))) 
                                              | (0xff000000U 
                                                 & ((vlTOPp->PSZqtE
                                                     [1U] 
                                                     << 0x10U) 
                                                    & ((- (IData)(
                                                                  (1U 
                                                                   & ((IData)(vlTOPp->PSK6TY) 
                                                                      >> 8U)))) 
                                                       << 0x18U)))) 
                                             | (0xff000000U 
                                                & (vlTOPp->PSZqtE
                                                   [1U] 
                                                   & ((- (IData)(
                                                                 (1U 
                                                                  & ((IData)(vlTOPp->PSK6TY) 
                                                                     >> 1U)))) 
                                                      << 0x18U)))) 
                                            | (0xff000000U 
                                               & ((vlTOPp->PSZqtE
                                                   [2U] 
                                                   << 0x10U) 
                                                  & ((- (IData)(
                                                                (1U 
                                                                 & ((IData)(vlTOPp->PSK6TY) 
                                                                    >> 0xcU)))) 
                                                     << 0x18U)))) 
                                           | (0xff000000U 
                                              & (vlTOPp->PSZqtE
                                                 [2U] 
                                                 & ((- (IData)(
                                                               (1U 
                                                                & ((IData)(vlTOPp->PSK6TY) 
                                                                   >> 0xaU)))) 
                                                    << 0x18U)))) 
                                          | ((vlTOPp->PSZqtE
                                              [3U] 
                                              & (- (IData)(
                                                           (1U 
                                                            & ((IData)(vlTOPp->PSK6TY) 
                                                               >> 0xdU))))) 
                                             << 0x18U)) 
                                         | (0xff000000U 
                                            & ((vlTOPp->PSZqtE
                                                [3U] 
                                                << 0x10U) 
                                               & ((- (IData)(
                                                             (1U 
                                                              & ((IData)(vlTOPp->PSK6TY) 
                                                                 >> 0xbU)))) 
                                                  << 0x18U)))) 
                                        | (0xff000000U 
                                           & (vlTOPp->PSZqtE
                                              [3U] 
                                              & ((- (IData)(
                                                            (1U 
                                                             & ((IData)(vlTOPp->PSK6TY) 
                                                                >> 3U)))) 
                                                 << 0x18U))))));
    vlTOPp->PSG4zQ = ((0xffffff80U & vlTOPp->PSG4zQ) 
                      | (0x7fU & vlTOPp->PSL7Zk));
    vlTOPp->PSG4zQ = ((0xffffff7fU & vlTOPp->PSG4zQ) 
                      | (0x80U & ((0xffffff80U & ((
                                                   ((~ (IData)(vlTOPp->PSermv)) 
                                                    | (~ (IData)(vlTOPp->PSTdkB))) 
                                                   << 7U) 
                                                  & vlTOPp->PSL7Zk)) 
                                  | ((((IData)(vlTOPp->PSzeQd) 
                                       & (IData)(vlTOPp->PSTdkB)) 
                                      & (IData)(vlTOPp->PSsYj0)) 
                                     << 7U))));
    vlTOPp->PSG4zQ = ((0xffff80ffU & vlTOPp->PSG4zQ) 
                      | (0x7f00U & vlTOPp->PSL7Zk));
    vlTOPp->PSG4zQ = ((0xffff7fffU & vlTOPp->PSG4zQ) 
                      | (0x8000U & ((0xffff8000U & 
                                     ((((~ (IData)(vlTOPp->PSermv)) 
                                        | (~ ((IData)(vlTOPp->PSTdkB) 
                                              >> 1U))) 
                                       << 0xfU) & vlTOPp->PSL7Zk)) 
                                    | (0xffff8000U 
                                       & ((((IData)(vlTOPp->PSzeQd) 
                                            << 0xfU) 
                                           & ((IData)(vlTOPp->PSTdkB) 
                                              << 0xeU)) 
                                          & ((IData)(vlTOPp->PSsYj0) 
                                             << 0xeU))))));
    vlTOPp->PSG4zQ = ((0xff80ffffU & vlTOPp->PSG4zQ) 
                      | (0x7f0000U & vlTOPp->PSL7Zk));
    vlTOPp->PSG4zQ = ((0xff7fffffU & vlTOPp->PSG4zQ) 
                      | (0x800000U & ((0xff800000U 
                                       & ((((~ (IData)(vlTOPp->PSermv)) 
                                            | (~ ((IData)(vlTOPp->PSTdkB) 
                                                  >> 2U))) 
                                           << 0x17U) 
                                          & vlTOPp->PSL7Zk)) 
                                      | (0xff800000U 
                                         & ((((IData)(vlTOPp->PSzeQd) 
                                              << 0x17U) 
                                             & ((IData)(vlTOPp->PSTdkB) 
                                                << 0x15U)) 
                                            & ((IData)(vlTOPp->PSsYj0) 
                                               << 0x15U))))));
    vlTOPp->PSG4zQ = ((0x80ffffffU & vlTOPp->PSG4zQ) 
                      | (0x7f000000U & vlTOPp->PSL7Zk));
    vlTOPp->PSG4zQ = ((0x7fffffffU & vlTOPp->PSG4zQ) 
                      | (0x80000000U & ((0x80000000U 
                                         & ((((~ (IData)(vlTOPp->PSermv)) 
                                              | (~ 
                                                 ((IData)(vlTOPp->PSTdkB) 
                                                  >> 3U))) 
                                             << 0x1fU) 
                                            & vlTOPp->PSL7Zk)) 
                                        | (0x80000000U 
                                           & ((((IData)(vlTOPp->PSzeQd) 
                                                << 0x1fU) 
                                               & ((IData)(vlTOPp->PSTdkB) 
                                                  << 0x1cU)) 
                                              & ((IData)(vlTOPp->PSsYj0) 
                                                 << 0x1cU))))));
    vlTOPp->PSz6WE = vlTOPp->PSG4zQ;
    vlTOPp->PST7Nk = ((0x3ffffeU & vlTOPp->PST7Nk) 
                      | (1U & ((~ (IData)((vlTOPp->PSDvg7 
                                           >> 1U))) 
                               & (~ (IData)(vlTOPp->PSDvg7)))));
    vlTOPp->PST7Nk = ((0x3ffffdU & vlTOPp->PST7Nk) 
                      | (2U & (((~ (IData)((vlTOPp->PSDvg7 
                                            >> 3U))) 
                                & (~ (IData)((vlTOPp->PSDvg7 
                                              >> 2U)))) 
                               << 1U)));
    vlTOPp->PST7Nk = ((0x3ffffbU & vlTOPp->PST7Nk) 
                      | (4U & (((~ (IData)((vlTOPp->PSDvg7 
                                            >> 5U))) 
                                & (~ (IData)((vlTOPp->PSDvg7 
                                              >> 4U)))) 
                               << 2U)));
    vlTOPp->PST7Nk = ((0x3ffff7U & vlTOPp->PST7Nk) 
                      | (8U & (((~ (IData)((vlTOPp->PSDvg7 
                                            >> 7U))) 
                                & (~ (IData)((vlTOPp->PSDvg7 
                                              >> 6U)))) 
                               << 3U)));
    vlTOPp->PST7Nk = ((0x3fffefU & vlTOPp->PST7Nk) 
                      | (0x10U & (((~ (IData)((vlTOPp->PSDvg7 
                                               >> 9U))) 
                                   & (~ (IData)((vlTOPp->PSDvg7 
                                                 >> 8U)))) 
                                  << 4U)));
    vlTOPp->PST7Nk = ((0x3fffdfU & vlTOPp->PST7Nk) 
                      | (0x20U & (((~ (IData)((vlTOPp->PSDvg7 
                                               >> 0xbU))) 
                                   & (~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0xaU)))) 
                                  << 5U)));
    vlTOPp->PST7Nk = ((0x3fffbfU & vlTOPp->PST7Nk) 
                      | (0x40U & (((~ (IData)((vlTOPp->PSDvg7 
                                               >> 0xdU))) 
                                   & (~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0xcU)))) 
                                  << 6U)));
    vlTOPp->PST7Nk = ((0x3fff7fU & vlTOPp->PST7Nk) 
                      | (0x80U & (((~ (IData)((vlTOPp->PSDvg7 
                                               >> 0xfU))) 
                                   & (~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0xeU)))) 
                                  << 7U)));
    vlTOPp->PST7Nk = ((0x3ffeffU & vlTOPp->PST7Nk) 
                      | (0x100U & (((~ (IData)((vlTOPp->PSDvg7 
                                                >> 0x11U))) 
                                    & (~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x10U)))) 
                                   << 8U)));
    vlTOPp->PST7Nk = ((0x3ffdffU & vlTOPp->PST7Nk) 
                      | (0x200U & (((~ (IData)((vlTOPp->PSDvg7 
                                                >> 0x13U))) 
                                    & (~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x12U)))) 
                                   << 9U)));
    vlTOPp->PST7Nk = ((0x3ffbffU & vlTOPp->PST7Nk) 
                      | (0x400U & (((~ (IData)((vlTOPp->PSDvg7 
                                                >> 0x15U))) 
                                    & (~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x14U)))) 
                                   << 0xaU)));
    vlTOPp->PST7Nk = ((0x3ff7ffU & vlTOPp->PST7Nk) 
                      | (0x800U & (((~ (IData)((vlTOPp->PSDvg7 
                                                >> 0x17U))) 
                                    & (~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x16U)))) 
                                   << 0xbU)));
    vlTOPp->PST7Nk = ((0x3fefffU & vlTOPp->PST7Nk) 
                      | (0x1000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0x19U))) 
                                     & (~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x18U)))) 
                                    << 0xcU)));
    vlTOPp->PST7Nk = ((0x3fdfffU & vlTOPp->PST7Nk) 
                      | (0x2000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0x1bU))) 
                                     & (~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x1aU)))) 
                                    << 0xdU)));
    vlTOPp->PST7Nk = ((0x3fbfffU & vlTOPp->PST7Nk) 
                      | (0x4000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0x1dU))) 
                                     & (~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x1cU)))) 
                                    << 0xeU)));
    vlTOPp->PST7Nk = ((0x3f7fffU & vlTOPp->PST7Nk) 
                      | (0x8000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                 >> 0x1fU))) 
                                     & (~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x1eU)))) 
                                    << 0xfU)));
    vlTOPp->PST7Nk = ((0x3effffU & vlTOPp->PST7Nk) 
                      | (0x10000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x21U))) 
                                      & (~ (IData)(
                                                   (vlTOPp->PSDvg7 
                                                    >> 0x20U)))) 
                                     << 0x10U)));
    vlTOPp->PST7Nk = ((0x3dffffU & vlTOPp->PST7Nk) 
                      | (0x20000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x23U))) 
                                      & (~ (IData)(
                                                   (vlTOPp->PSDvg7 
                                                    >> 0x22U)))) 
                                     << 0x11U)));
    vlTOPp->PST7Nk = ((0x3bffffU & vlTOPp->PST7Nk) 
                      | (0x40000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x25U))) 
                                      & (~ (IData)(
                                                   (vlTOPp->PSDvg7 
                                                    >> 0x24U)))) 
                                     << 0x12U)));
    vlTOPp->PST7Nk = ((0x37ffffU & vlTOPp->PST7Nk) 
                      | (0x80000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                  >> 0x27U))) 
                                      & (~ (IData)(
                                                   (vlTOPp->PSDvg7 
                                                    >> 0x26U)))) 
                                     << 0x13U)));
    vlTOPp->PST7Nk = ((0x2fffffU & vlTOPp->PST7Nk) 
                      | (0x100000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x29U))) 
                                       & (~ (IData)(
                                                    (vlTOPp->PSDvg7 
                                                     >> 0x28U)))) 
                                      << 0x14U)));
    vlTOPp->PST7Nk = ((0x1fffffU & vlTOPp->PST7Nk) 
                      | (0x200000U & (((~ (IData)((vlTOPp->PSDvg7 
                                                   >> 0x2bU))) 
                                       & (~ (IData)(
                                                    (vlTOPp->PSDvg7 
                                                     >> 0x2aU)))) 
                                      << 0x15U)));
    vlTOPp->PS7bTi = ((0xffffffffffcULL & vlTOPp->PS7bTi) 
                      | (IData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                << 1U)) 
                                         | (1U & ((~ (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 1U))) 
                                                  & (IData)(vlTOPp->PSDvg7)))))));
    vlTOPp->PS7bTi = ((0xffffffffff3ULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & vlTOPp->PST7Nk) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 3U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 2U))))))) 
                         << 2U));
    vlTOPp->PS7bTi = ((0xfffffffffcfULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 1U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 5U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 4U))))))) 
                         << 4U));
    vlTOPp->PS7bTi = ((0xfffffffff3fULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 2U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 7U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 6U))))))) 
                         << 6U));
    vlTOPp->PS7bTi = ((0xffffffffcffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 3U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 9U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 8U))))))) 
                         << 8U));
    vlTOPp->PS7bTi = ((0xffffffff3ffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 4U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0xbU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0xaU))))))) 
                         << 0xaU));
    vlTOPp->PS7bTi = ((0xfffffffcfffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 5U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0xdU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0xcU))))))) 
                         << 0xcU));
    vlTOPp->PS7bTi = ((0xfffffff3fffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 6U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0xfU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0xeU))))))) 
                         << 0xeU));
    vlTOPp->PS7bTi = ((0xffffffcffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 7U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x11U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x10U))))))) 
                         << 0x10U));
    vlTOPp->PS7bTi = ((0xffffff3ffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 8U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x13U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x12U))))))) 
                         << 0x12U));
    vlTOPp->PS7bTi = ((0xfffffcfffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 9U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x15U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x14U))))))) 
                         << 0x14U));
    vlTOPp->PS7bTi = ((0xfffff3fffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xaU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x17U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x16U))))))) 
                         << 0x16U));
    vlTOPp->PS7bTi = ((0xffffcffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xbU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x19U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x18U))))))) 
                         << 0x18U));
    vlTOPp->PS7bTi = ((0xffff3ffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xcU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x1bU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x1aU))))))) 
                         << 0x1aU));
    vlTOPp->PS7bTi = ((0xfffcfffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xdU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x1dU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x1cU))))))) 
                         << 0x1cU));
    vlTOPp->PS7bTi = ((0xfff3fffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xeU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x1fU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x1eU))))))) 
                         << 0x1eU));
    vlTOPp->PS7bTi = ((0xffcffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0xfU)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x21U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x20U))))))) 
                         << 0x20U));
    vlTOPp->PS7bTi = ((0xff3ffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0x10U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x23U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x22U))))))) 
                         << 0x22U));
    vlTOPp->PS7bTi = ((0xfcfffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0x11U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x25U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x24U))))))) 
                         << 0x24U));
    vlTOPp->PS7bTi = ((0xf3fffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0x12U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x27U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x26U))))))) 
                         << 0x26U));
    vlTOPp->PS7bTi = ((0xcffffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0x13U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x29U))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x28U))))))) 
                         << 0x28U));
    vlTOPp->PS7bTi = ((0x3ffffffffffULL & vlTOPp->PS7bTi) 
                      | ((QData)((IData)(((2U & (vlTOPp->PST7Nk 
                                                 >> 0x14U)) 
                                          | (1U & (
                                                   (~ (IData)(
                                                              (vlTOPp->PSDvg7 
                                                               >> 0x2bU))) 
                                                   & (IData)(
                                                             (vlTOPp->PSDvg7 
                                                              >> 0x2aU))))))) 
                         << 0x2aU));
    vlTOPp->PSDD6s = ((0x1fffffff8ULL & vlTOPp->PSDD6s) 
                      | (IData)((IData)(((1U & (IData)(
                                                       (vlTOPp->PS7bTi 
                                                        >> 3U)))
                                          ? ((4U & 
                                              ((IData)(
                                                       (vlTOPp->PS7bTi 
                                                        >> 1U)) 
                                               << 2U)) 
                                             | ((2U 
                                                 & ((~ (IData)(
                                                               (vlTOPp->PS7bTi 
                                                                >> 1U))) 
                                                    << 1U)) 
                                                | (1U 
                                                   & (IData)(vlTOPp->PS7bTi))))
                                          : (1U & (IData)(
                                                          (vlTOPp->PS7bTi 
                                                           >> 2U)))))));
    vlTOPp->PSDD6s = ((0x1ffffffc7ULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 7U)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 5U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 5U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 4U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 6U)))))) 
                         << 3U));
    vlTOPp->PSDD6s = ((0x1fffffe3fULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0xbU)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 9U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 9U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 8U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0xaU)))))) 
                         << 6U));
    vlTOPp->PSDD6s = ((0x1fffff1ffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0xfU)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0xdU)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0xdU))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0xcU)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0xeU)))))) 
                         << 9U));
    vlTOPp->PSDD6s = ((0x1ffff8fffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x13U)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x11U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x11U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x10U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x12U)))))) 
                         << 0xcU));
    vlTOPp->PSDD6s = ((0x1fffc7fffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x17U)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x15U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x15U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x14U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x16U)))))) 
                         << 0xfU));
    vlTOPp->PSDD6s = ((0x1ffe3ffffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x1bU)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x19U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x19U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x18U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x1aU)))))) 
                         << 0x12U));
    vlTOPp->PSDD6s = ((0x1ff1fffffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x1fU)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x1dU)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x1dU))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x1cU)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x1eU)))))) 
                         << 0x15U));
    vlTOPp->PSDD6s = ((0x1f8ffffffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x23U)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x21U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x21U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x20U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x22U)))))) 
                         << 0x18U));
    vlTOPp->PSDD6s = ((0x1c7ffffffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x27U)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x25U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x25U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x24U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x26U)))))) 
                         << 0x1bU));
    vlTOPp->PSDD6s = ((0x3fffffffULL & vlTOPp->PSDD6s) 
                      | ((QData)((IData)(((1U & (IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x2bU)))
                                           ? ((4U & 
                                               ((IData)(
                                                        (vlTOPp->PS7bTi 
                                                         >> 0x29U)) 
                                                << 2U)) 
                                              | ((2U 
                                                  & ((~ (IData)(
                                                                (vlTOPp->PS7bTi 
                                                                 >> 0x29U))) 
                                                     << 1U)) 
                                                 | (1U 
                                                    & (IData)(
                                                              (vlTOPp->PS7bTi 
                                                               >> 0x28U)))))
                                           : (1U & (IData)(
                                                           (vlTOPp->PS7bTi 
                                                            >> 0x2aU)))))) 
                         << 0x1eU));
    vlTOPp->PSq1VQ = ((0xfffff0U & vlTOPp->PSq1VQ) 
                      | (7U & (IData)(vlTOPp->PSDD6s)));
    vlTOPp->PSq1VQ = ((0xffff0fU & vlTOPp->PSq1VQ) 
                      | (((1U & (IData)((vlTOPp->PSDD6s 
                                         >> 8U))) ? 
                          ((8U & ((IData)((vlTOPp->PSDD6s 
                                           >> 5U)) 
                                  << 3U)) | ((4U & 
                                              ((~ (IData)(
                                                          (vlTOPp->PSDD6s 
                                                           >> 5U))) 
                                               << 2U)) 
                                             | (3U 
                                                & (IData)(
                                                          (vlTOPp->PSDD6s 
                                                           >> 3U)))))
                           : (3U & (IData)((vlTOPp->PSDD6s 
                                            >> 6U)))) 
                         << 4U));
    vlTOPp->PSq1VQ = ((0xfff0ffU & vlTOPp->PSq1VQ) 
                      | (((1U & (IData)((vlTOPp->PSDD6s 
                                         >> 0xeU)))
                           ? ((8U & ((IData)((vlTOPp->PSDD6s 
                                              >> 0xbU)) 
                                     << 3U)) | ((4U 
                                                 & ((~ (IData)(
                                                               (vlTOPp->PSDD6s 
                                                                >> 0xbU))) 
                                                    << 2U)) 
                                                | (3U 
                                                   & (IData)(
                                                             (vlTOPp->PSDD6s 
                                                              >> 9U)))))
                           : (3U & (IData)((vlTOPp->PSDD6s 
                                            >> 0xcU)))) 
                         << 8U));
    vlTOPp->PSq1VQ = ((0xff0fffU & vlTOPp->PSq1VQ) 
                      | (((1U & (IData)((vlTOPp->PSDD6s 
                                         >> 0x14U)))
                           ? ((8U & ((IData)((vlTOPp->PSDD6s 
                                              >> 0x11U)) 
                                     << 3U)) | ((4U 
                                                 & ((~ (IData)(
                                                               (vlTOPp->PSDD6s 
                                                                >> 0x11U))) 
                                                    << 2U)) 
                                                | (3U 
                                                   & (IData)(
                                                             (vlTOPp->PSDD6s 
                                                              >> 0xfU)))))
                           : (3U & (IData)((vlTOPp->PSDD6s 
                                            >> 0x12U)))) 
                         << 0xcU));
    vlTOPp->PSq1VQ = ((0xf0ffffU & vlTOPp->PSq1VQ) 
                      | (((1U & (IData)((vlTOPp->PSDD6s 
                                         >> 0x1aU)))
                           ? ((8U & ((IData)((vlTOPp->PSDD6s 
                                              >> 0x17U)) 
                                     << 3U)) | ((4U 
                                                 & ((~ (IData)(
                                                               (vlTOPp->PSDD6s 
                                                                >> 0x17U))) 
                                                    << 2U)) 
                                                | (3U 
                                                   & (IData)(
                                                             (vlTOPp->PSDD6s 
                                                              >> 0x15U)))))
                           : (3U & (IData)((vlTOPp->PSDD6s 
                                            >> 0x18U)))) 
                         << 0x10U));
    vlTOPp->PSq1VQ = ((0xfffffU & vlTOPp->PSq1VQ) | 
                      (((1U & (IData)((vlTOPp->PSDD6s 
                                       >> 0x20U))) ? 
                        ((8U & ((IData)((vlTOPp->PSDD6s 
                                         >> 0x1dU)) 
                                << 3U)) | ((4U & ((~ (IData)(
                                                             (vlTOPp->PSDD6s 
                                                              >> 0x1dU))) 
                                                  << 2U)) 
                                           | (3U & (IData)(
                                                           (vlTOPp->PSDD6s 
                                                            >> 0x1bU)))))
                         : (3U & (IData)((vlTOPp->PSDD6s 
                                          >> 0x1eU)))) 
                       << 0x14U));
    vlTOPp->PSXWWF = ((0x7fe0U & (IData)(vlTOPp->PSXWWF)) 
                      | ((0x80U & vlTOPp->PSq1VQ) ? 
                         ((0x10U & (vlTOPp->PSq1VQ 
                                    << 1U)) | ((8U 
                                                & ((~ 
                                                    (vlTOPp->PSq1VQ 
                                                     >> 3U)) 
                                                   << 3U)) 
                                               | (7U 
                                                  & vlTOPp->PSq1VQ)))
                          : (7U & (vlTOPp->PSq1VQ >> 4U))));
    vlTOPp->PSXWWF = ((0x7c1fU & (IData)(vlTOPp->PSXWWF)) 
                      | (((0x8000U & vlTOPp->PSq1VQ)
                           ? ((0x10U & (vlTOPp->PSq1VQ 
                                        >> 7U)) | (
                                                   (8U 
                                                    & ((~ 
                                                        (vlTOPp->PSq1VQ 
                                                         >> 0xbU)) 
                                                       << 3U)) 
                                                   | (7U 
                                                      & (vlTOPp->PSq1VQ 
                                                         >> 8U))))
                           : (7U & (vlTOPp->PSq1VQ 
                                    >> 0xcU))) << 5U));
    vlTOPp->PSXWWF = ((0x3ffU & (IData)(vlTOPp->PSXWWF)) 
                      | (((0x800000U & vlTOPp->PSq1VQ)
                           ? ((0x10U & (vlTOPp->PSq1VQ 
                                        >> 0xfU)) | 
                              ((8U & ((~ (vlTOPp->PSq1VQ 
                                          >> 0x13U)) 
                                      << 3U)) | (7U 
                                                 & (vlTOPp->PSq1VQ 
                                                    >> 0x10U))))
                           : (7U & (vlTOPp->PSq1VQ 
                                    >> 0x14U))) << 0xaU));
    vlTOPp->PSMcHE = ((0xfc0U & (IData)(vlTOPp->PSMcHE)) 
                      | (0x1fU & (IData)(vlTOPp->PSXWWF)));
    vlTOPp->PSMcHE = ((0x3fU & (IData)(vlTOPp->PSMcHE)) 
                      | (((0x4000U & (IData)(vlTOPp->PSXWWF))
                           ? ((0x20U & ((IData)(vlTOPp->PSXWWF) 
                                        >> 4U)) | (
                                                   (0x10U 
                                                    & ((~ 
                                                        ((IData)(vlTOPp->PSXWWF) 
                                                         >> 9U)) 
                                                       << 4U)) 
                                                   | (0xfU 
                                                      & ((IData)(vlTOPp->PSXWWF) 
                                                         >> 5U))))
                           : (0xfU & ((IData)(vlTOPp->PSXWWF) 
                                      >> 0xaU))) << 6U));
    vlTOPp->PStIIF = ((0x800U & (IData)(vlTOPp->PSMcHE))
                       ? ((0x40U & ((IData)(vlTOPp->PSMcHE) 
                                    << 1U)) | ((0x20U 
                                                & ((~ 
                                                    ((IData)(vlTOPp->PSMcHE) 
                                                     >> 5U)) 
                                                   << 5U)) 
                                               | (0x1fU 
                                                  & (IData)(vlTOPp->PSMcHE))))
                       : (0x1fU & ((IData)(vlTOPp->PSMcHE) 
                                   >> 6U)));
    vlTOPp->PSznKE = ((0xff800000U & vlTOPp->PSznKE) 
                      | (0x7fffffU & (IData)((0x7fffffULL 
                                              & ((vlTOPp->PSDvg7 
                                                  << 
                                                  (0x3fU 
                                                   & (IData)(vlTOPp->PStIIF))) 
                                                 >> 0x14U)))));
    vlTOPp->PSznKE = ((0x7fffffU & vlTOPp->PSznKE) 
                      | (((IData)(vlTOPp->PSKNFO) << 0x1fU) 
                         | (0x7f800000U & ((((IData)(0xaaU) 
                                             - (0x3fU 
                                                & (IData)(vlTOPp->PStIIF))) 
                                            - (IData)(vlTOPp->PS0CgG)) 
                                           << 0x17U))));
    vlTOPp->PScGhQ = (vlTOPp->PSz6WE | ((- (IData)(
                                                   (1U 
                                                    & (~ 
                                                       ((((IData)(
                                                                  (vlTOPp->PS9O7F 
                                                                   >> 9U)) 
                                                          & (IData)(vlTOPp->PSKNFO)) 
                                                         | (0x3fffffU 
                                                            == vlTOPp->PST7Nk)) 
                                                        | (3U 
                                                           != 
                                                           (3U 
                                                            & (IData)(vlTOPp->PS9O7F)))))))) 
                                        & vlTOPp->PSznKE));
    if ((0U == (7U & (IData)((vlTOPp->PSgGSt >> 0x12U))))) {
        vlTOPp->PS4xrl = 0ULL;
    } else {
        if ((1U == (7U & (IData)((vlTOPp->PSgGSt >> 0x12U))))) {
            vlTOPp->PS4xrl = vlTOPp->PStzlh;
        } else {
            if ((2U == (7U & (IData)((vlTOPp->PSgGSt 
                                      >> 0x12U))))) {
                vlTOPp->PS4xrl = (((QData)((IData)(vlTOPp->PScGhQ)) 
                                   << 0x20U) | (QData)((IData)(vlTOPp->PScGhQ)));
            } else {
                if ((3U == (7U & (IData)((vlTOPp->PSgGSt 
                                          >> 0x12U))))) {
                    vlTOPp->PS4xrl = (((QData)((IData)(vlTOPp->PSoDZw)) 
                                       << 0x20U) | (QData)((IData)(vlTOPp->PSoDZw)));
                } else {
                    if ((4U == (7U & (IData)((vlTOPp->PSgGSt 
                                              >> 0x12U))))) {
                        vlTOPp->PS4xrl = vlTOPp->PSuviw;
                    }
                }
            }
        }
    }
    if ((0U == (7U & (IData)((vlTOPp->PSgGSt >> 0x2aU))))) {
        vlTOPp->PS8ugQ = 0ULL;
    } else {
        if ((4U == (7U & (IData)((vlTOPp->PSgGSt >> 0x2aU))))) {
            vlTOPp->PS8ugQ = 0ULL;
        } else {
            if ((1U == (7U & (IData)((vlTOPp->PSgGSt 
                                      >> 0x2aU))))) {
                vlTOPp->PS8ugQ = 0x424d3134ULL;
            } else {
                if ((2U == (7U & (IData)((vlTOPp->PSgGSt 
                                          >> 0x2aU))))) {
                    vlTOPp->PS8ugQ = (QData)((IData)(vlTOPp->PScGhQ));
                } else {
                    if ((3U == (7U & (IData)((vlTOPp->PSgGSt 
                                              >> 0x2aU))))) {
                        vlTOPp->PS8ugQ = (QData)((IData)(
                                                         (0x1fffffU 
                                                          & (IData)(vlTOPp->PS9O7F))));
                    } else {
                        if ((5U == (7U & (IData)((vlTOPp->PSgGSt 
                                                  >> 0x2aU))))) {
                            vlTOPp->PS8ugQ = vlTOPp->PSam4P;
                        } else {
                            if ((6U == (7U & (IData)(
                                                     (vlTOPp->PSgGSt 
                                                      >> 0x2aU))))) {
                                vlTOPp->PS8ugQ = (((QData)((IData)(
                                                                   vlTOPp->PSoC62
                                                                   [1U])) 
                                                   << 0x20U) 
                                                  | (QData)((IData)(
                                                                    vlTOPp->PSoC62
                                                                    [0U])));
                            }
                        }
                    }
                }
            }
        }
    }
    vlTOPp->CPRDATA = ((IData)(vlTOPp->bypass_cmd_buffer_i)
                        ? vlTOPp->PS8ugQ : ((IData)(vlTOPp->bypass_cmd_buffer_i)
                                             ? 0ULL
                                             : vlTOPp->PS8ugQ));
}
