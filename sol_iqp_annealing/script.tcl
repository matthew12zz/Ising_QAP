############################################################
## This file is generated automatically by Vitis HLS.
## Please DO NOT edit it.
## Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
############################################################
open_project Ising_QAP
set_top pdit_qap_sa
add_files Ising_QAP/sources/pdit_iqp_sa.cpp
add_files Ising_QAP/sources/pdit_iqp_sa.h
add_files -tb Ising_QAP/sources/tb/tb_iqp.cpp
open_solution "sol_iqp_annealing" -flow_target vivado
set_part {xc7z020-clg400-1}
create_clock -period 10 -name default
source "./Ising_QAP/sol_iqp_annealing/directives.tcl"
csim_design
csynth_design
cosim_design
export_design -format ip_catalog
