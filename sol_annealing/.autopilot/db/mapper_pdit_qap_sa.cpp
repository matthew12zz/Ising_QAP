#include <systemc>
#include <vector>
#include <iostream>
#include "hls_stream.h"
#include "ap_int.h"
#include "ap_fixed.h"
using namespace std;
using namespace sc_dt;
class AESL_RUNTIME_BC {
  public:
    AESL_RUNTIME_BC(const char* name) {
      file_token.open( name);
      if (!file_token.good()) {
        cout << "Failed to open tv file " << name << endl;
        exit (1);
      }
      file_token >> mName;//[[[runtime]]]
    }
    ~AESL_RUNTIME_BC() {
      file_token.close();
    }
    int read_size () {
      int size = 0;
      file_token >> mName;//[[transaction]]
      file_token >> mName;//transaction number
      file_token >> mName;//pop_size
      size = atoi(mName.c_str());
      file_token >> mName;//[[/transaction]]
      return size;
    }
  public:
    fstream file_token;
    string mName;
};
struct __cosim_s4__ { char data[4]; };
struct __cosim_s2__ { char data[2]; };
extern "C" void pdit_qap_sa(short*, short*, char*, int, int, int, volatile void *, __cosim_s2__, __cosim_s2__, __cosim_s2__, int);
extern "C" void apatb_pdit_qap_sa_hw(volatile void * __xlx_apatb_param_F, volatile void * __xlx_apatb_param_D_mat, volatile void * __xlx_apatb_param_perm, volatile void * __xlx_apatb_param_best_energy, __cosim_s2__* __xlx_apatb_param_beta_start, __cosim_s2__* __xlx_apatb_param_beta_step, __cosim_s2__* __xlx_apatb_param_seed, int __xlx_apatb_param_num_steps) {
  // Collect __xlx_F__tmp_vec
  vector<sc_bv<16> >__xlx_F__tmp_vec;
  for (int j = 0, e = 144; j != e; ++j) {
    sc_bv<16> _xlx_tmp_sc;
    _xlx_tmp_sc.range(7, 0) = ((char*)__xlx_apatb_param_F)[j*2+0];
    _xlx_tmp_sc.range(15, 8) = ((char*)__xlx_apatb_param_F)[j*2+1];
    __xlx_F__tmp_vec.push_back(_xlx_tmp_sc);
  }
  int __xlx_size_param_F = 144;
  int __xlx_offset_param_F = 0;
  int __xlx_offset_byte_param_F = 0*2;
  short* __xlx_F__input_buffer= new short[__xlx_F__tmp_vec.size()];
  for (int i = 0; i < __xlx_F__tmp_vec.size(); ++i) {
    __xlx_F__input_buffer[i] = __xlx_F__tmp_vec[i].range(15, 0).to_uint64();
  }
  // Collect __xlx_D_mat__tmp_vec
  vector<sc_bv<16> >__xlx_D_mat__tmp_vec;
  for (int j = 0, e = 144; j != e; ++j) {
    sc_bv<16> _xlx_tmp_sc;
    _xlx_tmp_sc.range(7, 0) = ((char*)__xlx_apatb_param_D_mat)[j*2+0];
    _xlx_tmp_sc.range(15, 8) = ((char*)__xlx_apatb_param_D_mat)[j*2+1];
    __xlx_D_mat__tmp_vec.push_back(_xlx_tmp_sc);
  }
  int __xlx_size_param_D_mat = 144;
  int __xlx_offset_param_D_mat = 0;
  int __xlx_offset_byte_param_D_mat = 0*2;
  short* __xlx_D_mat__input_buffer= new short[__xlx_D_mat__tmp_vec.size()];
  for (int i = 0; i < __xlx_D_mat__tmp_vec.size(); ++i) {
    __xlx_D_mat__input_buffer[i] = __xlx_D_mat__tmp_vec[i].range(15, 0).to_uint64();
  }
  // Collect __xlx_perm__tmp_vec
  vector<sc_bv<8> >__xlx_perm__tmp_vec;
  for (int j = 0, e = 12; j != e; ++j) {
    __xlx_perm__tmp_vec.push_back(((char*)__xlx_apatb_param_perm)[j]);
  }
  int __xlx_size_param_perm = 12;
  int __xlx_offset_param_perm = 0;
  int __xlx_offset_byte_param_perm = 0*1;
  char* __xlx_perm__input_buffer= new char[__xlx_perm__tmp_vec.size()];
  for (int i = 0; i < __xlx_perm__tmp_vec.size(); ++i) {
    __xlx_perm__input_buffer[i] = __xlx_perm__tmp_vec[i].range(7, 0).to_uint64();
  }
  // DUT call
  pdit_qap_sa(__xlx_F__input_buffer, __xlx_D_mat__input_buffer, __xlx_perm__input_buffer, __xlx_offset_byte_param_F, __xlx_offset_byte_param_D_mat, __xlx_offset_byte_param_perm, __xlx_apatb_param_best_energy, *__xlx_apatb_param_beta_start, *__xlx_apatb_param_beta_step, *__xlx_apatb_param_seed, __xlx_apatb_param_num_steps);
// print __xlx_apatb_param_F
  sc_bv<16>*__xlx_F_output_buffer = new sc_bv<16>[__xlx_size_param_F];
  for (int i = 0; i < __xlx_size_param_F; ++i) {
    __xlx_F_output_buffer[i] = __xlx_F__input_buffer[i+__xlx_offset_param_F];
  }
  for (int i = 0; i < __xlx_size_param_F; ++i) {
    ((char*)__xlx_apatb_param_F)[i*2+0] = __xlx_F_output_buffer[i].range(7, 0).to_uint();
    ((char*)__xlx_apatb_param_F)[i*2+1] = __xlx_F_output_buffer[i].range(15, 8).to_uint();
  }
// print __xlx_apatb_param_D_mat
  sc_bv<16>*__xlx_D_mat_output_buffer = new sc_bv<16>[__xlx_size_param_D_mat];
  for (int i = 0; i < __xlx_size_param_D_mat; ++i) {
    __xlx_D_mat_output_buffer[i] = __xlx_D_mat__input_buffer[i+__xlx_offset_param_D_mat];
  }
  for (int i = 0; i < __xlx_size_param_D_mat; ++i) {
    ((char*)__xlx_apatb_param_D_mat)[i*2+0] = __xlx_D_mat_output_buffer[i].range(7, 0).to_uint();
    ((char*)__xlx_apatb_param_D_mat)[i*2+1] = __xlx_D_mat_output_buffer[i].range(15, 8).to_uint();
  }
// print __xlx_apatb_param_perm
  sc_bv<8>*__xlx_perm_output_buffer = new sc_bv<8>[__xlx_size_param_perm];
  for (int i = 0; i < __xlx_size_param_perm; ++i) {
    __xlx_perm_output_buffer[i] = __xlx_perm__input_buffer[i+__xlx_offset_param_perm];
  }
  for (int i = 0; i < __xlx_size_param_perm; ++i) {
    ((char*)__xlx_apatb_param_perm)[i] = __xlx_perm_output_buffer[i].to_uint();
  }
}
