#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgSensorMCLKSet.h"
#include	"main.h"

void funcDlgSMSInit(HWND hDlg)
{
	char strMCLK[MAX_VALUE] = { 0 };
	int nMCLKSet = 0;

	HVS_Header_Read_String("HVS_HW", "HW_PGMFREQ", "0", strMCLK, MAX_VALUE);
	SetDlgItemText(hDlg, IDC_EDT_SMS_MCLK_VAL, strMCLK);

	nMCLKSet = HVS_Header_Read_Int("HVS_HW", "HW_OSC_TYPE", 0);
	if (nMCLKSet != 0)
	{
		CheckRadioButton(hDlg, IDC_RDO_SMS_FIXED_OSC, IDC_RDO_SMS_PGM_OSC, IDC_RDO_SMS_PGM_OSC);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SMS_MCLK_VAL), TRUE);
	}
	else
	{
		CheckRadioButton(hDlg, IDC_RDO_SMS_FIXED_OSC, IDC_RDO_SMS_PGM_OSC, IDC_RDO_SMS_FIXED_OSC);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_SMS_MCLK_VAL), FALSE);
	}
}

BOOL funcMCLKSet(HWND hDlg, BOOL bOn)
{
	BOOL bResult, bCLKOff;
	char strMCLK[MAX_VALUE] = { 0 };
	float fMCLK;

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SMS_PGM_OSC, BM_GETCHECK, 0, 0))
	{
		if (bOn)
		{
			GetDlgItemText(hDlg, IDC_EDT_SMS_MCLK_VAL, strMCLK, MAX_VALUE);
			fMCLK = (float)atof(strMCLK);
			bCLKOff = FALSE;
		}
		else
		{
			fMCLK = 0;
			bCLKOff = TRUE;
		}

		bResult &= CHT_CLK_Set(gnDeviceIndex, 0.0f);
		bResult &= CHT_CLK_Select(gnDeviceIndex, 1);		// When nSelect is 1, PGMOSC?
		bResult &= CHT_CLK_Set(gnDeviceIndex, fMCLK);
	}

	return bResult;
}

BOOL CALLBACK SensorMCLKSetDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgSMSInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_RDO_SMS_PGM_OSC:
			EnableWindow(GetDlgItem(hDlg, IDC_EDT_SMS_MCLK_VAL), TRUE);
			break;

		case IDC_RDO_SMS_FIXED_OSC:
			EnableWindow(GetDlgItem(hDlg, IDC_EDT_SMS_MCLK_VAL), FALSE);
			break;

		case IDC_CHK_SMS_MCLK_START:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_SMS_MCLK_START, BM_GETCHECK, 0, 0))
				funcMCLKSet(hDlg, TRUE);
			else
				funcMCLKSet(hDlg, FALSE);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}