#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgGPIOControl.h"
#include	"main.h"

void funcDlgGPIOInit(HWND hDlg)
{
	CheckRadioButton(hDlg, IDC_RDO_GPIO_0, IDC_RDO_GPIO_OS_3, IDC_RDO_GPIO_0);
	CheckRadioButton(hDlg, IDC_RDO_GPIO_DATA0, IDC_RDO_GPIO_DATA1, IDC_RDO_GPIO_DATA0);
}

void funcSetGPIO(HWND hDlg)
{
	int		nIO = 0;
	BOOL	bHigh = FALSE;

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_0, BM_GETCHECK, 0, 0))
		nIO = 0;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_1, BM_GETCHECK, 0, 0))
		nIO = 1;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_2, BM_GETCHECK, 0, 0))
		nIO = 2;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_3, BM_GETCHECK, 0, 0))
		nIO = 3;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_0, BM_GETCHECK, 0, 0))
		nIO = 4;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_1, BM_GETCHECK, 0, 0))
		nIO = 5;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_2, BM_GETCHECK, 0, 0))
		nIO = 6;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_3, BM_GETCHECK, 0, 0))
		nIO = 7;

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_DATA0, BM_GETCHECK, 0, 0))
		bHigh = FALSE;
	else
		bHigh = TRUE;

	if (nIO < 4)
	{
		if (!CHT_GPIOWrite(gnDeviceIndex, nIO, bHigh))
			ListOut("Fail : GPIO Write");
	}
	else
	{
		if (!CHT_GPIOWrite_OS(gnDeviceIndex, nIO - 4, bHigh))
			ListOut("Fail : GPIO_OS Write");
	}
}

void funcGetGPIO(HWND hDlg)
{
	int		nIO = 0;
	BOOL	bHigh = FALSE;

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_0, BM_GETCHECK, 0, 0))
		nIO = 0;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_1, BM_GETCHECK, 0, 0))
		nIO = 1;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_2, BM_GETCHECK, 0, 0))
		nIO = 2;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_3, BM_GETCHECK, 0, 0))
		nIO = 3;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_0, BM_GETCHECK, 0, 0))
		nIO = 4;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_1, BM_GETCHECK, 0, 0))
		nIO = 5;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_2, BM_GETCHECK, 0, 0))
		nIO = 6;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_GPIO_OS_3, BM_GETCHECK, 0, 0))
		nIO = 7;

	if (nIO < 4)
	{
		if (!CHT_GPIORead(gnDeviceIndex, nIO, &bHigh))
			ListOut("Fail : GPIO Read");
		else
			SetDlgItemInt(hDlg, IDC_EDT_GPIO_READ, (UINT)bHigh, FALSE);
	}
	else
	{
		if (!CHT_GPIORead_OS(gnDeviceIndex, nIO - 4, &bHigh))
			ListOut("Fail : GPIO_OS Read");
		else
			SetDlgItemInt(hDlg, IDC_EDT_GPIO_READ, (UINT)bHigh, FALSE);
	}
}

BOOL CALLBACK GpioControlDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	BOOL bGPIO = FALSE;

	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgGPIOInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_BTN_GPIO_WRITE:
			funcSetGPIO(hDlg);
			break;

		case IDC_BTN_GPIO_READ:
			funcGetGPIO(hDlg);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}