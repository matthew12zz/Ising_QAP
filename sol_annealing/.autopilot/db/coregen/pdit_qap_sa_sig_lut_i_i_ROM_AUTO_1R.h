// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef __pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_H__
#define __pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_H__


#include <systemc>
using namespace sc_core;
using namespace sc_dt;




#include <iostream>
#include <fstream>

struct pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_ram : public sc_core::sc_module {

  static const unsigned DataWidth = 16;
  static const unsigned AddressRange = 32;
  static const unsigned AddressWidth = 5;

//latency = 1
//input_reg = 1
//output_reg = 0
sc_core::sc_in <sc_lv<AddressWidth> > address0;
sc_core::sc_in <sc_logic> ce0;
sc_core::sc_out <sc_lv<DataWidth> > q0;
sc_core::sc_in<sc_logic> reset;
sc_core::sc_in<bool> clk;


sc_lv<DataWidth> ram[AddressRange];


   SC_CTOR(pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_ram) {
        ram[0] = "0b1111111111101010";
        ram[1] = "0b1111111111000111";
        ram[2] = "0b1111111110001111";
        ram[3] = "0b1111111100110011";
        ram[4] = "0b1111111010011100";
        ram[5] = "0b1111110110100111";
        ram[6] = "0b1111110000011010";
        ram[7] = "0b1111100110011101";
        ram[8] = "0b1111010110101100";
        ram[9] = "0b1110111110001110";
        ram[10] = "0b1110011001011010";
        ram[11] = "0b1101100100010001";
        ram[12] = "0b1100011100000101";
        ram[13] = "0b1011000001110001";
        ram[14] = "0b1001011010000110";
        ram[15] = "0b0111101100001110";
        ram[16] = "0b0110000000001000";
        ram[17] = "0b0100011110110101";
        ram[18] = "0b0011001101111011";
        ram[19] = "0b0010001111001111";
        ram[20] = "0b0001100001011101";
        ram[21] = "0b0001000001010010";
        ram[22] = "0b0000101011010001";
        ram[23] = "0b0000011100011101";
        ram[24] = "0b0000010010100111";
        ram[25] = "0b0000001100001000";
        ram[26] = "0b0000000111111000";
        ram[27] = "0b0000000101000111";
        ram[28] = "0b0000000011010100";
        ram[29] = "0b0000000010001001";
        ram[30] = "0b0000000001011001";
        ram[31] = "0b0000000000111001";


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


SC_MODULE(pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R) {


static const unsigned DataWidth = 16;
static const unsigned AddressRange = 32;
static const unsigned AddressWidth = 5;

sc_core::sc_in <sc_lv<AddressWidth> > address0;
sc_core::sc_in<sc_logic> ce0;
sc_core::sc_out <sc_lv<DataWidth> > q0;
sc_core::sc_in<sc_logic> reset;
sc_core::sc_in<bool> clk;


pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_ram* meminst;


SC_CTOR(pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R) {
meminst = new pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_ram("pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R_ram");
meminst->address0(address0);
meminst->ce0(ce0);
meminst->q0(q0);

meminst->reset(reset);
meminst->clk(clk);
}
~pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R() {
    delete meminst;
}


};//endmodule
#endif
