// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2021.2 (64-bit)
// Copyright 1986-2021 Xilinx, Inc. All Rights Reserved.
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#include "xparameters.h"
#include "xpdit_qap_sa.h"

extern XPdit_qap_sa_Config XPdit_qap_sa_ConfigTable[];

XPdit_qap_sa_Config *XPdit_qap_sa_LookupConfig(u16 DeviceId) {
	XPdit_qap_sa_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XPDIT_QAP_SA_NUM_INSTANCES; Index++) {
		if (XPdit_qap_sa_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XPdit_qap_sa_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XPdit_qap_sa_Initialize(XPdit_qap_sa *InstancePtr, u16 DeviceId) {
	XPdit_qap_sa_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XPdit_qap_sa_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XPdit_qap_sa_CfgInitialize(InstancePtr, ConfigPtr);
}

#endif

