// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary design header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef _VTOP_H_
#define _VTOP_H_  // guard

#include "verilated_heavy.h"

//==========

class Vtop_PS5lFc;
class Vtop_PSCHal;


//----------

VL_MODULE(Vtop) {
  public:
    // CELLS
    // Public to allow access to /*verilator_public*/ items;
    // otherwise the application code can consider these internals.
    Vtop_PSCHal* PSu8vX;
    Vtop_PSCHal* PScnPq;
    Vtop_PSCHal* PS0Xr7;
    Vtop_PSCHal* PS1EyH;
    Vtop_PSCHal* PSGKqm;
    Vtop_PSCHal* PSHboh;
    Vtop_PSCHal* PSsFL2;
    Vtop_PSCHal* PS3UYc;
    Vtop_PSCHal* PSAkJ9;
    Vtop_PSCHal* PSSNlZ;
    Vtop_PSCHal* PS3xJD;
    Vtop_PSCHal* PSOmRi;
    Vtop_PSCHal* PSSKi7;
    Vtop_PSCHal* PSSrOK;
    Vtop_PSCHal* PSMQMu;
    Vtop_PSCHal* PSOV8Y;
    Vtop_PSCHal* PSQuCl;
    Vtop_PSCHal* PSZfsq;
    Vtop_PSCHal* PSezQ4;
    Vtop_PSCHal* PSxxp3;
    Vtop_PSCHal* PSOIzo;
    Vtop_PSCHal* PS9kUo;
    Vtop_PSCHal* PSfp7w;
    Vtop_PSCHal* PSTSos;
    Vtop_PSCHal* PSvAPV;
    Vtop_PSCHal* PSAdap;
    Vtop_PSCHal* PS1wIT;
    Vtop_PSCHal* PSdwB5;
    Vtop_PSCHal* PS5VR5;
    Vtop_PSCHal* PS3iLF;
    Vtop_PSCHal* PSBw0N;
    Vtop_PSCHal* PSapqm;
    
    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(clk,0,0);
    VL_IN8(rst_n,0,0);
    VL_IN8(scan_mode,0,0);
    VL_IN8(enable_i,0,0);
    VL_IN8(auto_enable_i,0,0);
    VL_IN8(bypass_cmd_buffer_i,0,0);
    VL_IN8(CPCDP,0,0);
    VL_IN8(CPMCR,0,0);
    VL_IN8(CPMRC,0,0);
    VL_IN8(CPSIZE,0,0);
    VL_IN8(CPNUM,2,0);
    VL_IN8(CPVALID,0,0);
    VL_OUT8(CPREADY,0,0);
    VL_OUT8(CPERROR,0,0);
    VL_IN16(CPREGS,11,0);
    VL_IN16(CPOPC,8,0);
    VL_IN64(CPWDATA,63,0);
    VL_OUT64(CPRDATA,63,0);
    
    // LOCAL SIGNALS
    // Internals; generally not touched by application code
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        CData PSHOUj;
        CData PSapX5;
        CData PS7C2U;
        CData PSUDpA;
        CData PSIxPC;
        CData PSd5Zh;
        CData PSU5QH;
        CData PSLiXb;
        CData PSOksm;
        CData PSzcVn;
        CData PSdwOG;
        CData PSwU9d;
        CData PSn0AZ;
        CData PSmG0j;
        CData PSBzWM;
        CData PS0GMK;
        CData PSpwYx;
        CData PStyll;
        CData PS9sgf;
        CData PSA91X;
        CData PS72Op;
        CData PSgzmY;
        CData PS7fi3;
        CData PSsG2o;
        CData PSBX14;
        CData PSvvo9;
        CData PSW7xI;
        CData PSXauw;
        CData PSfoh3;
        CData PSDupz;
        CData PS1Kze;
        CData PSA55S;
        CData PSmXox;
        CData PSIBIl;
        CData PS8b2k;
        CData PS0Bpl;
        CData PShSkw;
        CData PSG83Y;
        CData PSlaJ4;
        CData PSJWTq;
        CData PSMx7r;
        CData PSsUym;
        CData PSdBBF;
        CData PSiwSg;
        CData PSZJSX;
        CData PSUWeg;
        CData PSWFE1;
        CData PSB7BJ;
        CData PSgb70;
        CData PS2Q17;
        CData PSOfWn;
        CData PSMyB7;
        CData PSULuG;
        CData PSIhM9;
        CData PSUvgA;
        CData PSzUqX;
        CData PSHP05;
        CData PSBWR8;
        CData PSnRdT;
        CData PSiwtz;
        CData PSVHJ8;
        CData PSAWXO;
        CData PSBGIU;
        CData PSuO3M;
    };
    struct {
        CData PS22kr;
        CData PSeRLx;
        CData PSl9qC;
        QData PSPAAT;
        CData PSKU8q;
        CData PSmicp;
        CData PSB7Mx;
        CData PSWBst;
        SData PSBOlZ;
        CData PSBQBr;
        CData PSdexP;
        CData PSCNEK;
        CData PSdeqH;
        CData PSMNgS;
        CData PSUQ2p;
        CData PS7rZC;
        CData PSDVPX;
        CData PSYpCy;
        CData PS3t72;
        CData PSr4Yb;
        CData PSuaB6;
        CData PSnipo;
        CData PS9kUw;
        CData PSuHr6;
        CData PSfn7o;
        CData PSEnoe;
        CData PS8n2F;
        CData PSAAvn;
        CData PSbiBT;
        CData PScA6b;
        CData PShx8v;
        CData PSiyhc;
        CData PSF9zV;
        CData PSAaoP;
        CData PSe1l8;
        CData PSQBMk;
        CData PScm90;
        CData PS7wBP;
        CData PSdXQ4;
        CData PSMLQP;
        CData PS1Cew;
        CData PSVO7y;
        CData PSJeIN;
        CData PSPzFh;
        CData PSVNnD;
        CData PSsOId;
        CData PSqIQ4;
        CData PSC61T;
        CData PSFzyt;
        CData PSeBQU;
        CData PSLzKc;
        CData PShK44;
        CData PS3Cf0;
        CData PSTWo8;
        CData PSNMVQ;
        CData PSBBDt;
        CData PSbBp6;
        CData PS7TJU;
        CData PSryQ1;
        CData PSDYxL;
        CData PSJyGT;
        CData PSJig2;
        CData PSfXdo;
        CData PSFY3A;
    };
    struct {
        CData PSDyBj;
        CData PS0CgG;
        CData PSeK6w;
        CData PSW6ex;
        CData PSYAXb;
        CData PSns0D;
        CData PSUtOV;
        CData PSermv;
        CData PSzeQd;
        CData PSQ02I;
        CData PSY95q;
        CData PSn4iI;
        CData PSEDix;
        CData PSyt1a;
        CData PSKNFO;
        CData PStIIF;
        SData PSMcHE;
        SData PSXWWF;
        IData PSq1VQ;
        QData PSDD6s;
        CData PSAWo4;
        CData PSBN6x;
        CData PScr3v;
        CData PS3yij;
        CData PSsYj0;
        CData PSTdkB;
        CData PSL7TJ;
        CData PSoIht;
        CData PSBfjw;
        CData PSlVO1;
        CData PSlsns;
        CData PSOBCM;
        CData PSiVZ8;
        CData PSUcrs;
        CData PSFZAP;
        CData PSPHbz;
        CData PSqqyY;
        CData PSuoYd;
        CData PSfYNR;
        CData PSPvgg;
        CData PS5sEU;
        CData PSdioD;
        CData PSMhqT;
        CData PS0TcR;
        CData PSHeAx;
        CData PSIkY9;
        CData PSGICP;
        CData PSGcYk;
        CData PShadN;
        CData PSXZ0C;
        CData PSh1Vj;
        CData PSfPpK;
        CData PSIFUK;
        CData PStRHg;
        CData PSdWct;
        CData PSeiNI;
        CData PSlTzP;
        CData PSQ6AV;
        CData PS7yFp;
        CData PSWUid;
        CData PSTrjy;
        CData PSaqnL;
        CData PSomLH;
        IData PSQ3Lq;
    };
    struct {
        CData PSnO2I;
        CData PStJuZ;
        CData PS6rt8;
        CData PS3cWl;
        CData PSbQ6j;
        CData PSvau0;
        SData PSHTo2;
        IData PSnfsO;
        CData PSGVKP;
        CData PSTM3P;
        CData PSWsuZ;
        CData PSevQW;
        CData PS1ebX;
        CData PS73wa;
        CData PSeZ8Z;
        CData PSLRBS;
        CData PS4dnI;
        CData PSgQ5s;
        CData PSswX8;
        CData PSTHQo;
        CData PSlYJK;
        CData PSIhfB;
        CData PSijDA;
        CData PSvq3S;
        CData PSxuSd;
        CData PSv3Db;
        CData PSHO4j;
        CData PSBnyd;
        CData PSZDoI;
        CData PSHxLD;
        CData PSB2wR;
        CData PS4r6Y;
        CData PSC1Ie;
        CData PStlE0;
        CData PSXaNr;
        CData PSaPTA;
        CData PSRmAC;
        CData PSoMiO;
        CData PShmEc;
        CData PSL88w;
        CData PSrjO1;
        CData PSli5Y;
        CData PSK29k;
        CData PSBrBp;
        IData PSO0Aw;
        CData PSqTq3;
        CData PSAELX;
        CData PSQtex;
        CData PSs8gO;
        CData PSAVyY;
        CData PSa9dY;
        SData PSHlDb;
        IData PSq7BZ;
        CData PSt13v;
        CData PSYIIf;
        CData PSP2bt;
        CData PSCfXw;
        CData PSAHHy;
        CData PSS0Km;
        SData PSTYKg;
        SData PSrHSk;
        SData PSB6kr;
        SData PSkRDq;
        SData PSK6TY;
    };
    struct {
        IData PSbYAs;
        SData PS3vjn;
        QData PS7GnX;
        IData PSTGHS;
        SData PSWw84;
        QData PSdzMj;
        IData PSH3bT;
        IData PSEm2f;
        IData PSvipm;
        IData PS7GjC;
        IData PSBOMt;
        IData PSZS2T;
        IData PSmWu0;
        IData PSkRBo;
        IData PShVxw;
        IData PSB6AF;
        IData PScGh3;
        IData PS5eS6;
        IData PSQZcC;
        IData PSZR0z;
        IData PSoDZw;
        IData PScGhQ;
        WData PSqQO3[4];
        IData PSZ7tL;
        WData PSiE1w[4];
        IData PS4QrF;
        IData PSE6m1;
        IData PSZlO4;
        IData PShjyR;
        IData PSz6WE;
        IData PSznKE;
        IData PST7Nk;
        IData PSL7Zk;
        IData PSG4zQ;
        QData PS9ntn;
        QData PSAJv8;
        IData PSfArV;
        IData PS2DnQ;
        WData PSxfoL[4];
        IData PSxzI1;
        IData PSW0ZW;
        IData PSUAsy;
        IData PS7Yxf;
        IData PSUiMY;
        IData PSMLjC;
        IData PS1syh;
        IData PSnIW1;
        IData PSraBk;
        IData PS9UeK;
        IData PSxtDz;
        IData PSRZEp;
        IData PSeAZv;
        IData PSbFfq;
        IData PSxWI1;
        IData PS1eRH;
        IData PSDyZe;
        IData PSTy0B;
        IData PSlNBp;
        IData PSXwfT;
        IData PSmRMi;
        IData PSgHTd;
        IData PSIJRq;
        IData PSdlzx;
        QData PS9NdB;
    };
    struct {
        QData PSxVf8;
        QData PSt7Op;
        QData PSgGSt;
        QData PSP28U;
        QData PSw2Xl;
        QData PSuviw;
        QData PSGgvp;
        QData PSDftA;
        QData PS8ugQ;
        QData PSam4P;
        QData PSlgOQ;
        QData PStzlh;
        QData PS4xrl;
        QData PSqRkA;
        QData PSARDA;
        QData PSA4B8;
        QData PSxnBA;
        QData PSe3BX;
        QData PSadJb;
        WData PSO7wY[64];
        WData PSohXP[4];
        WData PSDdIe[4];
        WData PSVuKE[4];
        WData PSzMBW[4];
        WData PSNpB0[4];
        WData PSNdcx[4];
        WData PSdCNN[4];
        WData PSnC35[4];
        WData PSS3As[5];
        WData PS6jUe[3];
        WData PSBEyA[3];
        QData PSRIEn;
        QData PSVajq;
        QData PSHBr0;
        QData PSYBp6;
        QData PSJXL6;
        QData PSto9J;
        QData PSDvg7;
        QData PSfDoL;
        WData PSMWMF[6];
        QData PSpBpA;
        WData PSky5C[14];
        WData PSk1Jl[15];
        QData PSswwk;
        QData PSXWDp;
        QData PSsCWQ;
        QData PSeDJ3;
        QData PSBUp7;
        QData PSWUee;
        QData PS0aEv;
        QData PSicBN;
        QData PSjoUt;
        QData PS2dpZ;
        IData PSufwk[8];
        QData PSAfRr[8];
        WData PSm8SB[4][3];
        IData PSoC62[2];
        SData PSXWiA[4];
        SData PSM2uE[4];
        CData PSctA0[4];
        WData PSwX2i[4][4];
        WData PSGdUL[4][3];
        SData PS9BAk[2];
        SData PSZwND[2];
    };
    struct {
        SData PS9Ats[4];
        WData PSBlnK[4][4];
        IData PSgEVg[4];
        IData PSpEfY[4];
        SData PSWGUw[2];
        SData PS8GjL[2];
        SData PSPwPS[4];
        WData PSSjDU[4][4];
        IData PStE0V[4];
        IData PSPYai[4];
        SData PSytNo[2];
        SData PSuKor[2];
        SData PSl6IP[4];
        WData PS6kKV[4][4];
        IData PSI1Gv[4];
        IData PSGFAp[4];
        SData PS9GIq[2];
        SData PSlto3[2];
        SData PSHvcv[4];
        WData PS5y7A[4][4];
        IData PSppCk[4];
        IData PSyyFe[4];
        QData PS5DsT[2];
        IData PSFcBw[4];
        CData PSTuB4[4];
        CData PSe5cm[4];
    };
    
    // LOCAL VARIABLES
    // Internals; generally not touched by application code
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        QData PS7bTi;
        CData PSBeoN;
        CData PSavdE;
        CData PSnhr2;
        CData PSPXlX;
        CData PS2R1Z;
        CData PSArNG;
        CData PS7tU0;
        CData PSYTFS;
        CData PSHF64;
        CData PSVgn1;
        CData PS175U;
        CData PSUAQz;
        CData PSNP0b;
        CData PSVF8q;
        CData PSvGUY;
        CData PSvlAK;
        CData PSoA1J;
        CData PSPyq3;
        CData PSHEz4;
        CData PSil0q;
        CData PSpx9w;
        CData PSB0Zg;
        CData PSnYJw;
        CData PSNU31;
        CData PSxu9a;
        CData PSobVu;
        CData PSlwVY;
        CData PSpCkA;
        CData PShsBY;
        CData PSsYPH;
        CData PSXcpU;
        CData PSMRAE;
        CData PSoium;
        CData PSxp3S;
        CData PSBwiJ;
        CData PS2zjI;
        CData PSLX1l;
        CData PStiB2;
        CData PSvMWZ;
        CData PSsBdO;
        CData PSQrxD;
        CData PSB6xB;
        CData PSGyFs;
        CData PSPE5x;
        CData PSGv75;
        CData PSDS8f;
        CData PS0l2B;
        CData PS9vxy;
        CData PSyBxT;
        CData PS0JdX;
        CData PSqCx7;
        CData PSZzo4;
        CData PSpiQv;
        CData PSDYEx;
        CData PS5msU;
        CData PShlNF;
        CData PSjVRY;
        CData PSBlsW;
        CData PS79W1;
        CData PS6TAT;
        CData PSpgRW;
        CData PSFesl;
        CData PStJAz;
    };
    struct {
        CData PSVVkB;
        CData PS49Yr;
        CData PSAbAu;
        CData PSL2k7;
        CData PSAp1o;
        CData PS0V58;
        CData PS9B8z;
        CData PSh7zK;
        CData PSirjU;
        CData PSl61i;
        CData PSXHVY;
        CData PSScaB;
        CData PSIWx3;
        CData PSQmGy;
        CData PS1V7T;
        CData PSFzys;
        CData PS4ofx;
        CData PSV80r;
        CData PSEVDV;
        CData PSe1Wn;
        CData PSp7bG;
        CData PSWLtA;
        CData PS1Y4Q;
        CData PS2DyF;
        CData PSqxuF;
        CData PSlcpu;
        CData PSHd7R;
        CData PS2Udd;
        SData PS2rzW;
        SData PSuymv;
        SData PS1RT8;
        SData PSAdT6;
        SData PS0KzH;
        SData PSIh0c;
        SData PSf3na;
        SData PSgZ6p;
        WData PSTnhv[4];
        QData PS9O7F;
        WData PSZQpd[3];
        WData PSjPOi[3];
        WData PSKdle[3];
        WData PSmkTV[3];
        QData PSK50q;
        QData PSBAmP;
        QData PSQvvB;
        QData PSDJLI;
        WData PSGkme[4][3];
        WData PSDFBF[4][3];
        IData PSgStw[2];
        IData PSZqtE[4];
    };
    static CData PSXzAI[16];
    static CData PS6rRy[16];
    static CData PScAqX[16];
    static CData PSiPQd[16];
    static CData PSdd7t[16];
    static CData PSU6do[16];
    static CData PSpD9E[16];
    static CData PSyTzH[16];
    static CData PSyXtZ[16];
    static CData PSK1fX[16];
    static CData PSmznw[16];
    static CData PSCgfa[16];
    static CData PSaixf[16];
    static CData PSkXZB[16];
    static CData PSyCGH[16];
    static CData PSkXk4[16];
    
    // INTERNAL VARIABLES
    // Internals; generally not touched by application code
    Vtop_PS5lFc* __VlSymsp;  // Symbol table
    
    // CONSTRUCTORS
  private:
    VL_UNCOPYABLE(Vtop);  ///< Copying not allowed
  public:
    /// Construct the model; called by application code
    /// The special name  may be used to make a wrapper with a
    /// single model invisible with respect to DPI scope names.
    Vtop(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    ~Vtop();
    
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    
    // INTERNAL METHODS
    static void PS2CfL(Vtop_PS5lFc* __restrict vlSymsp);
    void PSifIT(Vtop_PS5lFc* symsp, bool first);
  private:
    static QData PSzXgP(Vtop_PS5lFc* __restrict vlSymsp);
    static QData PSTBfP(Vtop_PS5lFc* __restrict vlSymsp);
  public:
    static void PSJVDg(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS5WX8(Vtop_PS5lFc* __restrict vlSymsp);
    static void PShRMI(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSJbko(Vtop_PS5lFc* __restrict vlSymsp);
  private:
    void PSxCDs() VL_ATTR_COLD;
  public:
    static void PSNNQB(Vtop_PS5lFc* __restrict vlSymsp);
  private:
#ifdef VL_DEBUG
    void PSD0Kj();
#endif  // VL_DEBUG
  public:
    static void PSraei(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    static void PSt97R(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    static void PSJxgF(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSs8RA(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSEhD8(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSJ4Ys(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSdFfi(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS91bc(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSRqkR(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSp7sA(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSsVG2(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSLIuq(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSR59k(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSmX1W(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSqvMd(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSA3vx(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSBl1m(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSZjKU(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS0fwj(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSmzR0(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSqlBn(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSdHYu(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSme08(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS4XNW(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSlBO6(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS3knT(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSn3Ej(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSXoRk(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSTSBM(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSuCAk(Vtop_PS5lFc* __restrict vlSymsp);
    static void PS2oiH(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSi3K5(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSzZmk(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSBjiP(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSkAEj(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSOk7C(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSVFcA(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSmjMp(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSzhwN(Vtop_PS5lFc* __restrict vlSymsp);
    static void PSUuwb(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
    static void PSiETw(Vtop_PS5lFc* __restrict vlSymsp) VL_ATTR_COLD;
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);

//----------


#endif  // guard
