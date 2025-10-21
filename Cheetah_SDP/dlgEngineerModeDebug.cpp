#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	<shlwapi.h>
#include	<cstdio>
#include	"resource.h"
#include	"dlgAgingTest.h"
#include	"dlgEngineerModeDebug.h"
#include	"main.h"

#define		PN9_PATTERN				0
#define		COLORBAR_PATTERN		1
#define		GRADATION_PATTERN		2

#define		GIS_GETDATA_LINE		8
#define		GIS_GLP_SIZE_H			384

BOOL	gbLogin = FALSE;
HWND	ghDebugDlg;
DWORD	gdwConfig_Reg = 0x00;

GIS_I2C_Info stI2C_Info[64];

void funcDlgEGInit(HWND hDlg)
{
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_DEBUGMODE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_SEN_POWER), FALSE);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_8_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_8_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_16_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_16_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_SLAVE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_ADDR), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_DATA), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_RPT_I2C_WRITE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_RPT_I2C_READ), FALSE);
	CheckRadioButton(hDlg, IDC_RDO_EG_RPT_I2C_8_8, IDC_RDO_EG_RPT_I2C_16_16, IDC_RDO_EG_RPT_I2C_16_8);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_8_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_8_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_16_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_16_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_SLAVE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_ADDR), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_DATA), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_EXT_I2C_WRITE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_EXT_I2C_READ), FALSE);
	CheckRadioButton(hDlg, IDC_RDO_EG_EXT_I2C_8_8, IDC_RDO_EG_EXT_I2C_16_16, IDC_RDO_EG_EXT_I2C_16_8);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_OS_I2C_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_OS_I2C_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_OS_I2C_SLAVE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_OS_I2C_DATA), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_OS_I2C_WRITE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_OS_I2C_READ), FALSE);
	CheckRadioButton(hDlg, IDC_RDO_EG_OS_I2C_8, IDC_RDO_EG_OS_I2C_16, IDC_RDO_EG_OS_I2C_8);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_ADC_I2C_8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_ADC_I2C_16), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_ADC_I2C_SLAVE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_ADC_I2C_DATA), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_ADC_I2C_WRITE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_ADC_I2C_READ), FALSE);
	CheckRadioButton(hDlg, IDC_RDO_EG_ADC_I2C_8, IDC_RDO_EG_ADC_I2C_16, IDC_RDO_EG_ADC_I2C_8);

	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR1), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR3), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR4), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR5), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR6), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR7), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR_IO), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR1), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR2), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR3), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR4), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR5), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR6), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR7), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR8), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR_IO), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_VOLTAGE_APPLY), FALSE);
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR1, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR2, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR3, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR4, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR5, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR6, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR7, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR8, "4.0");
	SetDlgItemText(hDlg, IDC_EDT_EG_PWR_IO, "1.8");

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_FIXED_OSC), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_PGM_OSC), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PGM_OSC), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_MCLK_APPLY), FALSE);
	CheckRadioButton(hDlg, IDC_RDO_EG_FIXED_OSC, IDC_RDO_EG_PGM_OSC, IDC_RDO_EG_PGM_OSC);
	SetDlgItemText(hDlg, IDC_EDT_EG_PGM_OSC, "24");
}

void funcUpdateUI_EG(HWND hDlg)
{
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_DEBUGMODE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_SEN_POWER), gbLogin);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_8_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_8_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_16_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_RPT_I2C_16_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_SLAVE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_ADDR), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_RPT_I2C_DATA), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_RPT_I2C_WRITE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_RPT_I2C_READ), gbLogin);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_8_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_8_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_16_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_EXT_I2C_16_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_SLAVE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_ADDR), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_EXT_I2C_DATA), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_EXT_I2C_WRITE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_EXT_I2C_READ), gbLogin);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_OS_I2C_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_OS_I2C_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_OS_I2C_SLAVE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_OS_I2C_DATA), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_OS_I2C_WRITE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_OS_I2C_READ), gbLogin);

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_ADC_I2C_8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_ADC_I2C_16), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_ADC_I2C_SLAVE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_ADC_I2C_DATA), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_ADC_I2C_WRITE), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_EG_ADC_I2C_READ), gbLogin);

	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR1), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR2), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR3), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR4), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR5), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR6), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR7), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR8), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_PWR_IO), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR1), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR1, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR2), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR2, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR3), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR3, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR4), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR4, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR5), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR5, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR6), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR6, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR7), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR7, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR8), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR8, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PWR_IO), gbLogin & SendDlgItemMessage(hDlg, IDC_CHK_EG_PWR_IO, BM_GETCHECK, 0, 0));

	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_FIXED_OSC), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_RDO_EG_PGM_OSC), gbLogin);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_EG_PGM_OSC), gbLogin & SendDlgItemMessage(hDlg, IDC_RDO_EG_PGM_OSC, BM_GETCHECK, 0, 0));
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_EG_MCLK_APPLY), gbLogin);
}

void ListOut_EngMode(LPCSTR format, ...)
{
	static int iIndex;
	char	szMes[180];
	va_list args;
	FILE* pf;
	char	savePath[260] = { 0 };

	va_start(args, format);
	vsprintf_s(szMes, format, args);
	iIndex = (int)SendDlgItemMessage(ghDebugDlg, IDC_LISTOUT_EG, LB_ADDSTRING, 0, (LPARAM)szMes);
	SendDlgItemMessage(ghDebugDlg, IDC_LISTOUT_EG, LB_SETCURSEL, iIndex, 0);
	va_end(args);

	sprintf_s(savePath, "%s\\ListOut_EngMode.log", gRootDir);
	fopen_s(&pf, savePath, "a+");

	if (pf != NULL)
	{
		SYSTEMTIME now;
		GetLocalTime(&now);
		char strLog[250];
		sprintf_s(strLog, "%04d%02d%02d,%02d:%02d:%02d.%03d,%s\n",
			now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond, now.wMilliseconds, szMes);
		fwrite(strLog, strlen(strLog), 1, pf);
		fclose(pf);
	}
}

void funcLogin(HWND hDlg)
{
	char strEditLogin[MAX_HVS_HEADER] = { 0 };

	GetDlgItemText(hDlg, IDC_EDT_EG_LOGIN, strEditLogin, MAX_HVS_HEADER);
	if (0 == strcmp(strEditLogin, "1"))
	{
		gbLogin = TRUE;
		ListOut_EngMode("Engineer Mode Debug Start");
		funcUpdateUI_EG(hDlg);
	}
	else
	{
		gbLogin = FALSE;
		SendMessage(GetDlgItem(hDlg, IDC_CHK_EG_LOGIN), BM_SETCHECK, BST_UNCHECKED, 0);
		ListOut_EngMode("Fail : Login Engineer Mode Debug");
	}
}

void funcI2cWriteRpt(HWND hDlg)
{
	WORD	wRegSlv;
	WORD	wRegAddr;
	WORD	wRegData;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];
	int		nI2cMode = 0;

	GetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);
	GetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_DATA, strRegData, MAX_VALUE);
	sscanf_s(strRegData, "%x", &wRegData);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;

	if (!gClsCheetahBdCnt.I2cWriteRpt(nI2cMode, wRegSlv, wRegAddr, wRegData))
		ListOut_EngMode("Fail : RPT_I2C Write, Addr=0x%x Data=0x%x", wRegAddr, wRegData);
}

void funcI2cReadRpt(HWND hDlg)
{
	int		nRegData = 0, nI2cMode = 0;
	WORD	wRegSlv;
	WORD	wRegAddr;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];

	GetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_RPT_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;

	nRegData = gClsCheetahBdCnt.I2cReadRpt(nI2cMode, wRegSlv, wRegAddr);
	if (nRegData == -1)
		ListOut_EngMode("Fail : RPT_I2C Read, Addr=0x%x", wRegAddr);
	else
	{
		sprintf_s(strRegData, "%x", nRegData);
		SetDlgItemText(hDlg, IDC_EDT_EG_RPT_I2C_DATA, strRegData);
	}
}

void funcI2cWriteMcu(HWND hDlg)
{
	WORD	wRegSlv;
	WORD	wRegAddr;
	WORD	wRegData;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];
	int		nI2cMode = 0;

	GetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);
	GetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_DATA, strRegData, MAX_VALUE);
	sscanf_s(strRegData, "%x", &wRegData);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;

	if (!gClsCheetahBdCnt.I2cWriteMcu(nI2cMode, wRegSlv, wRegAddr, wRegData))
		ListOut_EngMode("Fail : EXT_I2C Write, Addr=0x%x Data=0x%x", wRegAddr, wRegData);
}

void funcI2cReadMcu(HWND hDlg)
{
	int		nRegData = 0, nI2cMode = 0;
	WORD	wRegSlv;
	WORD	wRegAddr;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];

	GetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_EXT_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;

	nRegData = gClsCheetahBdCnt.I2cReadMcu(nI2cMode, wRegSlv, wRegAddr);
	if (nRegData == -1)
		ListOut_EngMode("Fail : EXT_I2C Read, Addr=0x%x", wRegAddr);
	else
	{
		sprintf_s(strRegData, "%x", nRegData);
		SetDlgItemText(hDlg, IDC_EDT_EG_EXT_I2C_DATA, strRegData);
	}
}

void funcI2cWriteOs(HWND hDlg)
{
	DWORD	wRegSlv;
	DWORD	wRegData;
	char	strRegSlv[MAX_VALUE];
	char	strRegData[MAX_VALUE];
	int		nI2cMode = 0;

	GetDlgItemText(hDlg, IDC_EDT_EG_OS_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_EG_OS_I2C_DATA, strRegData, MAX_VALUE);
	sscanf_s(strRegData, "%x", &wRegData);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_OS_I2C_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_OS_I2C_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;

	if (!gClsCheetahBdCnt.I2cWriteOs(nI2cMode, wRegSlv, wRegData))
		ListOut_EngMode("Fail : OS_I2C Write, Data=0x%x", wRegData);
}

void funcI2cReadOs(HWND hDlg)
{
	int		nRegData = 0, nI2cMode = 0;
	DWORD	wRegSlv;
	char	strRegSlv[MAX_VALUE];
	char	strRegData[MAX_VALUE];

	GetDlgItemText(hDlg, IDC_EDT_EG_OS_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_OS_I2C_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_OS_I2C_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;

	nRegData = gClsCheetahBdCnt.I2cReadOs(nI2cMode, wRegSlv);
	if (nRegData == -1)
		ListOut_EngMode("Fail : OS_I2C Read");
	else
	{
		sprintf_s(strRegData, "%x", nRegData);
		SetDlgItemText(hDlg, IDC_EDT_EG_OS_I2C_DATA, strRegData);
	}
}

void funcVoltageApply(HWND hDlg, BOOL bOn)
{
	int i, nCheckbox, nEditbox;
	char	strVoltage[MAX_VALUE] = { 0 };
	float	fVoltage;

	for (i = 0; i < MAX_PWR_CHANNEL; i++)
	{
		switch (i)
		{
		case 0:
			nCheckbox = IDC_CHK_EG_PWR1;
			nEditbox = IDC_EDT_EG_PWR1;
			break;
		case 1:
			nCheckbox = IDC_CHK_EG_PWR2;
			nEditbox = IDC_EDT_EG_PWR2;
			break;
		case 2:
			nCheckbox = IDC_CHK_EG_PWR3;
			nEditbox = IDC_EDT_EG_PWR3;
			break;
		case 3:
			nCheckbox = IDC_CHK_EG_PWR4;
			nEditbox = IDC_EDT_EG_PWR4;
			break;
		case 4:
			nCheckbox = IDC_CHK_EG_PWR5;
			nEditbox = IDC_EDT_EG_PWR5;
			break;
		case 5:
			nCheckbox = IDC_CHK_EG_PWR6;
			nEditbox = IDC_EDT_EG_PWR6;
			break;
		case 6:
			nCheckbox = IDC_CHK_EG_PWR7;
			nEditbox = IDC_EDT_EG_PWR7;
			break;
		case 7:
			nCheckbox = IDC_CHK_EG_PWR8;
			nEditbox = IDC_EDT_EG_PWR8;
			break;
		case 8:
			nCheckbox = IDC_CHK_EG_PWR_IO;
			nEditbox = IDC_EDT_EG_PWR_IO;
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
				return;	// FAIL : I/O Power Apply
		}
		else
		{
			if (!CHT_Program_PowerSetM(gnDeviceIndex, i, fVoltage))
				return;	// FAIL : Channel Power Apply
		}
	}
}

BOOL funcMCLKApply(HWND hDlg, BOOL bOn)
{
	BOOL bResult, bCLKOff;
	char strMCLK[MAX_VALUE] = { 0 };
	float fMCLK;

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_EG_PGM_OSC, BM_GETCHECK, 0, 0))
	{
		if (bOn)
		{
			GetDlgItemText(hDlg, IDC_EDT_EG_PGM_OSC, strMCLK, MAX_VALUE);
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

BOOL DebugMode(HWND hDlg, BOOL bDebugMode)
{
	BOOL bRetVal = TRUE;

	bRetVal = CHT_DebugMode(bDebugMode);
	ListOut_EngMode("Debug Mode : %s", bDebugMode ? "ON" : "OFF");
	return bRetVal;
}

BOOL SEN_Power(HWND hDlg, BOOL bPower)
{
	BOOL bRetVal = TRUE;

	gClsCheetahBdCnt.SetExt5V(bPower);
	CHT_SEN_ExtPower(gnDeviceIndex, bPower);
	ListOut_EngMode("PCI_SEN_Power : %s", bPower ? "ON" : "OFF");
	return bRetVal;
}


void FW_Update(int nMode)
{
	// 	OPENFILENAME	OFN;
	// 	TCHAR lpsfrFile[MAX_PATH] = { 0 };
	// 	DWORD dwFileSize;
	// 	DWORD dwWriteSize;
	// 	DWORD dwStartPos;
	// 	BYTE *strFile;
	// 	FILE* fpRawFile;
	// 
	// 	memset(&OFN, 0, sizeof(OPENFILENAME));
	// 	OFN.lStructSize = sizeof(OPENFILENAME);
	// 	OFN.hwndOwner = ghDebugDlg;
	// 	OFN.lpstrFilter = "BIN FILE(*.*)\0*.bin\0";
	// 	OFN.lpstrFile = lpsfrFile;
	// 	OFN.nMaxFile = MAX_PATH;
	// 	OFN.nMaxFileTitle = MAX_PATH;
	// 
	// 	if (!GetOpenFileName(&OFN))
	// 	{
	// 		_chdir(gRootDir);
	// 		return;
	// 	}
	// 	_chdir(gRootDir);
	// 
	// 	fopen_s(&fpRawFile, lpsfrFile, "rb");
	// 	if (fpRawFile == NULL)
	// 	{
	// 		ListOut_EngMode("dat open fail");
	// 	}
	// 
	// 	fseek(fpRawFile, 0, SEEK_END);
	// 	dwFileSize = ftell(fpRawFile);
	// 	rewind(fpRawFile);
	// 
	// 	strFile = new BYTE[dwFileSize];
	// 	if (fread(strFile, 1, dwFileSize, fpRawFile) != dwFileSize)
	// 	{
	// 		ListOut_EngMode("File write fail...");
	// 		fclose(fpRawFile);
	// 		free(strFile);
	// 	}
	// 	else {
	// 		fclose(fpRawFile);
	// 	}
	// 
	// 	if(BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_RDO_CHIP_SELECT_5P, BM_GETCHECK, 0, 0))
	// 	{
	// 		dwWriteSize = (DWORD)((strFile[1] << 24) + (strFile[2] << 16) + (strFile[3] << 8) + (strFile[4]));
	// 		dwStartPos = (DWORD)((strFile[5] << 24) + (strFile[6] << 16) + (strFile[7] << 8) + (strFile[8]));
	// 	}
	// 	else
	// 	{
	// 		dwWriteSize = (DWORD)((strFile[51] << 24) + (strFile[52] << 16) + (strFile[53] << 8) + (strFile[54]));
	// 		dwStartPos = (DWORD)((strFile[55] << 24) + (strFile[56] << 16) + (strFile[57] << 8) + (strFile[58]));
	// 	}
	// 
	// 	ListOut_EngMode("Update Start!!");
	// 	if(TRUE == CHT_Flash_SpiWriteAll(gnDeviceIndex, dwWriteSize, strFile + dwStartPos, nMode))
	// 		ListOut_EngMode("Update End!!");
	// 	else
	// 		ListOut_EngMode("Update Fail..");

	OPENFILENAME	OFN;
	TCHAR lpsfrFile[MAX_PATH] = { 0 };
	DWORD dwFileSize;
	BYTE* strFile;
	FILE* fpRawFile;

	memset(&OFN, 0, sizeof(OPENFILENAME));
	OFN.lStructSize = sizeof(OPENFILENAME);
	OFN.hwndOwner = ghDebugDlg;
	OFN.lpstrFilter = "BIN FILE(*.*)\0*.bin\0";
	OFN.lpstrFile = lpsfrFile;
	OFN.nMaxFile = MAX_PATH;
	OFN.nMaxFileTitle = MAX_PATH;

	if (!GetOpenFileName(&OFN))
	{
		_chdir(gRootDir);
		return;
	}
	_chdir(gRootDir);

	fopen_s(&fpRawFile, lpsfrFile, "rb");
	if (fpRawFile == NULL)
	{
		ListOut_EngMode("dat open fail");
	}

	fseek(fpRawFile, 0, SEEK_END);
	dwFileSize = ftell(fpRawFile);
	rewind(fpRawFile);

	strFile = new BYTE[dwFileSize];
	if (fread(strFile, 1, dwFileSize, fpRawFile) != dwFileSize)
	{
		ListOut_EngMode("File write fail...");
		fclose(fpRawFile);
		free(strFile);
	}
	else {
		fclose(fpRawFile);
	}

	ListOut_EngMode("Update Start!!");
	if (TRUE == CHT_Flash_SpiWriteAll(gnDeviceIndex, dwFileSize, strFile, nMode))
		ListOut_EngMode("Update End!!");
	else
		ListOut_EngMode("Update Fail..");
}

BOOL	CALLBACK	EngineerModeDebugDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	int nChecked = 0x00;

	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgEGInit(hDlg);
		gbEngineerMode = TRUE;
		ghDebugDlg = hDlg;

		SetDlgItemInt(hDlg, IDC_BTN_EG_FAN_SPEED, 100, FALSE);
		SetDlgItemInt(hDlg, IDC_BTN_EG_FAN_FREQ, 10000, FALSE);
		SetDlgItemInt(hDlg, IDC_EDIT_CAPTURE_CNT, 1, FALSE);
		SetDlgItemInt(hDlg, IDC_EDIT_TARGET_FRAME_CNT, 1, FALSE);
		SendDlgItemMessage(hDlg, IDC_CHECK_GLP, BM_SETCHECK, TRUE, 0);

		gdwConfig_Reg = HVS_Option_Read_Int("DOE_TEST", "TPS1_ERROR_MASK_OFF", 0);
		SendDlgItemMessage(hDlg, IDC_CHK_EG_CONFIG_REG2_BIT0, BM_SETCHECK, (gdwConfig_Reg & 0x01) == 0x01 ? TRUE : FALSE, 0);
		SendDlgItemMessage(hDlg, IDC_CHK_EG_CONFIG_REG2_BIT16, BM_SETCHECK, ((gdwConfig_Reg >> 16) & 0x01) == 0x01 ? TRUE : FALSE, 0);

		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_CHK_EG_LOGIN:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_EG_LOGIN, BM_GETCHECK, 0, 0))
				funcLogin(hDlg);
			else
			{
				gbLogin = FALSE;
				funcUpdateUI_EG(hDlg);
				SetDlgItemText(hDlg, IDC_EDT_EG_LOGIN, "");
			}
			break;

		case IDC_CHK_EG_PWR1:
		case IDC_CHK_EG_PWR2:
		case IDC_CHK_EG_PWR3:
		case IDC_CHK_EG_PWR4:
		case IDC_CHK_EG_PWR5:
		case IDC_CHK_EG_PWR6:
		case IDC_CHK_EG_PWR7:
		case IDC_CHK_EG_PWR8:
		case IDC_CHK_EG_PWR_IO:
		case IDC_RDO_EG_FIXED_OSC:
		case IDC_RDO_EG_PGM_OSC:
			funcUpdateUI_EG(hDlg);
			break;
			// Source Apply Section
		case IDC_CHK_EG_VOLTAGE_APPLY:
			funcVoltageApply(hDlg, SendDlgItemMessage(hDlg, IDC_CHK_EG_VOLTAGE_APPLY, BM_GETCHECK, 0, 0) == BST_CHECKED ? TRUE : FALSE);
			break;
		case IDC_CHK_EG_MCLK_APPLY:
			funcMCLKApply(hDlg, SendDlgItemMessage(hDlg, IDC_CHK_EG_MCLK_APPLY, BM_GETCHECK, 0, 0) == BST_CHECKED ? TRUE : FALSE);
			break;

			// I2C Section
		case IDC_BTN_EG_RPT_I2C_WRITE:
			funcI2cWriteRpt(hDlg);
			break;
		case IDC_BTN_EG_RPT_I2C_READ:
			funcI2cReadRpt(hDlg);
			break;
		case IDC_BTN_EG_EXT_I2C_WRITE:
			funcI2cWriteMcu(hDlg);
			break;
		case IDC_BTN_EG_EXT_I2C_READ:
			funcI2cReadMcu(hDlg);
			break;
		case IDC_BTN_EG_OS_I2C_WRITE:
			funcI2cWriteOs(hDlg);
			break;
		case IDC_BTN_EG_OS_I2C_READ:
			funcI2cReadOs(hDlg);
			break;
		case IDC_BTN_EG_ADC_I2C_WRITE:
			break;
		case IDC_BTN_EG_ADC_I2C_READ:
			break;

		case IDC_BTN_EG_CLEAR_LISTOUT:
			SendDlgItemMessage(hDlg, IDC_LISTOUT_EG, LB_RESETCONTENT, 0, 0);
			break;

		case IDC_CHK_EG_DEBUGMODE:
			DebugMode(hDlg, SendDlgItemMessage(hDlg, IDC_CHK_EG_DEBUGMODE, BM_GETCHECK, 0, 0) == BST_CHECKED ? TRUE : FALSE);
			break;

		case IDC_CHK_EG_SEN_POWER:
			SEN_Power(hDlg, SendDlgItemMessage(hDlg, IDC_CHK_EG_SEN_POWER, BM_GETCHECK, 0, 0) == BST_CHECKED ? TRUE : FALSE);
			break;

		case IDC_SENSOR_INIT:
			gClsCheetahBdCnt.ReadIni();
			gClsCheetahBdCnt.SeqSensorOn();
			break;

		case IDC_OIS_CASE1:
			{
				BYTE	btWriteBuf[10];
				BYTE	btReadBuf[8 * 500];

				CHT_OIS_Reset(gnDeviceIndex);
				CHT_OIS_SetClock(gnDeviceIndex, 10);
				CHT_OIS_SetDelay(gnDeviceIndex, 0, 1000000); // micri second unit
				CHT_OIS_GetData(gnDeviceIndex, 0x71 << 1, 0, btWriteBuf, 8, 500, btReadBuf);
			}
			break;

		case IDC_OIS_CASE2:
			{
				BYTE	btWriteBuf[5 * 500];
				BYTE	btReadBuf[8 * 500];
				BYTE	btEmptyBuf[10];
				int		tmpDAC = 0;

				for (int i = 0; i < (5 * 500); i++)
				{
					btWriteBuf[i] = tmpDAC;
					if (tmpDAC == 0xFF)
						tmpDAC = 0;

					tmpDAC++;
				}

				CHT_OIS_Reset(gnDeviceIndex);
				CHT_OIS_SetClock(gnDeviceIndex, 10);
				CHT_OIS_SetDelay(gnDeviceIndex, 250000, 750000);
				CHT_OIS_GetData_Ex2(gnDeviceIndex, 0x72 << 1, 5, btWriteBuf, 1, 0, btEmptyBuf, 0x71 << 1, 8, btReadBuf, 500);
			}
			break;


		case IDC_CAPTURE_TEST:
			{
				int nCapturCnt = GetDlgItemInt(hDlg, IDC_CATURE_CNT, FALSE, FALSE);
				int nFrameCnt = GetDlgItemInt(hDlg, IDC_FRAME_CNT, FALSE, FALSE);

				if (!gClsCheetahBdCnt.SeqGetSingleImage(gpDataBuffer, nCapturCnt, nFrameCnt, 1))
					ListOut_EngMode("Capture Fail...");
				else
				{
					Parsing_ImageData(gpDataBuffer);
					ListOut_EngMode("Capture OK!!");
				}
			}
			break;

		case IDC_SENSOR_OFF:
			gClsCheetahBdCnt.SeqSensorOff();
			break;

		case IDC_BTN_ENG_MODE_TX_BD_TEMP:
			{
				double fFpgaTemp, fSfpTemp;
				CHT_GetTemp(gnDeviceIndex, &fFpgaTemp, &fSfpTemp);

				ListOut_EngMode("[Tx-Board Temperature Check]");
				ListOut_EngMode(" 1. FPGA : %.1f", fFpgaTemp);
				ListOut_EngMode(" 2. SFP : %.1f", fSfpTemp);
			}
			break;

		case IDC_BTN_ENG_MODE_RX_BD_TEMP:
			{
				double fFpgaTemp, fSfpTemp;
				CHT_Rx_GetTemp(gnDeviceIndex, &fFpgaTemp, &fSfpTemp);

				ListOut_EngMode("[Rx-Board Temperature Check]");
				ListOut_EngMode(" 1. FPGA : %.1f", fFpgaTemp);
				ListOut_EngMode(" 2. SFP : %.1f", fSfpTemp);
			}
			break;

		case IDC_BOARD_RESET:
			if (CHT_BoardReset(gnDeviceIndex))
				ListOut_EngMode("Board Reset OK!");
			else
				ListOut_EngMode("Board Reset Fail..");
			break;

		case IDC_BTN_EG_SFP_RESET:
			if (CHT_SFP_Reset(gnDeviceIndex))
				ListOut_EngMode("SFP Reset OK!");
			else
				ListOut_EngMode("SFP Reset Fail..");
			break;

		case IDC_SAVE_I2C_DATA:
			{
				OPENFILENAME	OFN;
				TCHAR lpsfrFile[MAX_PATH] = { 0 };
				FILE* fp;

				char	strRegCommand[MAX_PATH] = { 0 };
				int		i, iDataCnt = 0;
				BYTE	btI2CData = 0;
				BYTE	btBuf[65535];

				memset(&OFN, 0, sizeof(OPENFILENAME));
				OFN.lStructSize = sizeof(OPENFILENAME);
				OFN.hwndOwner = ghDebugDlg;
				OFN.lpstrFilter = "ALL FILE(*.*)\0*.*\0";
				OFN.lpstrFile = lpsfrFile;
				OFN.nMaxFile = MAX_PATH;
				OFN.nMaxFileTitle = MAX_PATH;

				if (!GetOpenFileName(&OFN))
				{
					_chdir(gRootDir);
					break;
				}
				_chdir(gRootDir);

				fopen_s(&fp, lpsfrFile, "rb");
				if (fp == NULL)
				{
					ListOut_EngMode("dat open fail");
				}

				memset(strRegCommand, 0, sizeof(strRegCommand));
				while (fgets(strRegCommand, MAX_PATH, fp))
				{
					for (i = 0; i < 4; i++)
						strRegCommand[i] = toupper(strRegCommand[i]);	// Make Upper Spelling

					// Command Write to Sensor by I2C Write Function
					if (strRegCommand[0] == '0' && strRegCommand[1] == 'X')
					{
						sscanf_s(strRegCommand, "%x", &btI2CData);
						btBuf[iDataCnt] = btI2CData;
						iDataCnt++;
					}
					memset(strRegCommand, 0, sizeof(strRegCommand));
				}
				fclose(fp);

				CHT_I2C_SaveData(gnDeviceIndex, iDataCnt, btBuf);
			}
			break;

		case IDC_BTN_EG_FAN_SET:
			{
				int iFanSpeed = GetDlgItemInt(hDlg, IDC_BTN_EG_FAN_SPEED, FALSE, FALSE);
				int nFreq = GetDlgItemInt(hDlg, IDC_BTN_EG_FAN_FREQ, FALSE, FALSE);
				CHT_FAN_SetSpeed(gnDeviceIndex, iFanSpeed, nFreq);
			}
			break;

		case IDC_BTN_EG_SYNC_TEST:
			{
				DWORD dwCount, dwXsize;
				int	nMultiplyX = 2, nSensorOn = 0;
				int iErrCnt;

				if (gClsCheetahBdCnt.GetDataFormat() == 8)		nMultiplyX = 1;		// YUV
				else if (gClsCheetahBdCnt.GetDataFormat() >= 10)	nMultiplyX = 2;		// 8bit	

				gClsCheetahBdCnt.CalDummySize();
				dwXsize = nMultiplyX * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.GetDummySize());
				dwCount = dwXsize * gClsCheetahBdCnt.GetSizeY();

				CHT_GPIOWrite(gnDeviceIndex, 0, TRUE);
				pSleep(3);
				CHT_GPIOWrite(gnDeviceIndex, 0, FALSE);
				//pSleep(3);

				if (TRUE == CHT_LVDS_Trigger(gnDeviceIndex, 0, dwCount, gpDataBuffer, &iErrCnt)) {
					Parsing_ImageData(gpDataBuffer);
					ListOut_EngMode("CP OK!");
				}
				else
					ListOut_EngMode("CP Fail");
			}
			break;

		case IDC_CHK_EG_CONFIG_REG2_BIT0:
			if (SendDlgItemMessage(hDlg, IDC_CHK_EG_CONFIG_REG2_BIT0, BM_GETCHECK, 0, 0) == BST_CHECKED)
				nChecked = 0x01;
			else
				nChecked = 0x00;

			gdwConfig_Reg = nChecked;
			HVS_Option_Write_Int("DOE_TEST", "TPS1_ERROR_SKIP_OFF", gdwConfig_Reg);
			CHT_CONFIG_REG(gnDeviceIndex, gdwConfig_Reg);
			break;
		case IDC_CHK_EG_CONFIG_REG2_BIT16:
			if (SendDlgItemMessage(hDlg, IDC_CHK_EG_CONFIG_REG2_BIT16, BM_GETCHECK, 0, 0) == BST_CHECKED)
				nChecked = 0x01;
			else
				nChecked = 0x00;

			gdwConfig_Reg = (nChecked << 16);
			HVS_Option_Write_Int("DOE_TEST", "TPS1_ERROR_MASK_OFF", gdwConfig_Reg);
			CHT_CONFIG_REG(gnDeviceIndex, gdwConfig_Reg);
			break;

		case IDC_BNT_GIS_DEBUG:
			{
			HANDLE hThread = CreateThread(nullptr, 0, thrdTestGis, hDlg, 0, nullptr);
			if (hThread)
				CloseHandle(hThread);
			}						
			break;

		case IDC_BNT_GIS_SETTING:
			//DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_GIS_SETTING), hDlg, (DLGPROC)ListDlgProc);
			break;

		case IDC_BNT_MULTI_CAPTURE:

			WORD* wGLPBuffer_L;
			WORD* wGLPBuffer_R;
			DWORD* iErrorInfos;

			FILE* fp;
			char savePath[260] = { 0 };
			long fileLength;

			iErrorInfos = new DWORD[ERROR_INFO_SIZE];

			int nCaptureCnt = GetDlgItemInt(hDlg, IDC_EDIT_CAPTURE_CNT, NULL, FALSE);
			int nTargetFrameCnt = GetDlgItemInt(hDlg, IDC_EDIT_TARGET_FRAME_CNT, NULL, FALSE);

			int nRetValGetFrame;
			DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
			DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

			BOOL bUseGLP = SendDlgItemMessage(hDlg, IDC_CHECK_GLP, BM_GETCHECK, 0, 0);//CheckDlgButton(hDlg, IDC_CHECK_GLP, BM_GETCHECK);

			nRetValGetFrame = CHT_LVDS_GetFrameEx(gnDeviceIndex, 0, dwCount, gpDataBuffer, iErrorInfos, TRUE, nCaptureCnt, nTargetFrameCnt, bUseGLP);

			int nGLPCnt = (int)(iErrorInfos[20] >> 16);
			if (nRetValGetFrame == TRUE)
			{
				ListOut_EngMode("CP OK");
				if (bUseGLP)
				{
					int iBlockSize = 384 / 3;
					int iPixelSize = iBlockSize*2;

					wGLPBuffer_L = new WORD[iBlockSize * nGLPCnt];
					wGLPBuffer_R = new WORD[iBlockSize * nGLPCnt];

					for (int j = 0;j < nGLPCnt;j++)
					{
						for (int i = 0; i < iBlockSize; i++) {
							BYTE btUpper_Pixel0 = gpDataBuffer[3 * i + (384 * j)];
							BYTE btUpper_Pixel1 = gpDataBuffer[3 * i + 1 + (384 * j)];
							BYTE btLower = gpDataBuffer[3 * i + 2 + (384 * j)];

							wGLPBuffer_L[i + (iBlockSize * j)] = ((WORD)btUpper_Pixel0 << 4) | (btLower & 0x0F);
							wGLPBuffer_R[i + (iBlockSize * j)] = ((WORD)btUpper_Pixel1 << 4) | (btLower >> 4);
						}
					}

					FILE*	fpRawFile;
					char	strFilePath[MAX_PATH] = { 0 };

					sprintf_s(strFilePath, "%s\\LOG\\GLP_DATA_Original.raw", gRootDir);
					if (fopen_s(&fpRawFile, strFilePath, "wb"))
					{
						ListOut("Fail : Save Raw File Path Open Error");
						return FALSE;
					}

					fwrite(gpDataBuffer, sizeof(BYTE), 384 * nGLPCnt, fpRawFile);
					fclose(fpRawFile);


					sprintf_s(strFilePath, "%s\\LOG\\GLP_DATA_L.raw", gRootDir);
					if (fopen_s(&fpRawFile, strFilePath, "wb"))
					{
						ListOut("Fail : Save Raw File Path Open Error");
						return FALSE;
					}

					fwrite(wGLPBuffer_L, sizeof(WORD), iBlockSize * nGLPCnt, fpRawFile);
					fclose(fpRawFile);

					sprintf_s(strFilePath, "%s\\LOG\\GLP_DATA_R.raw", gRootDir);
					if (fopen_s(&fpRawFile, strFilePath, "wb"))
					{
						ListOut("Fail : Save Raw File Path Open Error");
						return FALSE;
					}

					fwrite(wGLPBuffer_R, sizeof(WORD), iBlockSize * nGLPCnt, fpRawFile);
					fclose(fpRawFile);

					delete[] wGLPBuffer_L;
					delete[] wGLPBuffer_R;

				}
				else
				{
					Parsing_ImageData(gpDataBuffer);
					gClsImage.SaveImageToFile(hDlg, g_hbit, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
				}
			}
			else
			{
				ListOut_EngMode("CP Fail");
			}


			delete[] iErrorInfos;

			break;
		}
		break;


	case WM_CLOSE:
		gbEngineerMode = FALSE;
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

BOOL funcLoadPatternRawFile(BYTE* pBuffer, int nType)
{
	FILE* fpRawFile;
	char	strFilePath[MAX_PATH] = { 0 };
	DWORD	dwFileSize;

	if (nType == PN9_PATTERN)
	{
		// Load PN9 Pattern Raw File
		
		//if (gstrCurrentHeader == "None")
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);
		//else
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());

		sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);

		fopen_s(&fpRawFile, strFilePath, "rb");
		if (fpRawFile != NULL)
		{
			fseek(fpRawFile, 0, SEEK_END);
			dwFileSize = ftell(fpRawFile);
			if (gClsCheetahBdCnt.GetPxlCount() != dwFileSize)
			{
				ListOut("Fail : No Same Size PN9 Raw Image");
				fclose(fpRawFile);
				return FALSE;
			}

			rewind(fpRawFile);
			fread(pBuffer, 1, dwFileSize, fpRawFile);
			fclose(fpRawFile);
		}
		else
		{
			ListOut("Fail : Pn9 raw load fail");
			return FALSE;
		}
	}
	else if (nType == COLORBAR_PATTERN)
	{
		// Load COLOR Pattern Raw File

		//if (gstrCurrentHeader == "None")
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Color_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);
		//else
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Color_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());

		sprintf_s(strFilePath, "%s\\ref\\%s\\Color_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);

		fopen_s(&fpRawFile, strFilePath, "rb");
		if (fpRawFile != NULL)
		{
			fseek(fpRawFile, 0, SEEK_END);
			dwFileSize = ftell(fpRawFile);

			if (gClsCheetahBdCnt.GetPxlCount() != dwFileSize)
			{
				ListOut("Fail : No Same Size Color Raw Image");
				fclose(fpRawFile);
				return FALSE;
			}

			rewind(fpRawFile);
			fread(pBuffer, 1, dwFileSize, fpRawFile);
			fclose(fpRawFile);
		}
		else
		{
			ListOut("Fail : Color raw load fail");
			return FALSE;
		}
	}
	else if (nType == GRADATION_PATTERN)
	{
		// Load COLOR Pattern Raw File

		//if (gstrCurrentHeader == "None")
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Gradation_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);
		//else
		//	sprintf_s(strFilePath, "%s\\ref\\%s\\Gradation_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());

		sprintf_s(strFilePath, "%s\\ref\\%s\\Gradation_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);

		fopen_s(&fpRawFile, strFilePath, "rb");
		if (fpRawFile != NULL)
		{
			fseek(fpRawFile, 0, SEEK_END);
			dwFileSize = ftell(fpRawFile);

			if (gClsCheetahBdCnt.GetPxlCount() != dwFileSize)
			{
				ListOut("Fail : No Same Size Color Raw Image");
				fclose(fpRawFile);
				return FALSE;
			}

			rewind(fpRawFile);
			fread(pBuffer, 1, dwFileSize, fpRawFile);
			fclose(fpRawFile);
		}
		else
		{
			ListOut("Fail : Gradation raw load fail");
			return FALSE;
		}
	}

	return TRUE;
}

BOOL funcSaveGisRawFile(char* pstrPath, BYTE* pBuffer, BOOL isGlpData = FALSE, WORD wGlpSizeV = 0)
{
	FILE* fpRawFile;

	if (fopen_s(&fpRawFile, pstrPath, "wb"))
	{
		ListOut("Fail : Save Raw File Path Open Error");
		return FALSE;
	}

	if (!isGlpData)
	{
		// Image Data
		if (gClsCheetahBdCnt.GetDataFormat() == 8)
			fwrite(pBuffer, sizeof(char), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fpRawFile);
		else if (gClsCheetahBdCnt.GetDataFormat() == 10 || gClsCheetahBdCnt.GetDataFormat() == 12)
			fwrite(pBuffer, sizeof(WORD), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fpRawFile);
	}
	else
	{
		// GLP Data
		if(wGlpSizeV > 0)
			fwrite(gpDataBuffer, sizeof(BYTE), GIS_GLP_SIZE_H * wGlpSizeV, fpRawFile);
		else
			ListOut("Fail : GLP V-Size Error (%d)", wGlpSizeV);
	}

	fclose(fpRawFile);
	return TRUE;
}

DWORD	WINAPI		thrdTestGis(LPVOID lpParam)
{
	BYTE* pDataBuffer[20];

	DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
	DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

	//GIS Information
	int nStep = HVS_GIS_Read_Int("GIS_INFO", "CYCLE_COUNT", 0);
	int iCaptureCnt = 0;

	char strAppIndex[32] = { 0, };
	char strCycleNo[32] = { 0, };
	char strRead[MAX_ADDRESS] = { 0 };

	if (nStep <= 0 || nStep > MAX_I2CSYNC_SIZE)
	{
		ListOut_EngMode("GIS Test Step Error");
		return FALSE;
	}

	BOOL bGlpOn = FALSE;
	if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_GLP, BM_GETCHECK, 0, 0))
		bGlpOn = TRUE;
	else
		bGlpOn = FALSE;

	for (int iCycle = 0; iCycle < nStep; iCycle++)
	{
		sprintf_s(strCycleNo, "CYCLE%d", iCycle + 1);
		stI2C_Info[iCycle].nSkipCnt = HVS_GIS_Read_Int(strCycleNo, "SKIP_COUNT", 0);
		stI2C_Info[iCycle].nCaptureCnt = HVS_GIS_Read_Int(strCycleNo, "CAPTURE_COUNT", 1);

		iCaptureCnt = iCaptureCnt + stI2C_Info[iCycle].nCaptureCnt;

		stI2C_Info[iCycle].nStep_EOF = HVS_GIS_Read_Int(strCycleNo, "EOF_STEP_COUNT", 1);
		for (int i = 0; i < stI2C_Info[iCycle].nStep_EOF; i++)
		{
			//Slave Address
			sprintf_s(strAppIndex, "EOF_SLAVEADDR_%d", i + 1);
			HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
			stI2C_Info[iCycle].btSlaveAddr_EOF[i] = (WORD)strtol(strRead, NULL, 16);

			//Write count
			sprintf_s(strAppIndex, "EOF_WRITE_COUNT_%d", i + 1);
			stI2C_Info[iCycle].nWriteCnt_EOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 2);
		}

		sprintf_s(strAppIndex, "[EOF_WRITE_CYCLE%d]", iCycle + 1);
		gClsCheetahBdCnt.SeqGetDataGIS(strAppIndex, stI2C_Info[iCycle].btWriteBuf_EOF);

		stI2C_Info[iCycle].nStep_SOF = HVS_GIS_Read_Int(strCycleNo, "SOF_STEP_COUNT", 2);
		for (int i = 0; i < stI2C_Info[iCycle].nStep_SOF; i++)
		{
			//Slave Address
			sprintf_s(strAppIndex, "SOF_SLAVEADDR_WRITE_%d", i + 1);
			HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
			stI2C_Info[iCycle].btSlaveAddr_Write_SOF[i] = (WORD)strtol(strRead, NULL, 16);

			//Write count
			sprintf_s(strAppIndex, "SOF_WRITE_COUNT_%d", i + 1);
			stI2C_Info[iCycle].nWriteCnt_SOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 0);

			//Slave Address
			sprintf_s(strAppIndex, "SOF_SLAVEADDR_READ_%d", i + 1);
			HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
			stI2C_Info[iCycle].btSlaveAddr_Read_SOF[i] = (WORD)strtol(strRead, NULL, 16);

			//Read count
			sprintf_s(strAppIndex, "SOF_READ_COUNT_%d", i + 1);
			stI2C_Info[iCycle].nReadCnt_SOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 0);
		}

		sprintf_s(strAppIndex, "[SOF_WRITE_CYCLE%d]", iCycle + 1);
		gClsCheetahBdCnt.SeqGetDataGIS(strAppIndex, stI2C_Info[iCycle].btWriteBuf_SOF);
	}

	// Buffer Initialization
	for (int i = 0; i < nStep; i++) 
	{
		gpI2CSyncBuffer[i] = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
		gpGlpSyncBuffer[i] = new BYTE[MAX_SINGLE_GLP_DATA];
	}
	int* pnGlpSizeV;
	if (bGlpOn)
		pnGlpSizeV = new int[nStep];

	// Test Start
	ListOut_EngMode("GIS Start");
	int nReturnGis = CHT_LVDS_GetFrame_I2CSync(gnDeviceIndex, dwCount, nStep, stI2C_Info, gpI2CSyncBuffer, bGlpOn, gpGlpSyncBuffer);
	ListOut_EngMode("GIS End(%d)", nReturnGis);
	// Test End

	// Test Result Display
	if (nReturnGis == TRUE)
	{
		char strJpgPath[MAX_PATH] = { 0 };
		char strRawPath[MAX_PATH] = { 0 };
		char strGlpPath[MAX_PATH] = { 0 };
		char strFolderPath[MAX_PATH] = { 0 };
		BYTE* Pn9Buffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
		BYTE* ColorBuffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
		BYTE* GradationBuffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
		BYTE* pPatternCmpBuf = 0;
		BYTE* pRefBuffer;
		int nGetBitErrPosX, nGetBitErrPosY;

		if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_PATTERN_COMP, BM_GETCHECK, 0, 0))
		{
			funcLoadPatternRawFile(Pn9Buffer, PN9_PATTERN);
			funcLoadPatternRawFile(ColorBuffer, COLORBAR_PATTERN);
			funcLoadPatternRawFile(GradationBuffer, GRADATION_PATTERN);
		}

		sprintf_s(strFolderPath, "%s\\Images", gRootDir);
		CreateDirectory(strFolderPath, NULL);

		// Section1. Image Display & Pixel Comparison
		ListOut_EngMode("[GIS] 1. Image Compare");
		for (int i = 0; i < iCaptureCnt; i++) 
		{
			Parsing_ImageData(gpI2CSyncBuffer[i]);

			// Getframe I2C Sync Data
			if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_TEMPRD, BM_GETCHECK, 0, 0))
			{
				// BOI Temp Read
				BYTE byTempRdH = stI2C_Info[i].btGetRdI2CData[0];
				BYTE byTempRdL = stI2C_Info[i].btGetRdI2CData[1];
				double fTempRd = (double)((int)byTempRdH * 256 + (int)byTempRdL) / 2047 * 105 - 10;

				ListOut_EngMode("TempRd%02d : %.1f(0x%02x, 0x%02x)", i+1, fTempRd, byTempRdH, byTempRdL);
			}
			ListOut_EngMode("Display OK : %d", i+1);

			if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_PATTERN_COMP, BM_GETCHECK, 0, 0))
			{
				if (i % 3 == 0)
					pRefBuffer = ColorBuffer;
				else if (i % 3 == 1)
					pRefBuffer = Pn9Buffer;
				else
					pRefBuffer = GradationBuffer;

				if (gClsCheetahBdCnt.GetDataFormat() == 8)
					pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop());
				else
					pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2);

				for (int k = 0; k < gClsCheetahBdCnt.GetPxlCount(); k++)
				{
					if (pRefBuffer[k] != pPatternCmpBuf[k])
					{
						nGetBitErrPosX = k % gClsCheetahBdCnt.GetDataXSize();
						nGetBitErrPosY = k / gClsCheetahBdCnt.GetDataXSize();
						ListOut_EngMode("Bit Error : %d ( %d, %d )", i + 1, nGetBitErrPosX, nGetBitErrPosY);
						break;
					}
				}
			}

			// JPEG Format Image Save
			if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_JPEG, BM_GETCHECK, 0, 0))
			{
				sprintf_s(strJpgPath, "%s\\Jpeg%02d.jpg", strFolderPath, i + 1);
				if (!SaveToJpeg((BYTE*)gpBmpBuffer, strJpgPath, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY(), 100))
				{
					ListOut("Fail : jpg save fail");
					return FALSE;
				}
			}

			// Raw Format Image & GLP Data Save
			if (BST_CHECKED == SendDlgItemMessage(ghDebugDlg, IDC_CHK_EG_GIS_RAW, BM_GETCHECK, 0, 0))
			{
				// Image Data Raw Save
				sprintf_s(strRawPath, "%s\\Raw%02d.raw", strFolderPath, i + 1);
				funcSaveGisRawFile(strRawPath, pPatternCmpBuf);

				// GLP Data Raw Save
				if (bGlpOn)
				{
					sprintf_s(strGlpPath, "%s\\Glp%02d.raw", strFolderPath, i + 1);
					funcSaveGisRawFile(strGlpPath, gpGlpSyncBuffer[i], TRUE, stI2C_Info[i].wGetGlpSizeV);
				}
			}
		}

		delete[] Pn9Buffer;
		delete[] ColorBuffer;
		delete[] GradationBuffer;
	}

	// Buffer Deallocation
	if (bGlpOn)
		delete[] pnGlpSizeV;
	for (int i = 0; i < iCaptureCnt; i++)
	{
		delete[] gpI2CSyncBuffer[i];
		delete[] gpGlpSyncBuffer[i];
	}

	return TRUE;
}