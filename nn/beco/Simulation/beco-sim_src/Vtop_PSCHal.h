// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtop.h for the primary calling header

#ifndef _VTOP_PSCHAL_H_
#define _VTOP_PSCHAL_H_  // guard

#include "verilated_heavy.h"

//==========

class Vtop_PS5lFc;

//----------

VL_MODULE(Vtop_PSCHal) {
  public:
    
    // PORTS
    VL_IN8(PS6RFC,0,0);
    VL_IN8(PSm25r,1,0);
    VL_IN8(PSFwbU,0,0);
    VL_IN8(PSBOMu,0,0);
    VL_IN64(PSy21q,63,0);
    VL_OUT64(PSvbmJ,63,0);
    
    // LOCAL SIGNALS
    CData PSpVVt;
    CData PSJpTD;
    CData PS0nsT;
    CData PSDrcB;
    
    // LOCAL VARIABLES
    IData PSBVB1;
    IData PSlq5s;
    
    // INTERNAL VARIABLES
  private:
    Vtop_PS5lFc* __VlSymsp;  // Symbol table
  public:
    
    // CONSTRUCTORS
  private:
    VL_UNCOPYABLE(Vtop_PSCHal);  ///< Copying not allowed
  public:
    Vtop_PSCHal(const char* name = "TOP");
    ~Vtop_PSCHal();
    
    // INTERNAL METHODS
    void PSifIT(Vtop_PS5lFc* symsp, bool first);
    void PShsPX(Vtop_PS5lFc* __restrict vlSymsp);
    void PSAykH(Vtop_PS5lFc* __restrict vlSymsp);
    void PSmkNa(Vtop_PS5lFc* __restrict vlSymsp);
    void PSQsPU(Vtop_PS5lFc* __restrict vlSymsp);
    void PS3BwG(Vtop_PS5lFc* __restrict vlSymsp);
    void PSkwcd(Vtop_PS5lFc* __restrict vlSymsp);
    void PSVxxt(Vtop_PS5lFc* __restrict vlSymsp);
    void PSRnHk(Vtop_PS5lFc* __restrict vlSymsp);
    void PSnrTy(Vtop_PS5lFc* __restrict vlSymsp);
    void PSQAJC(Vtop_PS5lFc* __restrict vlSymsp);
    void PScPAX(Vtop_PS5lFc* __restrict vlSymsp);
    void PSpBt5(Vtop_PS5lFc* __restrict vlSymsp);
    void PSE9rA(Vtop_PS5lFc* __restrict vlSymsp);
    void PSebia(Vtop_PS5lFc* __restrict vlSymsp);
    void PSEBpH(Vtop_PS5lFc* __restrict vlSymsp);
    void PSqa6q(Vtop_PS5lFc* __restrict vlSymsp);
    void PS61BZ(Vtop_PS5lFc* __restrict vlSymsp);
    void PSeRkU(Vtop_PS5lFc* __restrict vlSymsp);
    void PSMSqC(Vtop_PS5lFc* __restrict vlSymsp);
    void PS4xTV(Vtop_PS5lFc* __restrict vlSymsp);
    void PSQgyF(Vtop_PS5lFc* __restrict vlSymsp);
    void PSGhSE(Vtop_PS5lFc* __restrict vlSymsp);
    void PS73nT(Vtop_PS5lFc* __restrict vlSymsp);
    void PSfWAu(Vtop_PS5lFc* __restrict vlSymsp);
    void PSEN5C(Vtop_PS5lFc* __restrict vlSymsp);
    void PS1hwC(Vtop_PS5lFc* __restrict vlSymsp);
    void PSgvEq(Vtop_PS5lFc* __restrict vlSymsp);
    void PSJxcI(Vtop_PS5lFc* __restrict vlSymsp);
    void PSnzys(Vtop_PS5lFc* __restrict vlSymsp);
    void PSANyC(Vtop_PS5lFc* __restrict vlSymsp);
    void PScAdh(Vtop_PS5lFc* __restrict vlSymsp);
    void PS2vZm(Vtop_PS5lFc* __restrict vlSymsp);
    void PSiVoU(Vtop_PS5lFc* __restrict vlSymsp);
  private:
    void PSxCDs() VL_ATTR_COLD;
  public:
    void PSgHXp(Vtop_PS5lFc* __restrict vlSymsp);
    void PSn7mx(Vtop_PS5lFc* __restrict vlSymsp);
    void PSQKR9(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSsWpA(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSAIAT(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSjeep(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSydOc(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSAtzc(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSoADH(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSdZOo(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSTC8m(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSRXzH(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PS8st3(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSO63Y(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSmKbq(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSWMTQ(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSt1xV(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSMAYP(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSyPqy(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PS9g96(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSrErL(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSinoK(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSk8ek(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSaJLq(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSSL7y(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSybtx(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSbFuC(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSqmW3(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSk3Y0(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSbTfB(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSMoAk(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSB1vs(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSln23(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    void PSGAOU(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);

//----------


#endif  // guard
