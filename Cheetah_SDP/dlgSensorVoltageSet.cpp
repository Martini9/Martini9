#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgSensorVoltageSet.h"
#include	"main.h"

void funcDlgSVSInit(HWND hDlg)
{
	char strVoltage[MAX_VALUE] = { 0 };
	int nVoltageApply = 0;
	float fVolt = 0.0f;

	// Voltage EDITBOX Initialize
	HVS_Header_Read_String("HVS_HW", "HW_PowerPin1_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR0, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin2_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR1, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin3_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR2, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin4_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR3, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin5_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR4, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin6_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR5, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin7_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR6, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPin8_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_PWR7, strVoltage);

	HVS_Header_Read_String("HVS_HW", "HW_PowerPinIO_Volt", "0", strVoltage, MAX_VALUE);
	fVolt = (float)atof(strVoltage);
	sprintf_s(strVoltage, "%0.3f", fVolt);
	SetDlgItemText(hDlg, IDC_EDT_SVS_IOPWR, strVoltage);

	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR0), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR1), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR3), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR4), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR5), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR6), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR7), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_IOPWR), FALSE);

	// Voltage CHECKBOX Initialize
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin1_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR0, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR0), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin2_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR1, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR1), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin3_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR2, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR2), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin4_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR3, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR3), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin5_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR4, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR4), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin6_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR5, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR5), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin7_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR6, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR6), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin8_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR7, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR7), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPinIO_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_IOPWR, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_IOPWR), TRUE);
	}
	nVoltageApply = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin_Ext5V_On", 0);
	if (nVoltageApply != 0)
	{
		SendDlgItemMessage(hDlg, IDC_CHK_SVS_EXT5V, BM_SETCHECK, 1, 0);
		EnableWindow(GetDlgItem(hDlg, IDC_CHK_SVS_EXT5V), TRUE);
	}
}

int funcSensorVoltageSet(HWND hDlg, BOOL bOn)
{
	int		i, nCheckbox, nEditbox;
	char	strVoltage[MAX_VALUE] = { 0 };
	float	fVoltage;

	for (i = 0; i <= MAX_PWR_CHANNEL; i++)
	{
		switch (i)
		{
		case 0:
			nCheckbox = IDC_CHK_SVS_PWR0;
			nEditbox = IDC_EDT_SVS_PWR0;
			break;
		case 1:
			nCheckbox = IDC_CHK_SVS_PWR1;
			nEditbox = IDC_EDT_SVS_PWR1;
			break;
		case 2:
			nCheckbox = IDC_CHK_SVS_PWR2;
			nEditbox = IDC_EDT_SVS_PWR2;
			break;
		case 3:
			nCheckbox = IDC_CHK_SVS_PWR3;
			nEditbox = IDC_EDT_SVS_PWR3;
			break;
		case 4:
			nCheckbox = IDC_CHK_SVS_PWR4;
			nEditbox = IDC_EDT_SVS_PWR4;
			break;
		case 5:
			nCheckbox = IDC_CHK_SVS_PWR5;
			nEditbox = IDC_EDT_SVS_PWR5;
			break;
		case 6:
			nCheckbox = IDC_CHK_SVS_PWR6;
			nEditbox = IDC_EDT_SVS_PWR6;
			break;
		case 7:
			nCheckbox = IDC_CHK_SVS_PWR7;
			nEditbox = IDC_EDT_SVS_PWR7;
			break;
		case 8:
			nCheckbox = IDC_CHK_SVS_IOPWR;
			nEditbox = IDC_EDT_SVS_IOPWR;
			break;
		}

		if (bOn && BST_CHECKED == SendDlgItemMessage(hDlg, nCheckbox, BM_GETCHECK, 0, 0))
		{
			GetDlgItemText(hDlg, nEditbox, strVoltage, MAX_VALUE);
			fVoltage = (float)atof(strVoltage);
		}
		else
			fVoltage = 0;

		if (i == MAX_PWR_CHANNEL)
		{
			if (!CHT_IOlevel_Set(gnDeviceIndex, fVoltage))
				return -2;	// FAIL : I/O Power Apply
		}
		else
		{
			if (!CHT_Program_PowerSetM(gnDeviceIndex, i, fVoltage))
				return -1;	// FAIL : Channel Power Apply
		}

		if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_EXT5V, BM_GETCHECK, 0, 0))
			CHT_SEN_ExtPower(gnDeviceIndex, TRUE);
		else
			CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
	}

	return TRUE;
}

BOOL CALLBACK SensorVoltageSetDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	char strVoltage[MAX_VALUE] = { 0 };
	BOOL nResult;

	const double fADC_Ratio = 2244.8;	//전압 분배로 인해 입력값이 실제보다 낮게 들어감
	const int SLAVE_ADS1115_1 = 0x4A;
	const int SLAVE_ADS1115_2 = 0x4B;
	const int PLDO_SP_CNT = 6;

	double fVolt_ADC = 0.0f;
	short sADC = 0;
	WORD wConfig = 0x00;
	BYTE bSlave_PLDO[PLDO_SP_CNT] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35 };
	BYTE btData[2] = { 0, };

	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgSVSInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_BTN_SVS_PWR_SET:
			funcSensorVoltageSet(hDlg, TRUE);
			break;

		case IDC_BTN_SVS_PWR_OFF:
			funcSensorVoltageSet(hDlg, FALSE);
			break;

		case IDC_BTN_SVS_PWR_PLDO_READ:
			CHT_I2C_ALL_Reset(gnDeviceIndex);
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON_EX]", TRUE, 0);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSet [PLDO_PWR_ON_EX]");
				break;
			}

			// ADC Read
			for (int nSP_CH = 0; nSP_CH < PLDO_SP_CNT; nSP_CH++) {
				if (nSP_CH < 4) {
					if (nSP_CH == 0)        wConfig = 0xC383;
					else if (nSP_CH == 1)   wConfig = 0xD383;
					else if (nSP_CH == 2)   wConfig = 0xE383;
					else if (nSP_CH == 3)   wConfig = 0xF383;

					btData[0] = (wConfig >> 8) & 0xff;
					btData[1] = wConfig & 0xff;
					nResult = CHT_I2C_ExRPT_Write(gnDeviceIndex, SLAVE_ADS1115_1 << 1, 1, 0x01, 2, btData);

					btData[0] = 0x00;
					nResult = CHT_I2C_ExRPT_Write(gnDeviceIndex, SLAVE_ADS1115_1 << 1, 0, 0x00, 1, btData);
					Sleep(10);

					nResult = CHT_I2C_ExRPT_Read(gnDeviceIndex, SLAVE_ADS1115_1 << 1, 1, 0x00, 2, btData);
					sADC = (short)(((WORD)btData[0] << 8) | btData[1]);
					fVolt_ADC = sADC / fADC_Ratio;
				}
				else {
					if (nSP_CH == 4)		wConfig = 0xC383;
					else if (nSP_CH == 5)	wConfig = 0xD383;

					btData[0] = (wConfig >> 8) & 0xff;
					btData[1] = wConfig & 0xff;
					nResult = CHT_I2C_ExRPT_Write(gnDeviceIndex, SLAVE_ADS1115_2 << 1, 1, 0x01, 2, btData);

					btData[0] = 0x00;
					nResult = CHT_I2C_ExRPT_Write(gnDeviceIndex, SLAVE_ADS1115_2 << 1, 0, 0x00, 1, btData);
					Sleep(10);

					nResult = CHT_I2C_ExRPT_Read(gnDeviceIndex, SLAVE_ADS1115_2 << 1, 1, 0x00, 2, btData);
					sADC = (short)(((WORD)btData[0] << 8) | btData[1]);
					fVolt_ADC = sADC / fADC_Ratio;
				}

				ListOut("[PLDO] SP%d : %0.3f", nSP_CH, fVolt_ADC);
			}

			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_OFF_EX]", TRUE, 0);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSet [PLDO_PWR_OFF_EX]");
				break;
			}

			break;

		case IDC_CHK_SVS_PWR0:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR0, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR0), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR0), FALSE);
			break;

		case IDC_CHK_SVS_PWR1:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR1, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR1), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR1), FALSE);
			break;

		case IDC_CHK_SVS_PWR2:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR2, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR2), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR2), FALSE);
			break;

		case IDC_CHK_SVS_PWR3:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR3, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR3), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR3), FALSE);
			break;

		case IDC_CHK_SVS_PWR4:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR4, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR4), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR4), FALSE);
			break;

		case IDC_CHK_SVS_PWR5:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR5, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR5), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR5), FALSE);
			break;

		case IDC_CHK_SVS_PWR6:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR6, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR6), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR6), FALSE);
			break;

		case IDC_CHK_SVS_PWR7:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR7, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR7), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_PWR7), FALSE);
			break;

		case IDC_CHK_SVS_IOPWR:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_IOPWR, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_IOPWR), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, IDC_EDT_SVS_IOPWR), FALSE);
			break;

		case IDC_BTN_SVS_SAVE_SETTING:
			// Update Voltage Values to the current sensor setting
			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR0, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin1_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR1, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin2_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR2, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin3_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR3, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin4_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR4, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin5_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR5, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin6_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR6, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin7_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_PWR7, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPin8_Volt", strVoltage);

			GetDlgItemText(hDlg, IDC_EDT_SVS_IOPWR, strVoltage, MAX_VALUE);
			HVS_Header_Write_String("HVS_HW", "HW_PowerPinIO_Volt", strVoltage);

			// Update Voltage Apply to the current sensor setting
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR0, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin1_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin1_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR1, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin2_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin2_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR2, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin3_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin3_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR3, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin4_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin4_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR4, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin5_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin5_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR5, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin6_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin6_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR6, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin7_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin7_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_PWR7, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin8_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin8_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_IOPWR, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPinIO_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPinIO_On", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SVS_EXT5V, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin_Ext5V_On", 1);
			else
				HVS_Header_Write_Int("HVS_HW", "HW_PowerPin_Ext5V_On", 0);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}