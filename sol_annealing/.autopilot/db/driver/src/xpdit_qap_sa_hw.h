// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
// control
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        bit 5 - enable ap_local_deadlock interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (COR/TOW)
//        bit 1 - ap_ready (COR/TOW)
//        bit 5 - ap_local_deadlock (COR/TOW)
//        others - reserved
// 0x10 : Data signal of F
//        bit 31~0 - F[31:0] (Read/Write)
// 0x14 : Data signal of F
//        bit 31~0 - F[63:32] (Read/Write)
// 0x18 : reserved
// 0x1c : Data signal of D_mat
//        bit 31~0 - D_mat[31:0] (Read/Write)
// 0x20 : Data signal of D_mat
//        bit 31~0 - D_mat[63:32] (Read/Write)
// 0x24 : reserved
// 0x28 : Data signal of perm
//        bit 31~0 - perm[31:0] (Read/Write)
// 0x2c : Data signal of perm
//        bit 31~0 - perm[63:32] (Read/Write)
// 0x30 : reserved
// 0x34 : Data signal of best_energy
//        bit 31~0 - best_energy[31:0] (Read)
// 0x38 : Control signal of best_energy
//        bit 0  - best_energy_ap_vld (Read/COR)
//        others - reserved
// 0x44 : Data signal of beta_start
//        bit 15~0 - beta_start[15:0] (Read/Write)
//        others   - reserved
// 0x48 : reserved
// 0x4c : Data signal of beta_step
//        bit 15~0 - beta_step[15:0] (Read/Write)
//        others   - reserved
// 0x50 : reserved
// 0x54 : Data signal of seed
//        bit 15~0 - seed[15:0] (Read/Write)
//        others   - reserved
// 0x58 : reserved
// 0x5c : Data signal of num_steps
//        bit 31~0 - num_steps[31:0] (Read/Write)
// 0x60 : reserved
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL          0x00
#define XPDIT_QAP_SA_CONTROL_ADDR_GIE              0x04
#define XPDIT_QAP_SA_CONTROL_ADDR_IER              0x08
#define XPDIT_QAP_SA_CONTROL_ADDR_ISR              0x0c
#define XPDIT_QAP_SA_CONTROL_ADDR_F_DATA           0x10
#define XPDIT_QAP_SA_CONTROL_BITS_F_DATA           64
#define XPDIT_QAP_SA_CONTROL_ADDR_D_MAT_DATA       0x1c
#define XPDIT_QAP_SA_CONTROL_BITS_D_MAT_DATA       64
#define XPDIT_QAP_SA_CONTROL_ADDR_PERM_DATA        0x28
#define XPDIT_QAP_SA_CONTROL_BITS_PERM_DATA        64
#define XPDIT_QAP_SA_CONTROL_ADDR_BEST_ENERGY_DATA 0x34
#define XPDIT_QAP_SA_CONTROL_BITS_BEST_ENERGY_DATA 32
#define XPDIT_QAP_SA_CONTROL_ADDR_BEST_ENERGY_CTRL 0x38
#define XPDIT_QAP_SA_CONTROL_ADDR_BETA_START_DATA  0x44
#define XPDIT_QAP_SA_CONTROL_BITS_BETA_START_DATA  16
#define XPDIT_QAP_SA_CONTROL_ADDR_BETA_STEP_DATA   0x4c
#define XPDIT_QAP_SA_CONTROL_BITS_BETA_STEP_DATA   16
#define XPDIT_QAP_SA_CONTROL_ADDR_SEED_DATA        0x54
#define XPDIT_QAP_SA_CONTROL_BITS_SEED_DATA        16
#define XPDIT_QAP_SA_CONTROL_ADDR_NUM_STEPS_DATA   0x5c
#define XPDIT_QAP_SA_CONTROL_BITS_NUM_STEPS_DATA   32

