// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef __pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_H__
#define __pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_H__


#include <systemc>
using namespace sc_core;
using namespace sc_dt;




#include <iostream>
#include <fstream>

struct pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_ram : public sc_core::sc_module {

  static const unsigned DataWidth = 8;
  static const unsigned AddressRange = 16;
  static const unsigned AddressWidth = 4;

//latency = 1
//input_reg = 1
//output_reg = 0
sc_core::sc_in <sc_lv<AddressWidth> > address0;
sc_core::sc_in <sc_logic> ce0;
sc_core::sc_out <sc_lv<DataWidth> > q0;
sc_core::sc_in<sc_logic> reset;
sc_core::sc_in<bool> clk;


sc_lv<DataWidth> ram[AddressRange];


   SC_CTOR(pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_ram) {
        ram[0] = "0b10110001";
        ram[1] = "0b10010011";
        ram[2] = "0b01111001";
        ram[3] = "0b01100011";
        ram[4] = "0b01010000";
        ram[5] = "0b01000000";
        ram[6] = "0b00110011";
        ram[7] = "0b00101001";
        ram[8] = "0b00100001";
        ram[9] = "0b00011010";
        ram[10] = "0b00010100";
        ram[11] = "0b00010000";
        ram[12] = "0b00001101";
        ram[13] = "0b00001010";
        ram[14] = "0b00001000";
        ram[15] = "0b00000110";


SC_METHOD(prc_write_0);
  sensitive<<clk.pos();
   }


void prc_write_0()
{
    if (ce0.read() == sc_dt::Log_1) 
    {
            if(address0.read().is_01() && address0.read().to_uint()<AddressRange)
              q0 = ram[address0.read().to_uint()];
            else
              q0 = sc_lv<DataWidth>();
    }
}


}; //endmodule


SC_MODULE(pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R) {


static const unsigned DataWidth = 8;
static const unsigned AddressRange = 16;
static const unsigned AddressWidth = 4;

sc_core::sc_in <sc_lv<AddressWidth> > address0;
sc_core::sc_in<sc_logic> ce0;
sc_core::sc_out <sc_lv<DataWidth> > q0;
sc_core::sc_in<sc_logic> reset;
sc_core::sc_in<bool> clk;


pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_ram* meminst;


SC_CTOR(pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R) {
meminst = new pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_ram("pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R_ram");
meminst->address0(address0);
meminst->ce0(ce0);
meminst->q0(q0);

meminst->reset(reset);
meminst->clk(clk);
}
~pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R() {
    delete meminst;
}


};//endmodule
#endif
