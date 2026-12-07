set moduleName pdit_qap_sa_Pipeline_MAC_LOOP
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
set C_modelName {pdit_qap_sa_Pipeline_MAC_LOOP}
set C_modelType { void 0 }
set C_modelArgList {
	{ sub_ln70_2 int 8 regular  }
	{ F_loc_V int 16 regular {array 144 { 1 1 } 1 1 }  }
	{ sub_ln70_4 int 8 regular  }
	{ anchor_V_3 int 8 regular  }
	{ j_V_4 int 8 regular  }
	{ mux_case_0384149 int 8 regular  }
	{ mux_case_1384253 int 8 regular  }
	{ mux_case_2384357 int 8 regular  }
	{ mux_case_3384461 int 8 regular  }
	{ mux_case_4384565 int 8 regular  }
	{ mux_case_5384669 int 8 regular  }
	{ mux_case_6384773 int 8 regular  }
	{ mux_case_7384877 int 8 regular  }
	{ mux_case_8384981 int 8 regular  }
	{ mux_case_9385085 int 8 regular  }
	{ mux_case_10385189 int 8 regular  }
	{ mux_case_11385293 int 8 regular  }
	{ sub_ln70_5 int 8 regular  }
	{ D_loc_V int 16 regular {array 144 { 1 1 } 1 1 }  }
	{ sub_ln70_3 int 8 regular  }
	{ dE_V_out int 32 regular {pointer 1}  }
}
set C_modelArgMapList {[ 
	{ "Name" : "sub_ln70_2", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "F_loc_V", "interface" : "memory", "bitwidth" : 16, "direction" : "READONLY"} , 
 	{ "Name" : "sub_ln70_4", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "anchor_V_3", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "j_V_4", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_0384149", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_1384253", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_2384357", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_3384461", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_4384565", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_5384669", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_6384773", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_7384877", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_8384981", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_9385085", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_10385189", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "mux_case_11385293", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "sub_ln70_5", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "D_loc_V", "interface" : "memory", "bitwidth" : 16, "direction" : "READONLY"} , 
 	{ "Name" : "sub_ln70_3", "interface" : "wire", "bitwidth" : 8, "direction" : "READONLY"} , 
 	{ "Name" : "dE_V_out", "interface" : "wire", "bitwidth" : 32, "direction" : "WRITEONLY"} ]}
# RTL Port declarations: 
set portNum 38
set portList { 
	{ ap_clk sc_in sc_logic 1 clock -1 } 
	{ ap_rst sc_in sc_logic 1 reset -1 active_high_sync } 
	{ ap_start sc_in sc_logic 1 start -1 } 
	{ ap_done sc_out sc_logic 1 predone -1 } 
	{ ap_idle sc_out sc_logic 1 done -1 } 
	{ ap_ready sc_out sc_logic 1 ready -1 } 
	{ sub_ln70_2 sc_in sc_lv 8 signal 0 } 
	{ F_loc_V_address0 sc_out sc_lv 8 signal 1 } 
	{ F_loc_V_ce0 sc_out sc_logic 1 signal 1 } 
	{ F_loc_V_q0 sc_in sc_lv 16 signal 1 } 
	{ F_loc_V_address1 sc_out sc_lv 8 signal 1 } 
	{ F_loc_V_ce1 sc_out sc_logic 1 signal 1 } 
	{ F_loc_V_q1 sc_in sc_lv 16 signal 1 } 
	{ sub_ln70_4 sc_in sc_lv 8 signal 2 } 
	{ anchor_V_3 sc_in sc_lv 8 signal 3 } 
	{ j_V_4 sc_in sc_lv 8 signal 4 } 
	{ mux_case_0384149 sc_in sc_lv 8 signal 5 } 
	{ mux_case_1384253 sc_in sc_lv 8 signal 6 } 
	{ mux_case_2384357 sc_in sc_lv 8 signal 7 } 
	{ mux_case_3384461 sc_in sc_lv 8 signal 8 } 
	{ mux_case_4384565 sc_in sc_lv 8 signal 9 } 
	{ mux_case_5384669 sc_in sc_lv 8 signal 10 } 
	{ mux_case_6384773 sc_in sc_lv 8 signal 11 } 
	{ mux_case_7384877 sc_in sc_lv 8 signal 12 } 
	{ mux_case_8384981 sc_in sc_lv 8 signal 13 } 
	{ mux_case_9385085 sc_in sc_lv 8 signal 14 } 
	{ mux_case_10385189 sc_in sc_lv 8 signal 15 } 
	{ mux_case_11385293 sc_in sc_lv 8 signal 16 } 
	{ sub_ln70_5 sc_in sc_lv 8 signal 17 } 
	{ D_loc_V_address0 sc_out sc_lv 8 signal 18 } 
	{ D_loc_V_ce0 sc_out sc_logic 1 signal 18 } 
	{ D_loc_V_q0 sc_in sc_lv 16 signal 18 } 
	{ D_loc_V_address1 sc_out sc_lv 8 signal 18 } 
	{ D_loc_V_ce1 sc_out sc_logic 1 signal 18 } 
	{ D_loc_V_q1 sc_in sc_lv 16 signal 18 } 
	{ sub_ln70_3 sc_in sc_lv 8 signal 19 } 
	{ dE_V_out sc_out sc_lv 32 signal 20 } 
	{ dE_V_out_ap_vld sc_out sc_logic 1 outvld 20 } 
}
set NewPortList {[ 
	{ "name": "ap_clk", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "clock", "bundle":{"name": "ap_clk", "role": "default" }} , 
 	{ "name": "ap_rst", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "reset", "bundle":{"name": "ap_rst", "role": "default" }} , 
 	{ "name": "ap_start", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "start", "bundle":{"name": "ap_start", "role": "default" }} , 
 	{ "name": "ap_done", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "predone", "bundle":{"name": "ap_done", "role": "default" }} , 
 	{ "name": "ap_idle", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "done", "bundle":{"name": "ap_idle", "role": "default" }} , 
 	{ "name": "ap_ready", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "ready", "bundle":{"name": "ap_ready", "role": "default" }} , 
 	{ "name": "sub_ln70_2", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70_2", "role": "default" }} , 
 	{ "name": "F_loc_V_address0", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "F_loc_V", "role": "address0" }} , 
 	{ "name": "F_loc_V_ce0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "F_loc_V", "role": "ce0" }} , 
 	{ "name": "F_loc_V_q0", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "F_loc_V", "role": "q0" }} , 
 	{ "name": "F_loc_V_address1", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "F_loc_V", "role": "address1" }} , 
 	{ "name": "F_loc_V_ce1", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "F_loc_V", "role": "ce1" }} , 
 	{ "name": "F_loc_V_q1", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "F_loc_V", "role": "q1" }} , 
 	{ "name": "sub_ln70_4", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70_4", "role": "default" }} , 
 	{ "name": "anchor_V_3", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "anchor_V_3", "role": "default" }} , 
 	{ "name": "j_V_4", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "j_V_4", "role": "default" }} , 
 	{ "name": "mux_case_0384149", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_0384149", "role": "default" }} , 
 	{ "name": "mux_case_1384253", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_1384253", "role": "default" }} , 
 	{ "name": "mux_case_2384357", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_2384357", "role": "default" }} , 
 	{ "name": "mux_case_3384461", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_3384461", "role": "default" }} , 
 	{ "name": "mux_case_4384565", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_4384565", "role": "default" }} , 
 	{ "name": "mux_case_5384669", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_5384669", "role": "default" }} , 
 	{ "name": "mux_case_6384773", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_6384773", "role": "default" }} , 
 	{ "name": "mux_case_7384877", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_7384877", "role": "default" }} , 
 	{ "name": "mux_case_8384981", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_8384981", "role": "default" }} , 
 	{ "name": "mux_case_9385085", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_9385085", "role": "default" }} , 
 	{ "name": "mux_case_10385189", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_10385189", "role": "default" }} , 
 	{ "name": "mux_case_11385293", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "mux_case_11385293", "role": "default" }} , 
 	{ "name": "sub_ln70_5", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70_5", "role": "default" }} , 
 	{ "name": "D_loc_V_address0", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "D_loc_V", "role": "address0" }} , 
 	{ "name": "D_loc_V_ce0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "D_loc_V", "role": "ce0" }} , 
 	{ "name": "D_loc_V_q0", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "D_loc_V", "role": "q0" }} , 
 	{ "name": "D_loc_V_address1", "direction": "out", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "D_loc_V", "role": "address1" }} , 
 	{ "name": "D_loc_V_ce1", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "D_loc_V", "role": "ce1" }} , 
 	{ "name": "D_loc_V_q1", "direction": "in", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "D_loc_V", "role": "q1" }} , 
 	{ "name": "sub_ln70_3", "direction": "in", "datatype": "sc_lv", "bitwidth":8, "type": "signal", "bundle":{"name": "sub_ln70_3", "role": "default" }} , 
 	{ "name": "dE_V_out", "direction": "out", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "dE_V_out", "role": "default" }} , 
 	{ "name": "dE_V_out_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "dE_V_out", "role": "ap_vld" }}  ]}

set RtlHierarchyInfo {[
	{"ID" : "0", "Level" : "0", "Path" : "`AUTOTB_DUT_INST", "Parent" : "", "Child" : ["1", "2", "3"],
		"CDFG" : "pdit_qap_sa_Pipeline_MAC_LOOP",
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
			{"Name" : "sub_ln70_2", "Type" : "None", "Direction" : "I"},
			{"Name" : "F_loc_V", "Type" : "Memory", "Direction" : "I"},
			{"Name" : "sub_ln70_4", "Type" : "None", "Direction" : "I"},
			{"Name" : "anchor_V_3", "Type" : "None", "Direction" : "I"},
			{"Name" : "j_V_4", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_0384149", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_1384253", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_2384357", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_3384461", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_4384565", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_5384669", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_6384773", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_7384877", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_8384981", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_9385085", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_10385189", "Type" : "None", "Direction" : "I"},
			{"Name" : "mux_case_11385293", "Type" : "None", "Direction" : "I"},
			{"Name" : "sub_ln70_5", "Type" : "None", "Direction" : "I"},
			{"Name" : "D_loc_V", "Type" : "Memory", "Direction" : "I"},
			{"Name" : "sub_ln70_3", "Type" : "None", "Direction" : "I"},
			{"Name" : "dE_V_out", "Type" : "Vld", "Direction" : "O"}],
		"Loop" : [
			{"Name" : "MAC_LOOP", "PipelineType" : "UPC",
				"LoopDec" : {"FSMBitwidth" : "1", "FirstState" : "ap_ST_fsm_pp0_stage0", "FirstStateIter" : "ap_enable_reg_pp0_iter0", "FirstStateBlock" : "ap_block_pp0_stage0_subdone", "LastState" : "ap_ST_fsm_pp0_stage0", "LastStateIter" : "ap_enable_reg_pp0_iter5", "LastStateBlock" : "ap_block_pp0_stage0_subdone", "QuitState" : "ap_ST_fsm_pp0_stage0", "QuitStateIter" : "ap_enable_reg_pp0_iter5", "QuitStateBlock" : "ap_block_pp0_stage0_subdone", "OneDepthLoop" : "0", "has_ap_ctrl" : "1", "has_continue" : "0"}}]},
	{"ID" : "1", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.mux_124_8_1_1_U29", "Parent" : "0"},
	{"ID" : "2", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.am_submul_16s_16s_17s_31_4_1_U30", "Parent" : "0"},
	{"ID" : "3", "Level" : "1", "Path" : "`AUTOTB_DUT_INST.flow_control_loop_pipe_sequential_init_U", "Parent" : "0"}]}


set ArgLastReadFirstWriteLatency {
	pdit_qap_sa_Pipeline_MAC_LOOP {
		sub_ln70_2 {Type I LastRead 0 FirstWrite -1}
		F_loc_V {Type I LastRead 2 FirstWrite -1}
		sub_ln70_4 {Type I LastRead 0 FirstWrite -1}
		anchor_V_3 {Type I LastRead 0 FirstWrite -1}
		j_V_4 {Type I LastRead 0 FirstWrite -1}
		mux_case_0384149 {Type I LastRead 0 FirstWrite -1}
		mux_case_1384253 {Type I LastRead 0 FirstWrite -1}
		mux_case_2384357 {Type I LastRead 0 FirstWrite -1}
		mux_case_3384461 {Type I LastRead 0 FirstWrite -1}
		mux_case_4384565 {Type I LastRead 0 FirstWrite -1}
		mux_case_5384669 {Type I LastRead 0 FirstWrite -1}
		mux_case_6384773 {Type I LastRead 0 FirstWrite -1}
		mux_case_7384877 {Type I LastRead 0 FirstWrite -1}
		mux_case_8384981 {Type I LastRead 0 FirstWrite -1}
		mux_case_9385085 {Type I LastRead 0 FirstWrite -1}
		mux_case_10385189 {Type I LastRead 0 FirstWrite -1}
		mux_case_11385293 {Type I LastRead 0 FirstWrite -1}
		sub_ln70_5 {Type I LastRead 0 FirstWrite -1}
		D_loc_V {Type I LastRead 2 FirstWrite -1}
		sub_ln70_3 {Type I LastRead 0 FirstWrite -1}
		dE_V_out {Type O LastRead -1 FirstWrite 4}}}

set hasDtUnsupportedChannel 0

set PerformanceInfo {[
	{"Name" : "Latency", "Min" : "18", "Max" : "18"}
	, {"Name" : "Interval", "Min" : "18", "Max" : "18"}
]}

set PipelineEnableSignalInfo {[
	{"Pipeline" : "0", "EnableSignal" : "ap_enable_pp0"}
]}

set Spec2ImplPortList { 
	sub_ln70_2 { ap_none {  { sub_ln70_2 in_data 0 8 } } }
	F_loc_V { ap_memory {  { F_loc_V_address0 mem_address 1 8 }  { F_loc_V_ce0 mem_ce 1 1 }  { F_loc_V_q0 in_data 0 16 }  { F_loc_V_address1 MemPortADDR2 1 8 }  { F_loc_V_ce1 MemPortCE2 1 1 }  { F_loc_V_q1 in_data 0 16 } } }
	sub_ln70_4 { ap_none {  { sub_ln70_4 in_data 0 8 } } }
	anchor_V_3 { ap_none {  { anchor_V_3 in_data 0 8 } } }
	j_V_4 { ap_none {  { j_V_4 in_data 0 8 } } }
	mux_case_0384149 { ap_none {  { mux_case_0384149 in_data 0 8 } } }
	mux_case_1384253 { ap_none {  { mux_case_1384253 in_data 0 8 } } }
	mux_case_2384357 { ap_none {  { mux_case_2384357 in_data 0 8 } } }
	mux_case_3384461 { ap_none {  { mux_case_3384461 in_data 0 8 } } }
	mux_case_4384565 { ap_none {  { mux_case_4384565 in_data 0 8 } } }
	mux_case_5384669 { ap_none {  { mux_case_5384669 in_data 0 8 } } }
	mux_case_6384773 { ap_none {  { mux_case_6384773 in_data 0 8 } } }
	mux_case_7384877 { ap_none {  { mux_case_7384877 in_data 0 8 } } }
	mux_case_8384981 { ap_none {  { mux_case_8384981 in_data 0 8 } } }
	mux_case_9385085 { ap_none {  { mux_case_9385085 in_data 0 8 } } }
	mux_case_10385189 { ap_none {  { mux_case_10385189 in_data 0 8 } } }
	mux_case_11385293 { ap_none {  { mux_case_11385293 in_data 0 8 } } }
	sub_ln70_5 { ap_none {  { sub_ln70_5 in_data 0 8 } } }
	D_loc_V { ap_memory {  { D_loc_V_address0 mem_address 1 8 }  { D_loc_V_ce0 mem_ce 1 1 }  { D_loc_V_q0 in_data 0 16 }  { D_loc_V_address1 MemPortADDR2 1 8 }  { D_loc_V_ce1 MemPortCE2 1 1 }  { D_loc_V_q1 in_data 0 16 } } }
	sub_ln70_3 { ap_none {  { sub_ln70_3 in_data 0 8 } } }
	dE_V_out { ap_vld {  { dE_V_out out_data 1 32 }  { dE_V_out_ap_vld out_vld 1 1 } } }
}
