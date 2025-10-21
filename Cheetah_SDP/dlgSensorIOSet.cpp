#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgSensorIOSet.h"
#include	"main.h"

void funcDlgSISInit(HWND hDlg)
{
	int nSensorIO = 0;

	nSensorIO = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_RESET", 0);
	if (nSensorIO != 0)
		CheckRadioButton(hDlg, IDC_RDO_SI_RESET_HIGH, IDC_RDO_SI_RESET_LOW, IDC_RDO_SI_RESET_HIGH);
	else
		CheckRadioButton(hDlg, IDC_RDO_SI_RESET_HIGH, IDC_RDO_SI_RESET_LOW, IDC_RDO_SI_RESET_LOW);

	nSensorIO = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_ENB", 0);
	if (nSensorIO != 0)
		CheckRadioButton(hDlg, IDC_RDO_SI_ENB_HIGH, IDC_RDO_SI_ENB_LOW, IDC_RDO_SI_ENB_HIGH);
	else
		CheckRadioButton(hDlg, IDC_RDO_SI_ENB_HIGH, IDC_RDO_SI_ENB_LOW, IDC_RDO_SI_ENB_LOW);

	nSensorIO = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_OUT_MODE", 0);
	switch (nSensorIO)
	{
	case 1:	// YCbYCr / BGGR
		CheckRadioButton(hDlg, IDC_RDO_SI_IMAGE_FORMAT1, IDC_RDO_SI_IMAGE_FORMAT4, IDC_RDO_SI_IMAGE_FORMAT1);
		break;

	case 2:	// YCrYCb / RGGB
		CheckRadioButton(hDlg, IDC_RDO_SI_IMAGE_FORMAT1, IDC_RDO_SI_IMAGE_FORMAT4, IDC_RDO_SI_IMAGE_FORMAT2);
		break;

	case 3: // CbYCrY / GBRG
		CheckRadioButton(hDlg, IDC_RDO_SI_IMAGE_FORMAT1, IDC_RDO_SI_IMAGE_FORMAT4, IDC_RDO_SI_IMAGE_FORMAT3);
		break;

	case 4: // CrYCbY / GRBG
		CheckRadioButton(hDlg, IDC_RDO_SI_IMAGE_FORMAT1, IDC_RDO_SI_IMAGE_FORMAT4, IDC_RDO_SI_IMAGE_FORMAT4);
		break;
	}
}

BOOL CALLBACK SensorIOSetDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	int nOutMode = 0;

	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgSISInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_BTN_SI_APPLY:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_RESET_HIGH, BM_GETCHECK, 0, 0))
				CHT_SEN_ResetPin(gnDeviceIndex, TRUE);
			else
				CHT_SEN_ResetPin(gnDeviceIndex, FALSE);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_ENB_HIGH, BM_GETCHECK, 0, 0))
				CHT_SEN_EnablePin(gnDeviceIndex, TRUE);
			else
				CHT_SEN_EnablePin(gnDeviceIndex, FALSE);
			break;

		case IDC_BTN_SI_SAVE:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_IMAGE_FORMAT1, BM_GETCHECK, 0, 0))		nOutMode = 0;
			else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_IMAGE_FORMAT2, BM_GETCHECK, 0, 0))	nOutMode = 1;
			else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_IMAGE_FORMAT3, BM_GETCHECK, 0, 0))	nOutMode = 2;
			else																							nOutMode = 3;
			HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_OUT_MODE", nOutMode);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_RESET_HIGH, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_RESET", 1);
			else
				HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_RESET", 0);

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_SI_ENB_HIGH, BM_GETCHECK, 0, 0))
				HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_ENB", 1);
			else
				HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_ENB", 0);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}