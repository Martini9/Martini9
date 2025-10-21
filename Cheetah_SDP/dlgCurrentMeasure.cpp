#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgCurrentMeasure.h"
#include	"dlgAgingTest.h"
#include	"main.h"

#define CURRENT_MODE_DYNAMIC		0
#define CURRENT_MODE_STANDBY		1

BOOL gbOldFunction = FALSE;
BOOL gbCurrentMeasure = FALSE;
HWND ghCurrentDlg;
int  gnADCSPS = 7;	//0~7

void funcUpdateUI_CM(HWND hDlg)
{
	int i;
	int nUiChkDyn[8] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
		IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };
	int nUiChkPwr[8] = { IDC_CHK_CM_PWR0, IDC_CHK_CM_PWR1, IDC_CHK_CM_PWR2, IDC_CHK_CM_PWR3,
		IDC_CHK_CM_PWR4, IDC_CHK_CM_PWR5, IDC_CHK_CM_PWR6, IDC_CHK_CM_PWR7 };
	int nUiSttAmp[8] = { IDC_STT_CM_A0, IDC_STT_CM_A1, IDC_STT_CM_A2, IDC_STT_CM_A3,
		IDC_STT_CM_A4, IDC_STT_CM_A5, IDC_STT_CM_A6, IDC_STT_CM_A7 };
	char	strMode[MAX_PATH] = { 0 };

	EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_DYNAMIC2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_STANDBY2), FALSE);
	for (i = 0; i < 8; i++)
	{
		if (BST_CHECKED == SendDlgItemMessage(hDlg, nUiChkPwr[i], BM_GETCHECK, 0, 0))
		{
			EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_DYNAMIC2), TRUE);
			EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_STANDBY2), TRUE);
			break;
		}
	}

	//if(BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_CM_MODE_STANDBY, BM_GETCHECK, 0, 0))
	{
		for (i = 0; i < 8; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(hDlg, nUiChkPwr[i], BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hDlg, nUiChkDyn[i]), TRUE);
			else
				EnableWindow(GetDlgItem(hDlg, nUiChkDyn[i]), FALSE);
		}
	}

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_CM_MODE_DYNAMIC, BM_GETCHECK, 0, 0))
	{
		for (i = 0; i < 8; i++)
		{
			wsprintf(strMode, "STD%d", i);
			SetDlgItemText(hDlg, nUiChkDyn[i], strMode);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				SetDlgItemText(hDlg, nUiSttAmp[i], "[uA]");
			else
				SetDlgItemText(hDlg, nUiSttAmp[i], "[mA]");
		}
	}
	else
	{
		for (i = 0; i < 8; i++)
		{
			wsprintf(strMode, "DYN%d", i);
			SetDlgItemText(hDlg, nUiChkDyn[i], strMode);
			if (BST_CHECKED == SendDlgItemMessage(hDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				SetDlgItemText(hDlg, nUiSttAmp[i], "[mA]");
			else
				SetDlgItemText(hDlg, nUiSttAmp[i], "[uA]");
		}
	}
}
void funcDlgCMInit(HWND hDlg)
{
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR0), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR1), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR2), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR3), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR4), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR5), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR6), FALSE);
	//EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN_PWR7), FALSE);

	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN0), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN1), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN3), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN4), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN5), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN6), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_CM_DYN7), FALSE);

	EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_DYNAMIC2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_CM_CURRENT_OFFSET_STANDBY2), FALSE);

	CheckRadioButton(hDlg, IDC_RDO_CM_MODE_DYNAMIC, IDC_RDO_CM_MODE_STANDBY, IDC_RDO_CM_MODE_DYNAMIC);

	char chADCSPS[MAX_PATH] = { 0 };
	int nADCSPSlist[8] = { 8,16,32,64,128,250,275,860 };

	for (int i = 0; i <= 7; i++)
	{
		wsprintf(chADCSPS, "%d : %d", i, nADCSPSlist[i]);
		SendDlgItemMessage(hDlg, IDC_CMB_CM_ADC_SPS, CB_ADDSTRING, 860, (LPARAM)(LPCTSTR)chADCSPS);
	}
	SendDlgItemMessage(hDlg, IDC_CMB_CM_ADC_SPS, CB_SETCURSEL, 7, 0L);
	SendMessage(GetDlgItem(hDlg, IDC_CHK_CM_SHUTDOWN_SCRIPT_RUN), BM_SETCHECK, BST_CHECKED, 0);
	SetDlgItemInt(hDlg, IDC_EDT_CM_START_DELAY, 100, FALSE);
	SetDlgItemInt(hDlg, IDC_EDT_CM_STEP_DELAY, 0, FALSE);
	SetDlgItemInt(hDlg, IDC_EDT_CM_DYNAMIC_COUNT, 3, FALSE);
	SetDlgItemInt(hDlg, IDC_EDT_CM_STANDBY_COUNT, 10, FALSE);

	funcUpdateUI_CM(hDlg);
}


BOOL funcSetOffset(int nMode)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bResult = FALSE;
	int i, nResult, nOffsetValue[MAX_PWR_CHANNEL] = { 0 };
	char strHvsHeader[MAX_HVS_HEADER] = { 0 };

	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
	if (gClsCheetahBdCnt.GetPLDOMode() == TRUE)
	{
		CHT_SEN_ExtPower(gnDeviceIndex, TRUE);

		nResult = gClsCheetahBdCnt.SeqPowerOnOff(TRUE);
		if (nResult == -1 || nResult == -2)
		{
			ListOut("Fail : Power Set");
			return FALSE;
		}

		nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, 0, strGetHeaderTxt);
		if (nResult == -1 || nResult == -4)
		{
			ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
			return FALSE;
		}
	}

	if (nMode == CURRENT_MODE_DYNAMIC)
	{
		ListOut("Dynamic Current Offset Measuring...");

		bResult = CHT_DynamicOffset(gnDeviceIndex, nOffsetValue,
			gClsCheetahBdCnt.GetVoltageVal(0),
			gClsCheetahBdCnt.GetVoltageVal(1),
			gClsCheetahBdCnt.GetVoltageVal(2),
			gClsCheetahBdCnt.GetVoltageVal(3),
			gClsCheetahBdCnt.GetVoltageVal(4),
			gClsCheetahBdCnt.GetVoltageVal(5),
			gClsCheetahBdCnt.GetVoltageVal(6),
			gClsCheetahBdCnt.GetVoltageVal(7),
			gClsCheetahBdCnt.GetVoltageVal(8), gClsCheetahBdCnt.GetPLDOMode()?FALSE:TRUE, gnADCSPS);

		wsprintf(strHvsHeader, "CURRENT_OFFSET_DYNAMIC");
	}
	else
	{
		ListOut("Standby Current Offset Measuring...");
		bResult = CHT_StandbyOffset(gnDeviceIndex, nOffsetValue,
			gClsCheetahBdCnt.GetVoltageVal(0),
			gClsCheetahBdCnt.GetVoltageVal(1),
			gClsCheetahBdCnt.GetVoltageVal(2),
			gClsCheetahBdCnt.GetVoltageVal(3),
			gClsCheetahBdCnt.GetVoltageVal(4),
			gClsCheetahBdCnt.GetVoltageVal(5),
			gClsCheetahBdCnt.GetVoltageVal(6),
			gClsCheetahBdCnt.GetVoltageVal(7),
			gClsCheetahBdCnt.GetVoltageVal(8), gClsCheetahBdCnt.GetPLDOMode()?FALSE:TRUE, gnADCSPS);

		wsprintf(strHvsHeader, "CURRENT_OFFSET_STANDBY");
	}

	if (gClsCheetahBdCnt.GetPLDOMode() == TRUE)
		gClsCheetahBdCnt.SeqSensorOff(0, strGetHeaderTxt);

	if (bResult)
	{
		for (i = 0; i < MAX_PWR_CHANNEL; i++)
			ListOut(" - Offset%d : %d", i + 1, nOffsetValue[i]);

		HVS_Header_Write_Int(strHvsHeader, "OffsetValue1", nOffsetValue[0]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue2", nOffsetValue[1]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue3", nOffsetValue[2]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue4", nOffsetValue[3]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue5", nOffsetValue[4]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue6", nOffsetValue[5]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue7", nOffsetValue[6]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue8", nOffsetValue[7]);

		return TRUE;
	}
	else
		return FALSE;
}

BOOL funcSetOffset_Ex(int nMode)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bResult = FALSE;
	int i, nResult, nOffsetValue[MAX_PWR_CHANNEL] = { 0 };
	char strHvsHeader[MAX_HVS_HEADER] = { 0 };
	char strOption[MAX_HVS_HEADER] = { 0 };

	int		nUiChkPwr[8] = { IDC_CHK_CM_PWR0, IDC_CHK_CM_PWR1, IDC_CHK_CM_PWR2, IDC_CHK_CM_PWR3,
							IDC_CHK_CM_PWR4, IDC_CHK_CM_PWR5, IDC_CHK_CM_PWR6, IDC_CHK_CM_PWR7 };
	int		nUiChkDyn[8] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
							IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };
	BOOL	bCurrentMode[MAX_PWR_CHANNEL] = { FALSE };
	BOOL	bSetOffset[MAX_PWR_CHANNEL] = { FALSE };
	float	fChVoltage[MAX_PWR_CHANNEL + 1] = { 0 };

	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);

	for (i = 0; i < MAX_PWR_CHANNEL; i++)
	{
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkPwr[i], BM_GETCHECK, 0, 0))
			bSetOffset[i] = TRUE;
		fChVoltage[i] = gClsCheetahBdCnt.GetVoltageVal(i);

		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
			bCurrentMode[i] = TRUE;
	}

	fChVoltage[MAX_PWR_CHANNEL] = gClsCheetahBdCnt.GetVoltageVal(MAX_PWR_CHANNEL);

	if (gClsCheetahBdCnt.GetPLDOMode() == TRUE)
	{
		CHT_SEN_ExtPower(gnDeviceIndex, TRUE);

		for (i = 0; i <= MAX_PWR_CHANNEL; i++)
		{
			if (i != MAX_PWR_CHANNEL)
			{
				if (bSetOffset[i] == TRUE)
					CHT_Program_PowerSetM(gnDeviceIndex, i, fChVoltage[i]);
				else
					CHT_Program_PowerSetM(gnDeviceIndex, i, 0.0f);
			}
			else
			{
				if (!CHT_IOlevel_Set(gnDeviceIndex, fChVoltage[i]))
				{
					ListOut("Fail : I/O Power Apply");
					return -1;
				}
			}
		}

		nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, 0, strGetHeaderTxt);
		if (nResult == -1 || nResult == -4)
		{
			ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
			return FALSE;
		}
	}

	if (nMode == CURRENT_MODE_DYNAMIC)
	{
		ListOut("Dynamic Current Offset Measuring...");
		bResult = CHT_DynamicOffset_Ex(gnDeviceIndex, nOffsetValue, bSetOffset, fChVoltage, gClsCheetahBdCnt.GetVoltageVal(8), gClsCheetahBdCnt.GetPLDOMode()?FALSE:TRUE, gnADCSPS);
		wsprintf(strHvsHeader, "CURRENT_OFFSET_DYNAMIC");
	}
	else
	{
		ListOut("Standby Current Offset Measuring...");
		bResult = CHT_StandbyOffset_Ex(gnDeviceIndex, bCurrentMode, nOffsetValue, bSetOffset, fChVoltage, gClsCheetahBdCnt.GetVoltageVal(8), gClsCheetahBdCnt.GetPLDOMode()?FALSE:TRUE, gnADCSPS);
		wsprintf(strHvsHeader, "CURRENT_OFFSET_STANDBY");
	}

	if (gClsCheetahBdCnt.GetPLDOMode() == TRUE)
		gClsCheetahBdCnt.SeqSensorOff(0, strGetHeaderTxt);

	if (bResult)
	{
		for(i=0; i<MAX_PWR_CHANNEL; i++)
			ListOut(" - Offset%d : %d", i+1, nOffsetValue[i]);

		HVS_Header_Write_Int(strHvsHeader, "OffsetValue1", nOffsetValue[0]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue2", nOffsetValue[1]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue3", nOffsetValue[2]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue4", nOffsetValue[3]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue5", nOffsetValue[4]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue6", nOffsetValue[5]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue7", nOffsetValue[6]);
		HVS_Header_Write_Int(strHvsHeader, "OffsetValue8", nOffsetValue[7]);

		return TRUE;
	}
	else
		return FALSE;
}

BOOL CALLBACK CurrentMeasureDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	switch (msg)
	{
	case WM_INITDIALOG:
		ghCurrentDlg = hDlg;
		gnADCSPS = 7;
		funcDlgCMInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_RDO_CM_MODE_DYNAMIC:
		case IDC_RDO_CM_MODE_STANDBY:
		case IDC_CHK_CM_PWR0:
		case IDC_CHK_CM_PWR1:
		case IDC_CHK_CM_PWR2:
		case IDC_CHK_CM_PWR3:
		case IDC_CHK_CM_PWR4:
		case IDC_CHK_CM_PWR5:
		case IDC_CHK_CM_PWR6:
		case IDC_CHK_CM_PWR7:
		case IDC_CHK_CM_DYN0:
		case IDC_CHK_CM_DYN1:
		case IDC_CHK_CM_DYN2:
		case IDC_CHK_CM_DYN3:
		case IDC_CHK_CM_DYN4:
		case IDC_CHK_CM_DYN5:
		case IDC_CHK_CM_DYN6:
		case IDC_CHK_CM_DYN7:
			funcUpdateUI_CM(hDlg);
			break;

		case IDC_BTN_CM_CURRENT_OFFSET_DYNAMIC:
			funcSetOffset(CURRENT_MODE_DYNAMIC);
			break;
		case IDC_BTN_CM_CURRENT_OFFSET_STANDBY:
			funcSetOffset(CURRENT_MODE_STANDBY);
			break;

		case IDC_BTN_CM_CURRENT_OFFSET_DYNAMIC2:
			funcSetOffset_Ex(CURRENT_MODE_DYNAMIC);
			break;
		case IDC_BTN_CM_CURRENT_OFFSET_STANDBY2:
			funcSetOffset_Ex(CURRENT_MODE_STANDBY);
			break;

		case IDC_CHK_CM_CURRENT_M_START:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_CM_CURRENT_M_START, BM_GETCHECK, 0, 0))
			{
				gbCurrentMeasure = TRUE;
				CreateThread(NULL, 0, ThreadCurrentSeq, 0, 0, 0);
			}
			else
				gbCurrentMeasure = FALSE;
			break;

		case IDC_CHK_CM_CURRENT_M_START_AVERAGE:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_CM_CURRENT_M_START_AVERAGE, BM_GETCHECK, 0, 0))
			{
				gbCurrentMeasure = TRUE;
				CreateThread(NULL, 0, ThreadCurrentAvgSeq, 0, 0, 0);
			}
			else
				gbCurrentMeasure = FALSE;
			break;

		case IDC_CHK_CM_USE_OLD_FUNCTION:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_CM_USE_OLD_FUNCTION, BM_GETCHECK, 0, 0))
				gbOldFunction = TRUE;
			else
				gbOldFunction = FALSE;
			break;


		case IDC_CMB_CM_ADC_SPS:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				gnADCSPS = (int)SendDlgItemMessage(hDlg, IDC_CMB_CM_ADC_SPS, CB_GETCURSEL, 0, 0L);
			}
			break;
		}
		break;

	case WM_CLOSE:
		gbCurrentMeasure = FALSE;
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

BOOL funcGetCurrentMeasuredValue(int nPwrCh, float* pfCurrent, int nStartDelay)
{
	int nUiChkDyn[8] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
						IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };

	BOOL bResult = FALSE;
	int	nOffset = 0;
	char strHvsSection[MAX_HVS_HEADER] = {0};
	int nDynamicCnt;
	int nStandbyCnt;
	//int nStartDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_START_DELAY, FALSE, FALSE);;
	int nStepDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STEP_DELAY, FALSE, FALSE);;

	wsprintf(strHvsSection, "OffsetValue%d", nPwrCh+1);
	if(BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_RDO_CM_MODE_DYNAMIC, BM_GETCHECK, 0, 0))
	{
		nDynamicCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_DYNAMIC_COUNT, FALSE, FALSE);
		nStandbyCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STANDBY_COUNT, FALSE, FALSE);

		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[nPwrCh], BM_GETCHECK, 0, 0))
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_STANDBY", strHvsSection, 0);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				if(gbOldFunction == TRUE)
					bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
				else
				bResult = CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Standby [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else {
				if (gbOldFunction == TRUE)
					bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
			else
				bResult = CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
			}
		}
		else
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_DYNAMIC", strHvsSection, 0);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				if (gbOldFunction == TRUE)
					bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
				else
				bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);

				ListOut("Dynamic [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else {
				if (gbOldFunction == TRUE)
					bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
			else
				bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
		}
	}
	}
	else
	{
		nDynamicCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_DYNAMIC_COUNT, FALSE, FALSE);
		nStandbyCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STANDBY_COUNT, FALSE, FALSE);

		if(BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[nPwrCh], BM_GETCHECK, 0, 0))
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_DYNAMIC", strHvsSection, 0);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				if (gbOldFunction == TRUE)
					bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
				else
				bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Dynamic [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else {
				if (gbOldFunction == TRUE)
					bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
			else
				bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
		}
		}
		else
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_STANDBY", strHvsSection, 0);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				if (gbOldFunction == TRUE)
					bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
				else
				bResult = CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Standby [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else {
				if (gbOldFunction == TRUE)
					bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
			else
				bResult =  CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
		}
	}
	}

	return bResult;
}

BOOL funcGetCurrentMeasuredValue2(int nPwrCh, float* pfCurrent, float* pfCurrentBuffer, int nStartDelay)
{
	int nUiChkDyn[8] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
		IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };

	BOOL bResult = FALSE;
	int	nOffset = 0;
	char strHvsSection[MAX_HVS_HEADER] = { 0 };
	int nDynamicCnt;
	int nStandbyCnt;
	//int nStartDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_START_DELAY, FALSE, FALSE);;
	int nStepDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STEP_DELAY, FALSE, FALSE);;

	//LARGE_INTEGER start, end, Freq;
	//double gap;
	//QueryPerformanceFrequency(&Freq);

	wsprintf(strHvsSection, "OffsetValue%d", nPwrCh + 1);
	if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_RDO_CM_MODE_DYNAMIC, BM_GETCHECK, 0, 0))
	{
		nDynamicCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_DYNAMIC_COUNT, FALSE, FALSE);
		nStandbyCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STANDBY_COUNT, FALSE, FALSE);

		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[nPwrCh], BM_GETCHECK, 0, 0))
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_STANDBY", strHvsSection, 0);
			if (gbOldFunction == TRUE)
				bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
			else
				bResult = CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				//QueryPerformanceCounter(&start);
				bResult = CHT_StandbyMeasure2(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
				//QueryPerformanceCounter(&end);
				//gap = (((double)(end.QuadPart - start.QuadPart)) / ((double)Freq.QuadPart)) * 1000;
				//ListOut("%.3f", gap);
				ListOut("Standby [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else
				bResult = CHT_StandbyMeasure2(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);

		}
		else
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_DYNAMIC", strHvsSection, 0);

			if (gbOldFunction == TRUE)
				bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
			else
				bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				bResult = CHT_DynamicMeasure2(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Dynamic [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else
				bResult = CHT_DynamicMeasure2(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
		}
	}
	else
	{
		nDynamicCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_DYNAMIC_COUNT, FALSE, FALSE);
		nStandbyCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STANDBY_COUNT, FALSE, FALSE);

		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[nPwrCh], BM_GETCHECK, 0, 0))
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_DYNAMIC", strHvsSection, 0);

			if (gbOldFunction == TRUE)
				bResult = CHT_DynamicMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent);
			else
			bResult = CHT_DynamicMeasure(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				bResult = CHT_DynamicMeasure2(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Dynamic [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else
				bResult = CHT_DynamicMeasure2(gnDeviceIndex, nPwrCh, nOffset, nDynamicCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
		}
		else
		{
			nOffset = HVS_Header_Read_Int("CURRENT_OFFSET_STANDBY", strHvsSection, 0);

			if (gbOldFunction == TRUE)
				bResult = CHT_StandbyMeasure_Old(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent);
			else
			bResult = CHT_StandbyMeasure(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrent, gnADCSPS, nStartDelay, nStepDelay);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.GetTactTime(TRUE);
				bResult = CHT_StandbyMeasure2(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
				ListOut("Standby [%d] : %.3f ms", nPwrCh, gClsCheetahBdCnt.GetTactTime(FALSE));
			}
			else
				bResult = CHT_StandbyMeasure2(gnDeviceIndex, nPwrCh, nOffset, nStandbyCnt, pfCurrentBuffer, gnADCSPS, nStartDelay, nStepDelay);
		}
	}

	return bResult;
}

void	funcSaveCurrentMeasureData(SYSTEMTIME sysTime_csv, int* pnCurrModeEx, float* pfCurrentValue)
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	long	lFileLength = 0;
	int		i, nErrorCnt;
	SYSTEMTIME		sysTime;
	BOOL	isDynamicCurrMeas = TRUE;

	for (i = 0; i < MAX_PWR_CHANNEL; i++) {
		if (pnCurrModeEx[i] == STANDBY_MODE) {
			isDynamicCurrMeas = FALSE;
			break;
		}
	}

	sprintf_s(strFilePath, "%s\\Bin", gRootDir);
	CreateDirectory(strFilePath, NULL);

	sprintf_s(strFilePath, "%s\\Bin\\CurrentMeasure_%04d%02d%02d_%02d%02d%02d.csv", gRootDir, sysTime_csv.wYear, sysTime_csv.wMonth, sysTime_csv.wDay, sysTime_csv.wHour, sysTime_csv.wMinute, sysTime_csv.wSecond);

	GetLocalTime(&sysTime);
	if (!fopen_s(&fpLogFile, strFilePath, "a+")) {

		fseek(fpLogFile, 0, SEEK_END);
		lFileLength = ftell(fpLogFile);

		if (lFileLength < 3)
		{
			fprintf_s(fpLogFile, "Current Mode,");
			for (i = 0; i < MAX_PWR_CHANNEL; i++) {
				if (pnCurrModeEx[i] == DYNAMIC_MODE)
					fprintf_s(fpLogFile, "Dynamic,");
				else
					fprintf_s(fpLogFile, "Standby,");
			}
			fprintf_s(fpLogFile, "\n");
			fprintf_s(fpLogFile, "Time,CH1,CH2,CH3,CH4,CH5,CH6,CH7,CH8,\n");
		}
		fprintf_s(fpLogFile, "[%02d.%02d.%02d_%02d:%02d:%02d],", sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

		for (i = 0; i < MAX_PWR_CHANNEL; i++) {
			fprintf_s(fpLogFile, "%.3f,", pfCurrentValue[i]);
		}
		fprintf_s(fpLogFile, "\n");

		fclose(fpLogFile);
	}
}

void	funcSaveCurrentMeasureData2(SYSTEMTIME sysTime_csv, int* pnCurrModeEx, float** pfCurrentValueBuffer)
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	long	lFileLength = 0;
	int		i, nErrorCnt;
	SYSTEMTIME		sysTime;

	int nDynamicCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_DYNAMIC_COUNT, FALSE, FALSE);
	int nStandbyCnt = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_STANDBY_COUNT, FALSE, FALSE);
	int nMaxCnt = nDynamicCnt > nStandbyCnt ? nDynamicCnt : nStandbyCnt;

	sprintf_s(strFilePath, "%s\\Bin", gRootDir);
	CreateDirectory(strFilePath, NULL);

	sprintf_s(strFilePath, "%s\\Bin\\CurrentMeasure_Buffer_%04d%02d%02d_%02d%02d%02d.csv", gRootDir, sysTime_csv.wYear, sysTime_csv.wMonth, sysTime_csv.wDay, sysTime_csv.wHour, sysTime_csv.wMinute, sysTime_csv.wSecond);

	GetLocalTime(&sysTime);

	if (!fopen_s(&fpLogFile, strFilePath, "a+")) {

		fseek(fpLogFile, 0, SEEK_END);
		lFileLength = ftell(fpLogFile);

		if (lFileLength < 3)
		{
			fprintf_s(fpLogFile, "Current Mode,");
			for (i = 0; i < MAX_PWR_CHANNEL; i++) {
				if (pnCurrModeEx[i] == DYNAMIC_MODE)
					fprintf_s(fpLogFile, "Dynamic,");
				else
					fprintf_s(fpLogFile, "Standby,");
			}
			fprintf_s(fpLogFile, "\n");
			fprintf_s(fpLogFile, "Time,CH1,CH2,CH3,CH4,CH5,CH6,CH7,CH8,\n");
		}

		fprintf_s(fpLogFile, "[%02d.%02d.%02d_%02d:%02d:%02d],", sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);
		for (int j = 0; j < nMaxCnt; j++) {
			if (j != 0)
				fprintf_s(fpLogFile, ",");

			for (i = 0; i < MAX_PWR_CHANNEL; i++)
				fprintf_s(fpLogFile, "%.3f,", pfCurrentValueBuffer[i][j]);
			fprintf_s(fpLogFile, "\n");
		}
		fprintf_s(fpLogFile, "\n");
		fclose(fpLogFile);
	}
}



DWORD WINAPI ThreadCurrentSeq(LPVOID Temp)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bRetVal = TRUE;
	float	fCurrentValue[MAX_PWR_CHANNEL] = { 0 };
	char	strCurrent[MAX_VALUE] = { 0 };
	int		i, nCurrentMode = 0;
	int		nPLAY_MODE_bak;
	int		nCurrentModeEx[8] = { DYNAMIC_MODE };
	int		nCheckbox[MAX_PWR_CHANNEL] = { IDC_CHK_CM_PWR0, IDC_CHK_CM_PWR1, IDC_CHK_CM_PWR2, IDC_CHK_CM_PWR3,
											IDC_CHK_CM_PWR4, IDC_CHK_CM_PWR5, IDC_CHK_CM_PWR6, IDC_CHK_CM_PWR7 };
	int		nEditBox[MAX_PWR_CHANNEL] = { IDC_EDT_CM_PWR0, IDC_EDT_CM_PWR1, IDC_EDT_CM_PWR2, IDC_EDT_CM_PWR3,
											IDC_EDT_CM_PWR4, IDC_EDT_CM_PWR5, IDC_EDT_CM_PWR6, IDC_EDT_CM_PWR7 };
	int		nUiChkDyn[MAX_PWR_CHANNEL] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
											IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };

	BOOL	bSetOffset[MAX_PWR_CHANNEL] = { FALSE };
	float	fChVoltage[MAX_PWR_CHANNEL + 1] = { 0 };

	float** pfCurrentValueBuffer;

	int		nStartDelay;
	SYSTEMTIME		sysTime;

	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
	if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_RDO_CM_MODE_DYNAMIC, BM_GETCHECK, 0, 0))
	{
		nCurrentMode = CURRENT_MODE_DYNAMIC;
		nPLAY_MODE_bak = gnPlayMode;
		if (gnPlayMode == PLAYMODE_PLAY)	gnPlayMode = PLAYMODE_SKIP;

		for (i = 0; i < 8; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				nCurrentModeEx[i] = STANDBY_MODE;
			else
				nCurrentModeEx[i] = DYNAMIC_MODE;
		}
	}
	else
	{
		for (i = 0; i < 8; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				nCurrentModeEx[i] = DYNAMIC_MODE;
			else
				nCurrentModeEx[i] = STANDBY_MODE;
		}
		nCurrentMode = CURRENT_MODE_STANDBY;
	}

	if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP || gnPlayMode == PLAYMODE_AGING_TEST)
	{
		ListOut("PowerON Skip");
	}
	else
	{
		for (i = 0; i < MAX_PWR_CHANNEL; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nCheckbox[i], BM_GETCHECK, 0, 0))
				bSetOffset[i] = TRUE;
			fChVoltage[i] = gClsCheetahBdCnt.GetVoltageVal(i);
		}

		fChVoltage[MAX_PWR_CHANNEL] = gClsCheetahBdCnt.GetVoltageVal(MAX_PWR_CHANNEL);

		CHT_SEN_ExtPower(gnDeviceIndex, TRUE);

		for (i = 0; i <= MAX_PWR_CHANNEL; i++)
		{
			if (i != MAX_PWR_CHANNEL)
			{
				if (bSetOffset[i] == TRUE)
					CHT_Program_PowerSetM(gnDeviceIndex, i, fChVoltage[i]);
				else
					CHT_Program_PowerSetM(gnDeviceIndex, i, 0.0f);
			}
			else
			{
				if (!CHT_IOlevel_Set(gnDeviceIndex, fChVoltage[i]))
				{
					ListOut("Fail : I/O Power Apply");
					return -1;
				}
			}
		}

		if (gClsCheetahBdCnt.GetPLDOMode())
		{
			int nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, 0, strGetHeaderTxt);
			if (nResult == -1 || nResult == -4)
			{
				ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
				return FALSE;
			}
		}

		bRetVal = gClsCheetahBdCnt.SeqMCLKSet(gClsCheetahBdCnt.GetMCLKVal());
		if (bRetVal != TRUE)
		{
			ListOut("MCLK FAIL!!!");
			return FALSE;
		}
		else
			ListOut("MCLK PASS");

		bRetVal = gClsCheetahBdCnt.SeqEnbResetSet();
		if (bRetVal != TRUE)
		{
			ListOut("RESET/ENB FAIL!!!");
			return FALSE;
		}
		else
			ListOut("RESET/ENB PASS");

		//gClsCheetahBdCnt.SeqRegisterSet("[STANDBY_SET]", TRUE);
	}
	if (nCurrentMode == CURRENT_MODE_STANDBY)
	{
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_SHUTDOWN_SCRIPT_RUN, BM_GETCHECK, 0, 0))
			gClsCheetahBdCnt.SeqRegisterSet("[STANDBY_SET]", TRUE, 0, strGetHeaderTxt);
		else
			ListOut("[STANDBY_SET] DISABLE");
	}

	// float buffer init
	pfCurrentValueBuffer = (float**)malloc(sizeof(float*) * MAX_PWR_CHANNEL);
	for (int i = 0; i < MAX_PWR_CHANNEL; i++)
	{
		//memset(fCurrentValueBuffer[i], 0, sizeof(float)*500);
		//pfCurrentValueBuffer[i] = fCurrentValueBuffer[i];
		pfCurrentValueBuffer[i] = (float*)malloc(sizeof(float) * 500);

		for (int j = 0; j < 500; j++)
			pfCurrentValueBuffer[i][j] = 0.0;
	}

	if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
		gClsCheetahBdCnt.GetTactTime(TRUE);

	nStartDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_START_DELAY, FALSE, FALSE);

	GetLocalTime(&sysTime);

	if (gbOldFunction == TRUE)
		bRetVal = CHT_CurrentMeasure_Start_Ex_Old(gnDeviceIndex, nCurrentModeEx);
	else
		bRetVal = CHT_CurrentMeasure_Start_Ex(gnDeviceIndex, nCurrentModeEx);

	if (bRetVal == TRUE)
	{
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			gClsCheetahBdCnt.GetTactTime(TRUE);

		if (gbOldFunction == TRUE)
			bRetVal = CHT_CurrentMeasure_Start_Ex_Old(gnDeviceIndex, nCurrentModeEx);
		else
			bRetVal = CHT_CurrentMeasure_Start_Ex(gnDeviceIndex, nCurrentModeEx);

		if (bRetVal == TRUE)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
				ListOut("Current Measure_2 Start : %.3f ms", gClsCheetahBdCnt.GetTactTime(FALSE));
			else
				ListOut("Current Measuring...");

			while (gbCurrentMeasure)
			{
				for (i = 0; i < MAX_PWR_CHANNEL; i++)
				{
					if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nCheckbox[i], BM_GETCHECK, 0, 0))
					{
						if (!funcGetCurrentMeasuredValue2(i, &fCurrentValue[i], &pfCurrentValueBuffer[i][0], nStartDelay))
						{
							fCurrentValue[i] = 0;
							memset(pfCurrentValueBuffer[i], 0, sizeof(float) * 500);
						}

						sprintf_s(strCurrent, "%.3f", fCurrentValue[i]);
						SetDlgItemText(ghCurrentDlg, nEditBox[i], strCurrent);
					}
				}
				//funcSaveCurrentMeasureData(nCurrentModeEx, fCurrentValue);
				funcSaveCurrentMeasureData2(sysTime, nCurrentModeEx, pfCurrentValueBuffer);
			}
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
				gClsCheetahBdCnt.GetTactTime(TRUE);
			CHT_CurrentMeasure_End(gnDeviceIndex);
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
				ListOut("Current Measure_2 End : %.3f ms", gClsCheetahBdCnt.GetTactTime(FALSE));
			else
				ListOut("Current Measuring End");
		}
	}

	// delete
	for (int i = 0; i < MAX_PWR_CHANNEL; i++)
		free(pfCurrentValueBuffer[i]);
	free(pfCurrentValueBuffer);

	if (nCurrentMode == CURRENT_MODE_DYNAMIC)
		gnPlayMode = nPLAY_MODE_bak;

	if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP || gnPlayMode == PLAYMODE_AGING_TEST)
	{
		if (nCurrentMode == CURRENT_MODE_STANDBY)
			SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
		else
			ListOut("PowerOFF Skip");
	}
	else
	{
		SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
	}

	return TRUE;
}

DWORD WINAPI ThreadCurrentAvgSeq(LPVOID Temp)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bRetVal = TRUE;
	float	fCurrentValue[MAX_PWR_CHANNEL] = { 0 };
	char	strCurrent[MAX_VALUE] = { 0 };
	int		i, nCurrentMode = 0;
	int		nPLAY_MODE_bak;
	int		nCurrentModeEx[8] = { DYNAMIC_MODE };
	int		nCheckbox[MAX_PWR_CHANNEL] = { IDC_CHK_CM_PWR0, IDC_CHK_CM_PWR1, IDC_CHK_CM_PWR2, IDC_CHK_CM_PWR3,
											IDC_CHK_CM_PWR4, IDC_CHK_CM_PWR5, IDC_CHK_CM_PWR6, IDC_CHK_CM_PWR7 };
	int		nEditBox[MAX_PWR_CHANNEL] = { IDC_EDT_CM_PWR0, IDC_EDT_CM_PWR1, IDC_EDT_CM_PWR2, IDC_EDT_CM_PWR3,
											IDC_EDT_CM_PWR4, IDC_EDT_CM_PWR5, IDC_EDT_CM_PWR6, IDC_EDT_CM_PWR7 };
	int		nUiChkDyn[MAX_PWR_CHANNEL] = { IDC_CHK_CM_DYN0, IDC_CHK_CM_DYN1, IDC_CHK_CM_DYN2, IDC_CHK_CM_DYN3,
											IDC_CHK_CM_DYN4, IDC_CHK_CM_DYN5, IDC_CHK_CM_DYN6, IDC_CHK_CM_DYN7 };

	BOOL	bSetOffset[MAX_PWR_CHANNEL] = { FALSE };
	float	fChVoltage[MAX_PWR_CHANNEL + 1] = { 0 };

	int		nStartDelay;
	SYSTEMTIME		sysTime;

	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
	if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_RDO_CM_MODE_DYNAMIC, BM_GETCHECK, 0, 0))
	{
		nCurrentMode = CURRENT_MODE_DYNAMIC;
		nPLAY_MODE_bak = gnPlayMode;
		if (gnPlayMode == PLAYMODE_PLAY)	gnPlayMode = PLAYMODE_SKIP;

		for (i = 0; i < 8; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				nCurrentModeEx[i] = STANDBY_MODE;
			else
				nCurrentModeEx[i] = DYNAMIC_MODE;
		}
	}
	else
	{
		for (i = 0; i < 8; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nUiChkDyn[i], BM_GETCHECK, 0, 0))
				nCurrentModeEx[i] = DYNAMIC_MODE;
			else
				nCurrentModeEx[i] = STANDBY_MODE;
		}
		nCurrentMode = CURRENT_MODE_STANDBY;
	}

	if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP || gnPlayMode == PLAYMODE_AGING_TEST)
	{
		ListOut("PowerON Skip");
	}
	else
	{
		for (i = 0; i < MAX_PWR_CHANNEL; i++)
		{
			if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nCheckbox[i], BM_GETCHECK, 0, 0))
				bSetOffset[i] = TRUE;
			fChVoltage[i] = gClsCheetahBdCnt.GetVoltageVal(i);
		}

		fChVoltage[MAX_PWR_CHANNEL] = gClsCheetahBdCnt.GetVoltageVal(MAX_PWR_CHANNEL);

		CHT_SEN_ExtPower(gnDeviceIndex, TRUE);

		for (i = 0; i <= MAX_PWR_CHANNEL; i++)
		{
			if (i != MAX_PWR_CHANNEL)
			{
				if (bSetOffset[i] == TRUE)
					CHT_Program_PowerSetM(gnDeviceIndex, i, fChVoltage[i]);
				else
					CHT_Program_PowerSetM(gnDeviceIndex, i, 0.0f);
			}
			else
			{
				if (!CHT_IOlevel_Set(gnDeviceIndex, fChVoltage[i]))
				{
					ListOut("Fail : I/O Power Apply");
					return -1;
				}
			}
		}

		if (gClsCheetahBdCnt.GetPLDOMode())
		{
			int nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, 0, strGetHeaderTxt);
			if (nResult == -1 || nResult == -4)
			{
				ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
				return FALSE;
			}
		}

		bRetVal = gClsCheetahBdCnt.SeqMCLKSet(gClsCheetahBdCnt.GetMCLKVal());
		if (bRetVal != TRUE)
		{
			ListOut("MCLK FAIL!!!");
			return FALSE;
		}
		else
			ListOut("MCLK PASS");

		bRetVal = gClsCheetahBdCnt.SeqEnbResetSet();
		if (bRetVal != TRUE)
		{
			ListOut("RESET/ENB FAIL!!!");
			return FALSE;
		}
		else
			ListOut("RESET/ENB PASS");

		//gClsCheetahBdCnt.SeqRegisterSet("[STANDBY_SET]", TRUE);
	}
	if (nCurrentMode == CURRENT_MODE_STANDBY)
	{
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_SHUTDOWN_SCRIPT_RUN, BM_GETCHECK, 0, 0))
			gClsCheetahBdCnt.SeqRegisterSet("[STANDBY_SET]", TRUE, 0, strGetHeaderTxt);
		else
			ListOut("[STANDBY_SET] DISABLE");
	}


	if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
		gClsCheetahBdCnt.GetTactTime(TRUE);

	nStartDelay = GetDlgItemInt(ghCurrentDlg, IDC_EDT_CM_START_DELAY, FALSE, FALSE);

	GetLocalTime(&sysTime);

	if (gbOldFunction == TRUE)
		bRetVal = CHT_CurrentMeasure_Start_Ex_Old(gnDeviceIndex, nCurrentModeEx);
	else
		bRetVal = CHT_CurrentMeasure_Start_Ex(gnDeviceIndex, nCurrentModeEx);

	if(bRetVal == TRUE)
	{
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			ListOut("Current Measure_1 Start : %.3f ms", gClsCheetahBdCnt.GetTactTime(FALSE));
		else
			ListOut("Current Measuring...");

		while (gbCurrentMeasure)
		{
			for (i = 0; i < MAX_PWR_CHANNEL; i++)
			{
				if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, nCheckbox[i], BM_GETCHECK, 0, 0))
				{
					if (!funcGetCurrentMeasuredValue(i, &fCurrentValue[i], nStartDelay))
						fCurrentValue[i] = 0;

					sprintf_s(strCurrent, "%.3f", fCurrentValue[i]);
					SetDlgItemText(ghCurrentDlg, nEditBox[i], strCurrent);
				}
			}
			funcSaveCurrentMeasureData(sysTime, nCurrentModeEx, fCurrentValue);
		}

		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			gClsCheetahBdCnt.GetTactTime(TRUE);
		CHT_CurrentMeasure_End(gnDeviceIndex);
		if (BST_CHECKED == SendDlgItemMessage(ghCurrentDlg, IDC_CHK_CM_TACTTIME, BM_GETCHECK, 0, 0))
			ListOut("Current Measure_1 End %.3f ms", gClsCheetahBdCnt.GetTactTime(FALSE));
		else
			ListOut("Current Measuring End");
	}

	if (nCurrentMode == CURRENT_MODE_DYNAMIC)
		gnPlayMode = nPLAY_MODE_bak;

	if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP || gnPlayMode == PLAYMODE_AGING_TEST)
	{
		if (nCurrentMode == CURRENT_MODE_STANDBY)
			SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
		else
			ListOut("PowerOFF Skip");
	}
	else
	{
		SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
	}

	return TRUE;
}