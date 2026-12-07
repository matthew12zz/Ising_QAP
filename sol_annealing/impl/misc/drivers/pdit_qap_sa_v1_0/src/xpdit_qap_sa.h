// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef XPDIT_QAP_SA_H
#define XPDIT_QAP_SA_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xpdit_qap_sa_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
    u16 DeviceId;
    u32 Control_BaseAddress;
} XPdit_qap_sa_Config;
#endif

typedef struct {
    u64 Control_BaseAddress;
    u32 IsReady;
} XPdit_qap_sa;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XPdit_qap_sa_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XPdit_qap_sa_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XPdit_qap_sa_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XPdit_qap_sa_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
int XPdit_qap_sa_Initialize(XPdit_qap_sa *InstancePtr, u16 DeviceId);
XPdit_qap_sa_Config* XPdit_qap_sa_LookupConfig(u16 DeviceId);
int XPdit_qap_sa_CfgInitialize(XPdit_qap_sa *InstancePtr, XPdit_qap_sa_Config *ConfigPtr);
#else
int XPdit_qap_sa_Initialize(XPdit_qap_sa *InstancePtr, const char* InstanceName);
int XPdit_qap_sa_Release(XPdit_qap_sa *InstancePtr);
#endif

void XPdit_qap_sa_Start(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_IsDone(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_IsIdle(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_IsReady(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_EnableAutoRestart(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_DisableAutoRestart(XPdit_qap_sa *InstancePtr);

void XPdit_qap_sa_Set_F(XPdit_qap_sa *InstancePtr, u64 Data);
u64 XPdit_qap_sa_Get_F(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_D_mat(XPdit_qap_sa *InstancePtr, u64 Data);
u64 XPdit_qap_sa_Get_D_mat(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_perm(XPdit_qap_sa *InstancePtr, u64 Data);
u64 XPdit_qap_sa_Get_perm(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_Get_best_energy(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_Get_best_energy_vld(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_beta_start(XPdit_qap_sa *InstancePtr, u32 Data);
u32 XPdit_qap_sa_Get_beta_start(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_beta_step(XPdit_qap_sa *InstancePtr, u32 Data);
u32 XPdit_qap_sa_Get_beta_step(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_seed(XPdit_qap_sa *InstancePtr, u32 Data);
u32 XPdit_qap_sa_Get_seed(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_Set_num_steps(XPdit_qap_sa *InstancePtr, u32 Data);
u32 XPdit_qap_sa_Get_num_steps(XPdit_qap_sa *InstancePtr);

void XPdit_qap_sa_InterruptGlobalEnable(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_InterruptGlobalDisable(XPdit_qap_sa *InstancePtr);
void XPdit_qap_sa_InterruptEnable(XPdit_qap_sa *InstancePtr, u32 Mask);
void XPdit_qap_sa_InterruptDisable(XPdit_qap_sa *InstancePtr, u32 Mask);
void XPdit_qap_sa_InterruptClear(XPdit_qap_sa *InstancePtr, u32 Mask);
u32 XPdit_qap_sa_InterruptGetEnabled(XPdit_qap_sa *InstancePtr);
u32 XPdit_qap_sa_InterruptGetStatus(XPdit_qap_sa *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
