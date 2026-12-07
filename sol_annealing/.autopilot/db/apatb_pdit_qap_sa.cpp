#include <systemc>
#include <iostream>
#include <cstdlib>
#include <cstddef>
#include <stdint.h>
#include "SysCFileHandler.h"
#include "ap_int.h"
#include "ap_fixed.h"
#include <complex>
#include <stdbool.h>
#include "autopilot_cbe.h"
#include "hls_stream.h"
#include "hls_half.h"
#include "hls_signal_handler.h"

using namespace std;
using namespace sc_core;
using namespace sc_dt;

// wrapc file define:
#define AUTOTB_TVIN_gmem0 "../tv/cdatafile/c.pdit_qap_sa.autotvin_gmem0.dat"
#define AUTOTB_TVOUT_gmem0 "../tv/cdatafile/c.pdit_qap_sa.autotvout_gmem0.dat"
// wrapc file define:
#define AUTOTB_TVIN_gmem1 "../tv/cdatafile/c.pdit_qap_sa.autotvin_gmem1.dat"
#define AUTOTB_TVOUT_gmem1 "../tv/cdatafile/c.pdit_qap_sa.autotvout_gmem1.dat"
// wrapc file define:
#define AUTOTB_TVIN_gmem2 "../tv/cdatafile/c.pdit_qap_sa.autotvin_gmem2.dat"
#define AUTOTB_TVOUT_gmem2 "../tv/cdatafile/c.pdit_qap_sa.autotvout_gmem2.dat"
// wrapc file define:
#define AUTOTB_TVIN_F "../tv/cdatafile/c.pdit_qap_sa.autotvin_F.dat"
#define AUTOTB_TVOUT_F "../tv/cdatafile/c.pdit_qap_sa.autotvout_F.dat"
// wrapc file define:
#define AUTOTB_TVIN_D_mat "../tv/cdatafile/c.pdit_qap_sa.autotvin_D_mat.dat"
#define AUTOTB_TVOUT_D_mat "../tv/cdatafile/c.pdit_qap_sa.autotvout_D_mat.dat"
// wrapc file define:
#define AUTOTB_TVIN_perm "../tv/cdatafile/c.pdit_qap_sa.autotvin_perm.dat"
#define AUTOTB_TVOUT_perm "../tv/cdatafile/c.pdit_qap_sa.autotvout_perm.dat"
// wrapc file define:
#define AUTOTB_TVIN_best_energy "../tv/cdatafile/c.pdit_qap_sa.autotvin_best_energy.dat"
#define AUTOTB_TVOUT_best_energy "../tv/cdatafile/c.pdit_qap_sa.autotvout_best_energy.dat"
// wrapc file define:
#define AUTOTB_TVIN_beta_start "../tv/cdatafile/c.pdit_qap_sa.autotvin_beta_start.dat"
#define AUTOTB_TVOUT_beta_start "../tv/cdatafile/c.pdit_qap_sa.autotvout_beta_start.dat"
// wrapc file define:
#define AUTOTB_TVIN_beta_step "../tv/cdatafile/c.pdit_qap_sa.autotvin_beta_step.dat"
#define AUTOTB_TVOUT_beta_step "../tv/cdatafile/c.pdit_qap_sa.autotvout_beta_step.dat"
// wrapc file define:
#define AUTOTB_TVIN_seed "../tv/cdatafile/c.pdit_qap_sa.autotvin_seed.dat"
#define AUTOTB_TVOUT_seed "../tv/cdatafile/c.pdit_qap_sa.autotvout_seed.dat"
// wrapc file define:
#define AUTOTB_TVIN_num_steps "../tv/cdatafile/c.pdit_qap_sa.autotvin_num_steps.dat"
#define AUTOTB_TVOUT_num_steps "../tv/cdatafile/c.pdit_qap_sa.autotvout_num_steps.dat"

#define INTER_TCL "../tv/cdatafile/ref.tcl"

// tvout file define:
#define AUTOTB_TVOUT_PC_gmem0 "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_gmem0.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_gmem1 "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_gmem1.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_gmem2 "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_gmem2.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_F "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_F.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_D_mat "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_D_mat.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_perm "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_perm.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_best_energy "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_best_energy.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_beta_start "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_beta_start.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_beta_step "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_beta_step.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_seed "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_seed.dat"
// tvout file define:
#define AUTOTB_TVOUT_PC_num_steps "../tv/rtldatafile/rtl.pdit_qap_sa.autotvout_num_steps.dat"


inline void rev_endian(char* p, size_t nbytes)
{
  std::reverse(p, p+nbytes);
}

template<size_t bit_width>
struct transaction {
  typedef uint64_t depth_t;
  static const size_t wbytes = (bit_width+7)>>3;
  static const size_t dbytes = sizeof(depth_t);
  const depth_t depth;
  const size_t vbytes;
  const size_t tbytes;
  char * const p;
  typedef char (*p_dat)[wbytes];
  p_dat vp;

  void reorder() {
    rev_endian(p, dbytes);
    p_dat vp = (p_dat) (p+dbytes);
    for (depth_t i = 0; i < depth; ++i) {
      rev_endian(vp[i], wbytes);
    }
  }

  transaction(depth_t depth)
    : depth(depth), vbytes(wbytes*depth), tbytes(dbytes+vbytes),
      p(new char[tbytes]) {
    *(depth_t*)p = depth;
    vp = (p_dat) (p+dbytes);
  }

  template<size_t psize>
  void import(char* param, depth_t num, int64_t offset) {
    param -= offset*psize;
    for (depth_t i = 0; i < num; ++i) {
      memcpy(vp[i], param, wbytes);
      param += psize;
    }
    vp += num;
  }

  template<size_t psize>
  void send(char* param, depth_t num) {
    for (depth_t i = 0; i < num; ++i) {
      memcpy(param, vp[i], wbytes);
      param += psize;
    }
    vp += num;
  }

  template<size_t psize>
  void send(char* param, depth_t num, int64_t skip) {
    for (depth_t i = 0; i < num; ++i) {
      memcpy(param, vp[skip+i], wbytes);
      param += psize;
    }
  }

  ~transaction() { if (p) { delete[] p; } }
};
      

inline const std::string begin_str(int num)
{
  return std::string("[[transaction]] ")
         .append(std::to_string(num))
         .append("\n");
}

inline const std::string end_str()
{
  return std::string("[[/transaction]] \n");
}
      
class INTER_TCL_FILE {
  public:
INTER_TCL_FILE(const char* name) {
  mName = name; 
  gmem0_depth = 0;
  gmem1_depth = 0;
  gmem2_depth = 0;
  F_depth = 0;
  D_mat_depth = 0;
  perm_depth = 0;
  best_energy_depth = 0;
  beta_start_depth = 0;
  beta_step_depth = 0;
  seed_depth = 0;
  num_steps_depth = 0;
  trans_num =0;
}
~INTER_TCL_FILE() {
  mFile.open(mName);
  if (!mFile.good()) {
    cout << "Failed to open file ref.tcl" << endl;
    exit (1); 
  }
  string total_list = get_depth_list();
  mFile << "set depth_list {\n";
  mFile << total_list;
  mFile << "}\n";
  mFile << "set trans_num "<<trans_num<<endl;
  mFile.close();
}
string get_depth_list () {
  stringstream total_list;
  total_list << "{gmem0 " << gmem0_depth << "}\n";
  total_list << "{gmem1 " << gmem1_depth << "}\n";
  total_list << "{gmem2 " << gmem2_depth << "}\n";
  total_list << "{F " << F_depth << "}\n";
  total_list << "{D_mat " << D_mat_depth << "}\n";
  total_list << "{perm " << perm_depth << "}\n";
  total_list << "{best_energy " << best_energy_depth << "}\n";
  total_list << "{beta_start " << beta_start_depth << "}\n";
  total_list << "{beta_step " << beta_step_depth << "}\n";
  total_list << "{seed " << seed_depth << "}\n";
  total_list << "{num_steps " << num_steps_depth << "}\n";
  return total_list.str();
}
void set_num (int num , int* class_num) {
  (*class_num) = (*class_num) > num ? (*class_num) : num;
}
void set_string(std::string list, std::string* class_list) {
  (*class_list) = list;
}
  public:
    int gmem0_depth;
    int gmem1_depth;
    int gmem2_depth;
    int F_depth;
    int D_mat_depth;
    int perm_depth;
    int best_energy_depth;
    int beta_start_depth;
    int beta_step_depth;
    int seed_depth;
    int num_steps_depth;
    int trans_num;
  private:
    ofstream mFile;
    const char* mName;
};

static bool RTLOutputCheckAndReplacement(std::string &AESL_token, std::string PortName) {
  bool err = false;
  size_t x_found;

  // search and replace 'X' with '0' from the 3rd char of token
  while ((x_found = AESL_token.find('X', 0)) != string::npos)
    err = true, AESL_token.replace(x_found, 1, "0");
  
  // search and replace 'x' with '0' from the 3rd char of token
  while ((x_found = AESL_token.find('x', 2)) != string::npos)
    err = true, AESL_token.replace(x_found, 1, "0");
  
  return err;}
struct __cosim_s4__ { char data[4]; };
struct __cosim_s2__ { char data[2]; };
extern "C" void pdit_qap_sa_hw_stub_wrapper(volatile void *, volatile void *, volatile void *, volatile void *, __cosim_s2__*, __cosim_s2__*, __cosim_s2__*, int);

extern "C" void apatb_pdit_qap_sa_hw(volatile void * __xlx_apatb_param_F, volatile void * __xlx_apatb_param_D_mat, volatile void * __xlx_apatb_param_perm, volatile void * __xlx_apatb_param_best_energy, __cosim_s2__* __xlx_apatb_param_beta_start, __cosim_s2__* __xlx_apatb_param_beta_step, __cosim_s2__* __xlx_apatb_param_seed, int __xlx_apatb_param_num_steps) {
  refine_signal_handler();
  fstream wrapc_switch_file_token;
  wrapc_switch_file_token.open(".hls_cosim_wrapc_switch.log");
static AESL_FILE_HANDLER aesl_fh;
  int AESL_i;
  if (wrapc_switch_file_token.good())
  {

    CodeState = ENTER_WRAPC_PC;
    static unsigned AESL_transaction_pc = 0;
    string AESL_token;
    string AESL_num;
#ifdef USE_BINARY_TV_FILE
{
transaction<8> tr(12);
aesl_fh.read(AUTOTB_TVOUT_PC_gmem2, tr.p, tr.tbytes);
tr.reorder();
tr.send<1>((char*)__xlx_apatb_param_perm, 12);
}
#else
{
      static ifstream rtl_tv_out_file;
      if (!rtl_tv_out_file.is_open()) {
        rtl_tv_out_file.open(AUTOTB_TVOUT_PC_gmem2);
        if (rtl_tv_out_file.good()) {
          rtl_tv_out_file >> AESL_token;
          if (AESL_token != "[[[runtime]]]")
            exit(1);
        }
      }
  
      if (rtl_tv_out_file.good()) {
        rtl_tv_out_file >> AESL_token; 
        rtl_tv_out_file >> AESL_num;  // transaction number
        if (AESL_token != "[[transaction]]") {
          cerr << "Unexpected token: " << AESL_token << endl;
          exit(1);
        }
        if (atoi(AESL_num.c_str()) == AESL_transaction_pc) {
          std::vector<sc_bv<8> > gmem2_pc_buffer(12);
          int i = 0;
          bool has_unknown_value = false;
          rtl_tv_out_file >> AESL_token; //data
          while (AESL_token != "[[/transaction]]"){

            has_unknown_value |= RTLOutputCheckAndReplacement(AESL_token, "gmem2");
  
            // push token into output port buffer
            if (AESL_token != "") {
              gmem2_pc_buffer[i] = AESL_token.c_str();;
              i++;
            }
  
            rtl_tv_out_file >> AESL_token; //data or [[/transaction]]
            if (AESL_token == "[[[/runtime]]]" || rtl_tv_out_file.eof())
              exit(1);
          }
          if (has_unknown_value) {
            cerr << "WARNING: [SIM 212-201] RTL produces unknown value 'x' or 'X' on port " 
                 << "gmem2" << ", possible cause: There are uninitialized variables in the C design."
                 << endl; 
          }
  
          if (i > 0) {{
            int i = 0;
            for (int j = 0, e = 12; j < e; j += 1, ++i) {((char*)__xlx_apatb_param_perm)[j*1+0] = gmem2_pc_buffer[i].range(7, 0).to_int64();
}}}
        } // end transaction
      } // end file is good
    } // end post check logic bolck
  #endif
{
      static ifstream rtl_tv_out_file;
      if (!rtl_tv_out_file.is_open()) {
        rtl_tv_out_file.open(AUTOTB_TVOUT_PC_best_energy);
        if (rtl_tv_out_file.good()) {
          rtl_tv_out_file >> AESL_token;
          if (AESL_token != "[[[runtime]]]")
            exit(1);
        }
      }
  
      if (rtl_tv_out_file.good()) {
        rtl_tv_out_file >> AESL_token; 
        rtl_tv_out_file >> AESL_num;  // transaction number
        if (AESL_token != "[[transaction]]") {
          cerr << "Unexpected token: " << AESL_token << endl;
          exit(1);
        }
        if (atoi(AESL_num.c_str()) == AESL_transaction_pc) {
          std::vector<sc_bv<32> > best_energy_pc_buffer(1);
          int i = 0;
          bool has_unknown_value = false;
          rtl_tv_out_file >> AESL_token; //data
          while (AESL_token != "[[/transaction]]"){

            has_unknown_value |= RTLOutputCheckAndReplacement(AESL_token, "best_energy");
  
            // push token into output port buffer
            if (AESL_token != "") {
              best_energy_pc_buffer[i] = AESL_token.c_str();;
              i++;
            }
  
            rtl_tv_out_file >> AESL_token; //data or [[/transaction]]
            if (AESL_token == "[[[/runtime]]]" || rtl_tv_out_file.eof())
              exit(1);
          }
          if (has_unknown_value) {
            cerr << "WARNING: [SIM 212-201] RTL produces unknown value 'x' or 'X' on port " 
                 << "best_energy" << ", possible cause: There are uninitialized variables in the C design."
                 << endl; 
          }
  
          if (i > 0) {((char*)__xlx_apatb_param_best_energy)[0*4+0] = best_energy_pc_buffer[0].range(7, 0).to_int64();
((char*)__xlx_apatb_param_best_energy)[0*4+1] = best_energy_pc_buffer[0].range(15, 8).to_int64();
((char*)__xlx_apatb_param_best_energy)[0*4+2] = best_energy_pc_buffer[0].range(23, 16).to_int64();
((char*)__xlx_apatb_param_best_energy)[0*4+3] = best_energy_pc_buffer[0].range(31, 24).to_int64();
}
        } // end transaction
      } // end file is good
    } // end post check logic bolck
  
    AESL_transaction_pc++;
    return ;
  }
static unsigned AESL_transaction;
static INTER_TCL_FILE tcl_file(INTER_TCL);
std::vector<char> __xlx_sprintf_buffer(1024);
CodeState = ENTER_WRAPC;
CodeState = DUMP_INPUTS;
unsigned __xlx_offset_byte_param_F = 0;
#ifdef USE_BINARY_TV_FILE
{
aesl_fh.touch(AUTOTB_TVIN_gmem0, 'b');
transaction<16> tr(144);
  __xlx_offset_byte_param_F = 0*2;
  if (__xlx_apatb_param_F) {
tr.import<2>((char*)__xlx_apatb_param_F, 144, 0);
  }
tr.reorder();
aesl_fh.write(AUTOTB_TVIN_gmem0, tr.p, tr.tbytes);
}

  tcl_file.set_num(144, &tcl_file.gmem0_depth);
#else
// print gmem0 Transactions
{
aesl_fh.write(AUTOTB_TVIN_gmem0, begin_str(AESL_transaction));
{
  __xlx_offset_byte_param_F = 0*2;
  if (__xlx_apatb_param_F) {
    for (int j = 0  - 0, e = 144 - 0; j != e; ++j) {
sc_bv<16> __xlx_tmp_lv = ((short*)__xlx_apatb_param_F)[j];
aesl_fh.write(AUTOTB_TVIN_gmem0, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
    }
  }
}

  tcl_file.set_num(144, &tcl_file.gmem0_depth);
aesl_fh.write(AUTOTB_TVIN_gmem0, end_str());
}

#endif
unsigned __xlx_offset_byte_param_D_mat = 0;
#ifdef USE_BINARY_TV_FILE
{
aesl_fh.touch(AUTOTB_TVIN_gmem1, 'b');
transaction<16> tr(144);
  __xlx_offset_byte_param_D_mat = 0*2;
  if (__xlx_apatb_param_D_mat) {
tr.import<2>((char*)__xlx_apatb_param_D_mat, 144, 0);
  }
tr.reorder();
aesl_fh.write(AUTOTB_TVIN_gmem1, tr.p, tr.tbytes);
}

  tcl_file.set_num(144, &tcl_file.gmem1_depth);
#else
// print gmem1 Transactions
{
aesl_fh.write(AUTOTB_TVIN_gmem1, begin_str(AESL_transaction));
{
  __xlx_offset_byte_param_D_mat = 0*2;
  if (__xlx_apatb_param_D_mat) {
    for (int j = 0  - 0, e = 144 - 0; j != e; ++j) {
sc_bv<16> __xlx_tmp_lv = ((short*)__xlx_apatb_param_D_mat)[j];
aesl_fh.write(AUTOTB_TVIN_gmem1, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
    }
  }
}

  tcl_file.set_num(144, &tcl_file.gmem1_depth);
aesl_fh.write(AUTOTB_TVIN_gmem1, end_str());
}

#endif
unsigned __xlx_offset_byte_param_perm = 0;
#ifdef USE_BINARY_TV_FILE
{
aesl_fh.touch(AUTOTB_TVIN_gmem2, 'b');
transaction<8> tr(12);
  __xlx_offset_byte_param_perm = 0*1;
  if (__xlx_apatb_param_perm) {
tr.import<1>((char*)__xlx_apatb_param_perm, 12, 0);
  }
tr.reorder();
aesl_fh.write(AUTOTB_TVIN_gmem2, tr.p, tr.tbytes);
}

  tcl_file.set_num(12, &tcl_file.gmem2_depth);
#else
// print gmem2 Transactions
{
aesl_fh.write(AUTOTB_TVIN_gmem2, begin_str(AESL_transaction));
{
  __xlx_offset_byte_param_perm = 0*1;
  if (__xlx_apatb_param_perm) {
    for (int j = 0  - 0, e = 12 - 0; j != e; ++j) {
sc_bv<8> __xlx_tmp_lv = ((char*)__xlx_apatb_param_perm)[j];
aesl_fh.write(AUTOTB_TVIN_gmem2, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
    }
  }
}

  tcl_file.set_num(12, &tcl_file.gmem2_depth);
aesl_fh.write(AUTOTB_TVIN_gmem2, end_str());
}

#endif
// print F Transactions
{
aesl_fh.write(AUTOTB_TVIN_F, begin_str(AESL_transaction));
{
    sc_bv<64> __xlx_tmp_lv = __xlx_offset_byte_param_F;
aesl_fh.write(AUTOTB_TVIN_F, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.F_depth);
aesl_fh.write(AUTOTB_TVIN_F, end_str());
}

// print D_mat Transactions
{
aesl_fh.write(AUTOTB_TVIN_D_mat, begin_str(AESL_transaction));
{
    sc_bv<64> __xlx_tmp_lv = __xlx_offset_byte_param_D_mat;
aesl_fh.write(AUTOTB_TVIN_D_mat, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.D_mat_depth);
aesl_fh.write(AUTOTB_TVIN_D_mat, end_str());
}

// print perm Transactions
{
aesl_fh.write(AUTOTB_TVIN_perm, begin_str(AESL_transaction));
{
    sc_bv<64> __xlx_tmp_lv = __xlx_offset_byte_param_perm;
aesl_fh.write(AUTOTB_TVIN_perm, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.perm_depth);
aesl_fh.write(AUTOTB_TVIN_perm, end_str());
}

// print best_energy Transactions
{
aesl_fh.write(AUTOTB_TVIN_best_energy, begin_str(AESL_transaction));
{
    sc_bv<32> __xlx_tmp_lv = *((int*)__xlx_apatb_param_best_energy);
aesl_fh.write(AUTOTB_TVIN_best_energy, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.best_energy_depth);
aesl_fh.write(AUTOTB_TVIN_best_energy, end_str());
}

// print beta_start Transactions
{
aesl_fh.write(AUTOTB_TVIN_beta_start, begin_str(AESL_transaction));
{
    sc_bv<16> __xlx_tmp_lv = *((short*)__xlx_apatb_param_beta_start);
aesl_fh.write(AUTOTB_TVIN_beta_start, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.beta_start_depth);
aesl_fh.write(AUTOTB_TVIN_beta_start, end_str());
}

// print beta_step Transactions
{
aesl_fh.write(AUTOTB_TVIN_beta_step, begin_str(AESL_transaction));
{
    sc_bv<16> __xlx_tmp_lv = *((short*)__xlx_apatb_param_beta_step);
aesl_fh.write(AUTOTB_TVIN_beta_step, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.beta_step_depth);
aesl_fh.write(AUTOTB_TVIN_beta_step, end_str());
}

// print seed Transactions
{
aesl_fh.write(AUTOTB_TVIN_seed, begin_str(AESL_transaction));
{
    sc_bv<16> __xlx_tmp_lv = *((short*)__xlx_apatb_param_seed);
aesl_fh.write(AUTOTB_TVIN_seed, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.seed_depth);
aesl_fh.write(AUTOTB_TVIN_seed, end_str());
}

// print num_steps Transactions
{
aesl_fh.write(AUTOTB_TVIN_num_steps, begin_str(AESL_transaction));
{
    sc_bv<32> __xlx_tmp_lv = *((int*)&__xlx_apatb_param_num_steps);
aesl_fh.write(AUTOTB_TVIN_num_steps, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.num_steps_depth);
aesl_fh.write(AUTOTB_TVIN_num_steps, end_str());
}

CodeState = CALL_C_DUT;
pdit_qap_sa_hw_stub_wrapper(__xlx_apatb_param_F, __xlx_apatb_param_D_mat, __xlx_apatb_param_perm, __xlx_apatb_param_best_energy, __xlx_apatb_param_beta_start, __xlx_apatb_param_beta_step, __xlx_apatb_param_seed, __xlx_apatb_param_num_steps);
CodeState = DUMP_OUTPUTS;
#ifdef USE_BINARY_TV_FILE
{
aesl_fh.touch(AUTOTB_TVOUT_gmem2, 'b');
transaction<8> tr(12);
  __xlx_offset_byte_param_perm = 0*1;
  if (__xlx_apatb_param_perm) {
tr.import<1>((char*)__xlx_apatb_param_perm, 12, 0);
  }
tr.reorder();
aesl_fh.write(AUTOTB_TVOUT_gmem2, tr.p, tr.tbytes);
}

  tcl_file.set_num(12, &tcl_file.gmem2_depth);
#else
// print gmem2 Transactions
{
aesl_fh.write(AUTOTB_TVOUT_gmem2, begin_str(AESL_transaction));
{
  __xlx_offset_byte_param_perm = 0*1;
  if (__xlx_apatb_param_perm) {
    for (int j = 0  - 0, e = 12 - 0; j != e; ++j) {
sc_bv<8> __xlx_tmp_lv = ((char*)__xlx_apatb_param_perm)[j];
aesl_fh.write(AUTOTB_TVOUT_gmem2, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
    }
  }
}

  tcl_file.set_num(12, &tcl_file.gmem2_depth);
aesl_fh.write(AUTOTB_TVOUT_gmem2, end_str());
}

#endif
// print best_energy Transactions
{
aesl_fh.write(AUTOTB_TVOUT_best_energy, begin_str(AESL_transaction));
{
    sc_bv<32> __xlx_tmp_lv = *((int*)__xlx_apatb_param_best_energy);
aesl_fh.write(AUTOTB_TVOUT_best_energy, __xlx_tmp_lv.to_string(SC_HEX)+string("\n"));
}
  tcl_file.set_num(1, &tcl_file.best_energy_depth);
aesl_fh.write(AUTOTB_TVOUT_best_energy, end_str());
}

CodeState = DELETE_CHAR_BUFFERS;
AESL_transaction++;
tcl_file.set_num(AESL_transaction , &tcl_file.trans_num);
}
