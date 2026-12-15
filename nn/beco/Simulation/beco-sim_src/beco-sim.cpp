#include <verilated.h>
#include <sys/stat.h>  // mkdir

// Include model header, generated from Verilating "top.v"
#include "Vtop.h"

#if VM_TRACE
# if VM_TRACE_FST
#  include <verilated_fst_c.h>
   VerilatedFstC* tfp;
# else
#  include <verilated_vcd_c.h>
   VerilatedVcdC* tfp;
# endif
#endif


enum class_t {
    cpNOP,
    cpCDP,
    cpMRC,
    cpMCR
} d_cpclass;


vluint64_t main_time = 0;
Vtop*      top;
int      d_cpnum;
int      d_cpsize;
int      d_cpopc;
bool     d_valid;
bool     d_write_en, e_write_en;
bool     d_read_en;
uint64_t d_write_data, e_write_data;
void    *d_read_p;


#define SET_CPREGS(crm,crd,crn) do { \
            top->CPREGS = ((crn & 0xf) << 8) | ((crd & 0xf) << 4) | ((crm & 0xf) << 0); \
        } while(0)

#define SET_WRITE_DATA(data) do { \
            d_write_en = 1;       \
            d_write_data  = data; \
        } while(0)

#define SET_READ_DATA(result) do { \
            d_read_en = 1;         \
            d_read_p  = &result;   \
        } while(0)

void CPOPC(int cpnum, class_t cl, int size, int opc)
{
    d_cpclass = cl;
    d_cpsize = size;
    d_cpnum = cpnum;
    d_cpopc = opc;
    d_valid = 1;
}

void CP_SETUP(Vtop* top)
{
    if (e_write_en)
        top->CPWDATA = e_write_data;

 //   top->CPVALID = d_valid;

    top->CPCDP = 0;
    top->CPMRC = 0;
    top->CPMCR = 0;
    top->CPNUM = d_cpnum;

    top->CPSIZE = d_cpsize;
    top->CPOPC = d_cpopc;

    switch (d_cpclass) {
        case cpCDP: top->CPCDP = 1; break;
        case cpMRC: top->CPMRC = 1; break;
        case cpMCR: top->CPMCR = 1; break;
        default: ;
    }
}

void CP_CAPTURE(Vtop* top)
{
    d_cpopc = 0;
    d_cpnum = 7;
    d_cpclass = cpNOP;
    d_valid = 0;
    e_write_data = d_write_data; d_write_data = 0;
    e_write_en = d_write_en; d_write_en = 0;

    if (d_read_p) {
        if (d_cpsize == 0) // 32 bit
            *(uint32_t*)d_read_p = (uint32_t)top->CPRDATA;
        else { // 64 bit
            *(uint64_t*)d_read_p = top->CPRDATA;
        }
    }
    d_cpsize = 0;
    d_read_p    = NULL;
}


// Called by $time in Verilog
double sc_time_stamp ()
{
    return main_time;
}

void vm_trace(void)
{
#if VM_TRACE
        // Dump trace data for this cycle
        if (tfp) tfp->dump (main_time);
#endif
}

void clk(int ph)
{
/*
Simulator sequence is
    p=8; clk 0->1 ; eval() ; capture(); ^^ event();
    p=9; eval();
    p=0; clk 1->0; eval();
    p=1; eval();

We rotate the sequence and insert an extra cycle to read result
    ->   event();
    p=9; eval();
    p=0; clk 1->0; eval();
    p=1; eval();
    p=8; clk 0->1 ; eval() ; capture();
*/

    if (ph == 0) {
        int cpbusy = (d_cpnum == 0);

        do {
            top->clk = 1; // 1->1
// ph9
            top->eval();
            vm_trace();
            main_time++;
            if (top->CPREADY) {
                cpbusy = 0;
                top->CPVALID = 1;
            }
// ph0
            top->clk = 0; // 1->0
            top->eval();
            vm_trace();
            main_time++;
        } while (cpbusy);
// ph8
        top->clk = 1; // 0->1
        top->eval();
        CP_CAPTURE(top);
    }
}


extern "C" {

uint32_t MRC(uint8_t cpnum, uint8_t opc1, uint8_t opc2, uint8_t cpm, uint8_t cpn)
{
    uint32_t result;

    CPOPC(cpnum, cpMRC, 0, (opc1<<5) | (opc2<<1));
    SET_CPREGS(cpm, 0, cpn);
    SET_READ_DATA(result);
    CP_SETUP(top);

    clk(0);

    return result;
}

uint64_t MRRC_R(uint8_t cpnum, uint8_t opc1, uint8_t cpm)
{
    uint64_t result;

    CPOPC(cpnum, cpMRC, 1, opc1);
    SET_CPREGS(cpm, 0, 0);
    SET_READ_DATA(result);
    CP_SETUP(top);

    clk(0);

    return result;
}

void MCR(uint8_t cpnum, uint8_t opc1, uint8_t opc2, uint32_t rt, uint8_t cpm, uint8_t cpn)
{
    CPOPC(cpnum, cpMCR, 0, (opc1<<5) | (opc2<<1));
    SET_CPREGS(cpm, 0, cpn);
    SET_WRITE_DATA(rt);
    CP_SETUP(top);

    clk(0);
}

void MCRR(uint8_t cpnum, uint8_t opc1, uint32_t rtl, uint32_t rth, uint8_t cpm)
{
    CPOPC(cpnum, cpMCR, 1, opc1);
    SET_CPREGS(cpm, 0, 0);
    SET_WRITE_DATA(((uint64_t)rth << 32) | rtl);
    CP_SETUP(top);

    clk(0);
}

void CDP(uint8_t cpnum, uint8_t opc1, uint8_t opc2, uint32_t cpd, uint8_t cpm, uint8_t cpn)
{
    CPOPC(cpnum, cpCDP, 0, (opc1<<4) | (opc2<<1));
    SET_CPREGS(cpm, cpd, cpn);
    CP_SETUP(top);

    clk(0);
}

int beco_init(void);
int beco_exit(int ret);

bool beco_auto_clockgate(bool en)
{
    bool r = top->auto_enable_i;
    top->auto_enable_i = en;
    return r;
}

bool beco_enable(bool en)
{
    bool r = top->enable_i;
    top->enable_i = en;
    return r;
}

}

void PRINT_ACC_16(int N, uint32_t *acc)
{
    for (int i=0; i<N; i+=4) {
            VL_PRINTF("ACC%1$02d: %2$08x %3$08x %4$08x %5$08x\n", i, acc[i+0], acc[i+1], acc[i+2], acc[i+3]);
    }
}



extern "C"
int beco_init(void) {
    main_time = 0;

    // Construct the Verilated model, from Vtop.h generated from Verilating "top.v"
    top = new Vtop; // Or use a const unique_ptr, or the VL_UNIQUE_PTR wrapper

#if VM_TRACE
    // If verilator was invoked with --trace argument,
    // and if at run time passed the +trace argument, turn on tracing
    tfp = NULL;
    const char* flag = Verilated::commandArgsPlusMatch("trace");

    if (flag && 0==strcmp(flag, "+trace")) {

        Verilated::traceEverOn(true);

#if VM_TRACE_FST
        VL_PRINTF("Enabling waves into logs/vlt_dump.fst...\n");

        tfp = new VerilatedFstC;
        top->trace(tfp, 99);  // Trace 99 levels of hierarchy

        mkdir("logs", 0755);
        tfp->open("logs/vlt_dump.fst");  // Open the dump file
#else
        VL_PRINTF("Enabling waves into logs/vlt_dump.vcd...\n");

        tfp = new VerilatedVcdC;
        top->trace(tfp, 99);  // Trace 99 levels of hierarchy

        mkdir("logs", 0755);
        tfp->open("logs/vlt_dump.vcd");  // Open the dump file
#endif
    }
#endif


    // Initialize coprocesor inputs
    top->rst_n = !0;
    top->clk = 0;
    top->enable_i = 1;

    top->CPCDP = 0;
    top->CPMCR = 0;
    top->CPMRC = 0;
    top->CPSIZE = 0;
    top->CPREGS = 0;
    top->CPOPC = 0;
    top->CPVALID = 0;
    top->CPWDATA = 0;
    top->CPREADY = 0;
    top->CPERROR = 0;
    top->CPRDATA = 0;


    // reset

    top->rst_n = !1;  // Assert reset
    while (!Verilated::gotFinish() && main_time < 6) {

        top->clk = !top->clk;

        if (main_time == 3) {
            top->rst_n = !0;  // Deassert reset
        }

        // Evaluate model
        top->eval();

#if VM_TRACE
        // Dump trace data for this cycle
        if (tfp) tfp->dump (main_time);
#endif
        main_time++;
    }

    return 0;
}

// Exit
extern "C"
int beco_exit(int ret)
{
    // Final model cleanup
    top->final();

#if VM_TRACE
    // Close trace if opened
    if (tfp) { tfp->close(); tfp = NULL; }
#endif

#if VM_COVERAGE
    //  Coverage analysis (since test passed)
    mkdir("logs", 0777);
    VerilatedCov::write("logs/coverage.dat");
#endif

    // Destroy model
    delete top; top = NULL;

    return ret;
}
