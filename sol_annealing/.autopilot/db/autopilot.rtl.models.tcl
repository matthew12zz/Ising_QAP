set SynModuleInfo {
  {SRCNAME pdit_qap_sa_Pipeline_LOAD_J MODELNAME pdit_qap_sa_Pipeline_LOAD_J RTLNAME pdit_qap_sa_pdit_qap_sa_Pipeline_LOAD_J
    SUBMODULES {
      {MODELNAME pdit_qap_sa_flow_control_loop_pipe_sequential_init RTLNAME pdit_qap_sa_flow_control_loop_pipe_sequential_init BINDTYPE interface TYPE internal_upc_flow_control INSTNAME pdit_qap_sa_flow_control_loop_pipe_sequential_init_U}
    }
  }
  {SRCNAME pdit_qap_sa_Pipeline_INIT_E_J MODELNAME pdit_qap_sa_Pipeline_INIT_E_J RTLNAME pdit_qap_sa_pdit_qap_sa_Pipeline_INIT_E_J
    SUBMODULES {
      {MODELNAME pdit_qap_sa_mux_124_8_1_1 RTLNAME pdit_qap_sa_mux_124_8_1_1 BINDTYPE op TYPE mux IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_mac_muladd_16s_16s_32ns_32_4_1 RTLNAME pdit_qap_sa_mac_muladd_16s_16s_32ns_32_4_1 BINDTYPE op TYPE add IMPL dsp LATENCY 3 ALLOW_PRAGMA 1}
    }
  }
  {SRCNAME pdit_qap_sa_Pipeline_MAC_LOOP MODELNAME pdit_qap_sa_Pipeline_MAC_LOOP RTLNAME pdit_qap_sa_pdit_qap_sa_Pipeline_MAC_LOOP
    SUBMODULES {
      {MODELNAME pdit_qap_sa_am_submul_16s_16s_17s_31_4_1 RTLNAME pdit_qap_sa_am_submul_16s_16s_17s_31_4_1 BINDTYPE op TYPE mul IMPL dsp LATENCY 3 ALLOW_PRAGMA 1}
    }
  }
  {SRCNAME pdit_qap_sa_Pipeline_WRITE_OUT MODELNAME pdit_qap_sa_Pipeline_WRITE_OUT RTLNAME pdit_qap_sa_pdit_qap_sa_Pipeline_WRITE_OUT}
  {SRCNAME pdit_qap_sa MODELNAME pdit_qap_sa RTLNAME pdit_qap_sa IS_TOP 1
    SUBMODULES {
      {MODELNAME pdit_qap_sa_mux_128_8_1_1 RTLNAME pdit_qap_sa_mux_128_8_1_1 BINDTYPE op TYPE mux IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_mux_83_8_1_1 RTLNAME pdit_qap_sa_mux_83_8_1_1 BINDTYPE op TYPE mux IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_mux_83_32_1_1 RTLNAME pdit_qap_sa_mux_83_32_1_1 BINDTYPE op TYPE mux IMPL auto LATENCY 0 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_mul_mul_16s_16s_32_4_1 RTLNAME pdit_qap_sa_mul_mul_16s_16s_32_4_1 BINDTYPE op TYPE mul IMPL dsp LATENCY 3 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R RTLNAME pdit_qap_sa_corr_lut_i_i_ROM_AUTO_1R BINDTYPE storage TYPE rom IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R RTLNAME pdit_qap_sa_sig_lut_i_i_ROM_AUTO_1R BINDTYPE storage TYPE rom IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_F_loc_V_RAM_AUTO_1R1W RTLNAME pdit_qap_sa_F_loc_V_RAM_AUTO_1R1W BINDTYPE storage TYPE ram IMPL auto LATENCY 2 ALLOW_PRAGMA 1}
      {MODELNAME pdit_qap_sa_control_s_axi RTLNAME pdit_qap_sa_control_s_axi BINDTYPE interface TYPE interface_s_axilite}
      {MODELNAME pdit_qap_sa_gmem0_m_axi RTLNAME pdit_qap_sa_gmem0_m_axi BINDTYPE interface TYPE interface_m_axi}
      {MODELNAME pdit_qap_sa_gmem1_m_axi RTLNAME pdit_qap_sa_gmem1_m_axi BINDTYPE interface TYPE interface_m_axi}
      {MODELNAME pdit_qap_sa_gmem2_m_axi RTLNAME pdit_qap_sa_gmem2_m_axi BINDTYPE interface TYPE interface_m_axi}
    }
  }
}
