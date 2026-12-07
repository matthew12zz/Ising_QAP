set moduleName pdit_qap_sa_Pipeline_INIT_E_J
set isTopModule 0
set isCombinational 0
set isDatapathOnly 0
set isPipelined 1
set pipeline_type none
set FunctionProtocol ap_ctrl_hs
set isOneStateSeq 0
set ProfileFlag 0
set StallSigGenFlag 0
set isEnableWaveformDebug 1
set C_modelName {pdit_qap_sa_Pipeline_INIT_E_J}
set C_modelType { void 0 }
set C_modelArgList {
	{ sub_ln70 int 8 regular  }
	{ F_loc_V int 16 regular {array 144 { 1 3 } 1 1 }  }
	{ p_V_1 int 8 regular  }
	{ p_V_2 int 8 regular  }
	{ p_V_3 int 8 regular  }
	{ p_V_4 int 8 regular  }
	{ p_V_5 int 8 regular  }
	{ p_V_6 int 8 regular  }
	{ p_V_7 int 8 regular  }
	{ p_V_8 int 8 regular  }
	{ p_V_9 int 8 regular  }
	{ p_V_10 int 8 regular  }
	{ empty int 8 regular  }
	{ p_V int 8 regular  }
	{ sub_ln70_1 int 8 regular  }
	{ D_loc_V int 16 regular {array 144 { 1 3 } 1 1 }  }
	{ curr_e_V_2_out int 32 regular {pointer 2}  }
}
set C_modelArgMapList {[ 
	{ "Name" : "sub_ln70", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "F_loc_V", "interface" : "memory", "bitwidth" : 16, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_1", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_2", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_3", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_4", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_5", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_6", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_7", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_8", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_9", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V_10", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "empty", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "p_V", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "sub_ln70_1", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "D_loc_V", "interface" : "memory", "bitwidth" : 16, "direction" : "READONLY"} , 
 	{ "Name" : "curr_e_V_2_out", "interface" : "wire", "bitwidth" : 32, "direction" : "READWRITE"} ]}
# RTL Port declarations: 
set portNum 29
set portList { 
	{ ap_clk sc_in sc_logic 1 clock -1 } 
	{ ap_rst sc_in sc_logic 1 reset -1 active_high_sync } 
	{ ap_start sc_in sc_logic 1 start -1 } 
	{ ap_done sc_out sc_logic 1 predone -1 } 
	{ ap_idle sc_out sc_logic 1 done -1 } 
	{ ap_ready sc_out sc_logic 1 ready -1 } 
	{ sub_ln70 sc_in sc_lv 8 signal 0 } 
	{ F_loc_V_address0 sc_out sc_lv 8 signal 1 } 
	{ F_loc_V_ce0 sc_out sc_logic 1 signal 1 } 
	{ F_loc_V_q0 sc_in sc_lv 16 signal 1 } 
	{ p_V_1 sc_in sc_lv 8 signal 2 } 
	{ p_V_2 sc_in sc_lv 8 signal 3 } 
	{ p_V_3 sc_in sc_lv 8 signal 4 } 
	{ p_V_4 sc_in sc_lv 8 signal 5 } 
	{ p_V_5 sc_in sc_lv 8 signal 6 } 
	{ p_V_6 sc_in sc_lv 8 signal 7 } 
	{ p_V_7 sc_in sc_lv 8 signal 8 } 
	{ p_V_8 sc_in sc_lv 8 signal 9 } 
	{ p_V_9 sc_in sc_lv 8 signal 10 } 
	{ p_V_10 sc_in sc_lv 8 signal 11 } 
	{ empty sc_in sc_lv 8 signal 12 } 
	{ p_V sc_in sc_lv 8 signal 13 } 
	{ sub_ln70_1 sc_in sc_lv 8 signal 14 } 
	{ D_loc_V_address0 sc_out sc_lv 8 signal 15 } 
	{ D_loc_V_ce0 sc_out sc_logic 1 signal 15 } 
	{ D_loc_V_q0 sc_in sc_lv 16 signal 15 } 
	{ curr_e_V_2_out_i sc_in sc_lv 32 signal 16 } 
	{ curr_e_V_2_out_o sc_out sc_lv 32 signal 16 } 
	{ curr_e_V_2_out_o_ap_vld sc_out sc_logic 1 outvld 16 } 
}
set NewPortList {[ 
	{ "name": "ap_clk", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "clock", "bundle":{"name": "ap_clk", "role": "default" }} , 
 	{ "name": "ap_rst", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "reset", "bundle":{"name": "ap_rst", "role": "default" }} , 
 	{ "name": "ap_start", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "start", "bundle":{"name": "ap_start", "role": "default" }} , 
 	{ "name": "ap_done", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "predone", "bundle":{"name": "ap_done", "role": "default" }} , 
 	{ "name": "ap_idle", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "done", "bundle":{"name": "ap_idle", "role": "default" }} , 
 	{ "name": "ap_ready", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "ready", "bundle":{"name": "ap_ready", "role": "default" }} , 
 	{ "name": "sub_ln70", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70", "role": "default" }} , 
 	{ "name": "F_loc_V_address0", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "F_loc_V", "role": "address0" }} , 
 	{ "name": "F_loc_V_ce0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "F_loc_V", "role": "ce0" }} , 
 	{ "name": "F_loc_V_q0", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "F_loc_V", "role": "q0" }} , 
 	{ "name": "p_V_1", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_1", "role": "default" }} , 
 	{ "name": "p_V_2", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_2", "role": "default" }} , 
 	{ "name": "p_V_3", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_3", "role": "default" }} , 
 	{ "name": "p_V_4", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_4", "role": "default" }} , 
 	{ "name": "p_V_5", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_5", "role": "default" }} , 
 	{ "name": "p_V_6", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_6", "role": "default" }} , 
 	{ "name": "p_V_7", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_7", "role": "default" }} , 
 	{ "name": "p_V_8", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_8", "role": "default" }} , 
 	{ "name": "p_V_9", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_9", "role": "default" }} , 
 	{ "name": "p_V_10", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V_10", "role": "default" }} , 
 	{ "name": "empty", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "empty", "role": "default" }} , 
 	{ "name": "p_V", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "p_V", "role": "default" }} , 
 	{ "name": "sub_ln70_1", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70_1", "role": "default" }} , 
 	{ "name": "D_loc_V_address0", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "D_loc_V", "role": "address0" }} , 
 	{ "name": "D_loc_V_ce0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "D_loc_V", "role": "ce0" }} , 
 	{ "name": "D_loc_V_q0", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "D_loc_V", "role": "q0" }} , 
 	{ "name": "curr_e_V_2_out_i", "direction": "in", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "curr_e_V_2_out", "role": "i" }} , 
 	{ "name": "curr_e_V_2_out_o", "direction": "out", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "curr_e_V_2_out", "role": "o" }} , 
 	{ "name": "curr_e_V_2_out_o_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "curr_e_V_2_out", "role": "o_ap_vld" }}  ]}

set RtlHierarchyInfo {[
	{"ID" : "0", "Level" : "0", "Path" : "`AUTOTB_DUT_INST", "Parent" : "", "Child" : ["1", "2", "3"],
		"CDFG" : "pdit_qap_sa_Pipeline_INIT_E_J",
		"Protocol" : "ap_ctrl_hs",
		"ControlExist" : "1", "ap_start" : "1", "ap_ready" : "1", "ap_done" : "1", "ap_continue" : "0", "ap_idle" : "1", "real_start" : "0",
		"Pipeline" : "None", "UnalignedPipeline" : "0", "RewindPipeline" : "0", "ProcessNetwork" : "0",
		"II" : "0",
		"VariableLatency" : "1", "ExactLatency" : "-1", "EstimateLatencyMin" : "18", "EstimateLatencyMax" : "18",
		"Combinational" : "0",
		"Datapath" : "0",
		"ClockEnable" : "0",
		"HasSubDataflow" : "0",
		"InDataflowNetwork" : "0",
		"HasNonBlockingOperation" : "0",
		"IsBlackBox" : "0",
		"Port" : [
			{"Name" : "sub_ln70", "Type" : "None", "Direction" : "I"},
			{"Name" : "F_loc_V", "Type" : "Memory", "Direction" : "I"},
			{"Name" : "p_V_1", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_2", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_3", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_4", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_5", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_6", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_7", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_8", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_9", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V_10", "Type" : "None", "Direction" : "I"},
			{"Name" : "empty", "Type" : "None", "Direction" : "I"},
			{"Name" : "p_V", "Type" : "None", "Direction" : "I"},
			{"Name" : "sub_ln70_1", "Type" : "None", "Direction" : "I"},
			{"Name" : "D_loc_V", "Type" : "Memory", "Direction" : "I"},
			{"Name" : "curr_e_V_2_out", "Type" : "OVld", "Direction" : "IO"}],
		"Loop" : [
			{"Name" : "INIT_E_J", "PipelineType" : "UPC",
				"LoopDec" : {"FSMBitwidth" : "1", "FirstState" : "ap_ST_fsm_pp0_stage0", "FirstStateIter" : "ap_enable_reg_pp0_iter0", "FirstStateBlock" : "ap_block_pp0_stage0_subdone", "LastState" : "ap_ST_fsm_pp0_stage0", "LastStateIter" : "ap_enable_reg_pp0_iter5", "LastStateBlock" : "ap_block_pp0_stage0_subdone", "QuitState" : "ap_ST_fsm_pp0_stage0", "QuitStateIter" : "ap_enable_reg_pp0_iter5", "QuitStateBlock" : "ap_block_pp0_stage0_subdone", "OneDepthLoop" : "0", "has_ap_ctrl" : "1", "has_continue" : "0"}}]},
	{"ID" : "1", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.mux_124_8_1_1_U8", "Parent" : "0"},
	{"ID" : "2", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.mac_muladd_16s_16s_32ns_32_4_1_U9", "Parent" : "0"},
	{"ID" : "3", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.flow_control_loop_pipe_sequential_init_U", "Parent" : "0"}]}


set ArgLastReadFirstWriteLatency {
	pdit_qap_sa_Pipeline_INIT_E_J {
		sub_ln70 {Type I LastRead 0 FirstWrite -1}
		F_loc_V {Type I LastRead 1 FirstWrite -1}
		p_V_1 {Type I LastRead 0 FirstWrite -1}
		p_V_2 {Type I LastRead 0 FirstWrite -1}
		p_V_3 {Type I LastRead 0 FirstWrite -1}
		p_V_4 {Type I LastRead 0 FirstWrite -1}
		p_V_5 {Type I LastRead 0 FirstWrite -1}
		p_V_6 {Type I LastRead 0 FirstWrite -1}
		p_V_7 {Type I LastRead 0 FirstWrite -1}
		p_V_8 {Type I LastRead 0 FirstWrite -1}
		p_V_9 {Type I LastRead 0 FirstWrite -1}
		p_V_10 {Type I LastRead 0 FirstWrite -1}
		empty {Type I LastRead 0 FirstWrite -1}
		p_V {Type I LastRead 0 FirstWrite -1}
		sub_ln70_1 {Type I LastRead 0 FirstWrite -1}
		D_loc_V {Type I LastRead 1 FirstWrite -1}
		curr_e_V_2_out {Type IO LastRead 4 FirstWrite 5}}}

set hasDtUnsupportedChannel 0

set PerformanceInfo {[
	{"Name" : "Latency", "Min" : "18", "Max" : "18"}
	, {"Name" : "Interval", "Min" : "18", "Max" : "18"}
]}

set PipelineEnableSignalInfo {[
	{"Pipeline" : "0", "EnableSignal" : "ap_enable_pp0"}
]}

set Spec2ImplPortList { 
	sub_ln70 { ap_none {  { sub_ln70 in_data 0 8 } } }
	F_loc_V { ap_memory {  { F_loc_V_address0 mem_address 1 8 }  { F_loc_V_ce0 mem_ce 1 1 }  { F_loc_V_q0 in_data 0 16 } } }
	p_V_1 { ap_none {  { p_V_1 in_data 0 8 } } }
	p_V_2 { ap_none {  { p_V_2 in_data 0 8 } } }
	p_V_3 { ap_none {  { p_V_3 in_data 0 8 } } }
	p_V_4 { ap_none {  { p_V_4 in_data 0 8 } } }
	p_V_5 { ap_none {  { p_V_5 in_data 0 8 } } }
	p_V_6 { ap_none {  { p_V_6 in_data 0 8 } } }
	p_V_7 { ap_none {  { p_V_7 in_data 0 8 } } }
	p_V_8 { ap_none {  { p_V_8 in_data 0 8 } } }
	p_V_9 { ap_none {  { p_V_9 in_data 0 8 } } }
	p_V_10 { ap_none {  { p_V_10 in_data 0 8 } } }
	empty { ap_none {  { empty in_data 0 8 } } }
	p_V { ap_none {  { p_V in_data 0 8 } } }
	sub_ln70_1 { ap_none {  { sub_ln70_1 in_data 0 8 } } }
	D_loc_V { ap_memory {  { D_loc_V_address0 mem_address 1 8 }  { D_loc_V_ce0 mem_ce 1 1 }  { D_loc_V_q0 in_data 0 16 } } }
	curr_e_V_2_out { ap_ovld {  { curr_e_V_2_out_i in_data 0 32 }  { curr_e_V_2_out_o out_data 1 32 }  { curr_e_V_2_out_o_ap_vld out_vld 1 1 } } }
}
