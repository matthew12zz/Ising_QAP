# This script segment is generated automatically by AutoPilot

set axilite_register_dict [dict create]
set port_control {
F { 
	dir I
	width 64
	depth 1
	mode ap_none
	offset 16
	offset_end 27
}
D_mat { 
	dir I
	width 64
	depth 1
	mode ap_none
	offset 28
	offset_end 39
}
perm { 
	dir I
	width 64
	depth 1
	mode ap_none
	offset 40
	offset_end 51
}
best_energy { 
	dir O
	width 32
	depth 1
	mode ap_vld
	offset 52
	offset_end 59
}
beta_start { 
	dir I
	width 16
	depth 1
	mode ap_none
	offset 68
	offset_end 75
}
beta_step { 
	dir I
	width 16
	depth 1
	mode ap_none
	offset 76
	offset_end 83
}
seed { 
	dir I
	width 16
	depth 1
	mode ap_none
	offset 84
	offset_end 91
}
num_steps { 
	dir I
	width 32
	depth 1
	mode ap_none
	offset 92
	offset_end 99
}
ap_start {
	mailbox_input_ctrl 0
	mailbox_output_ctrl 0
	auto_restart_enabled 1
	auto_restart_counter_num 0
	auto_restart_counter_offset 16
	auto_restart_counter_size 32
}
ap_done { }
ap_ready { }
ap_idle { }
ap_local_deadlock { 
	dir O
	width 1
	depth 1
	mode ap_none
	offset -1
	offset_end -1
}
interrupt {
    ap_local_deadlock 5
}
}
dict set axilite_register_dict control $port_control


