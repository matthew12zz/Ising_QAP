// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
/***************************** Include Files *********************************/
#include "xpdit_qap_sa.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XPdit_qap_sa_CfgInitialize(XPdit_qap_sa *InstancePtr, XPdit_qap_sa_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XPdit_qap_sa_Start(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL) & 0x80;
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XPdit_qap_sa_IsDone(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XPdit_qap_sa_IsIdle(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XPdit_qap_sa_IsReady(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XPdit_qap_sa_EnableAutoRestart(XPdit_qap_sa *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XPdit_qap_sa_DisableAutoRestart(XPdit_qap_sa *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_AP_CTRL, 0);
}

void XPdit_qap_sa_Set_F(XPdit_qap_sa *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_F_DATA, (u32)(Data));
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_F_DATA + 4, (u32)(Data >> 32));
}

u64 XPdit_qap_sa_Get_F(XPdit_qap_sa *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_F_DATA);
    Data += (u64)XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_F_DATA + 4) << 32;
    return Data;
}

void XPdit_qap_sa_Set_D_mat(XPdit_qap_sa *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_D_MAT_DATA, (u32)(Data));
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_D_MAT_DATA + 4, (u32)(Data >> 32));
}

u64 XPdit_qap_sa_Get_D_mat(XPdit_qap_sa *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_D_MAT_DATA);
    Data += (u64)XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_D_MAT_DATA + 4) << 32;
    return Data;
}

void XPdit_qap_sa_Set_perm(XPdit_qap_sa *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_PERM_DATA, (u32)(Data));
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_PERM_DATA + 4, (u32)(Data >> 32));
}

u64 XPdit_qap_sa_Get_perm(XPdit_qap_sa *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_PERM_DATA);
    Data += (u64)XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_PERM_DATA + 4) << 32;
    return Data;
}

u32 XPdit_qap_sa_Get_best_energy(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BEST_ENERGY_DATA);
    return Data;
}

u32 XPdit_qap_sa_Get_best_energy_vld(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BEST_ENERGY_CTRL);
    return Data & 0x1;
}

void XPdit_qap_sa_Set_beta_start(XPdit_qap_sa *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BETA_START_DATA, Data);
}

u32 XPdit_qap_sa_Get_beta_start(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BETA_START_DATA);
    return Data;
}

void XPdit_qap_sa_Set_beta_step(XPdit_qap_sa *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BETA_STEP_DATA, Data);
}

u32 XPdit_qap_sa_Get_beta_step(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_BETA_STEP_DATA);
    return Data;
}

void XPdit_qap_sa_Set_seed(XPdit_qap_sa *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_SEED_DATA, Data);
}

u32 XPdit_qap_sa_Get_seed(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_SEED_DATA);
    return Data;
}

void XPdit_qap_sa_Set_num_steps(XPdit_qap_sa *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_NUM_STEPS_DATA, Data);
}

u32 XPdit_qap_sa_Get_num_steps(XPdit_qap_sa *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_NUM_STEPS_DATA);
    return Data;
}

void XPdit_qap_sa_InterruptGlobalEnable(XPdit_qap_sa *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_GIE, 1);
}

void XPdit_qap_sa_InterruptGlobalDisable(XPdit_qap_sa *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_GIE, 0);
}

void XPdit_qap_sa_InterruptEnable(XPdit_qap_sa *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_IER);
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_IER, Register | Mask);
}

void XPdit_qap_sa_InterruptDisable(XPdit_qap_sa *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_IER);
    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_IER, Register & (~Mask));
}

void XPdit_qap_sa_InterruptClear(XPdit_qap_sa *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XPdit_qap_sa_WriteReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_ISR, Mask);
}

u32 XPdit_qap_sa_InterruptGetEnabled(XPdit_qap_sa *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_IER);
}

u32 XPdit_qap_sa_InterruptGetStatus(XPdit_qap_sa *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XPdit_qap_sa_ReadReg(InstancePtr->Control_BaseAddress, XPDIT_QAP_SA_CONTROL_ADDR_ISR);
}

