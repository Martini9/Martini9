#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	<string.h>
#include	"resource.h"
#include	"dlgOSTest.h"
#include	"main.h"

#define OS_STR_DIRECTION_M	"Minus_"
#define OS_STR_DIRECTION_P	"Plus_"
#define OS_STR_TEST_CC		"CC_"
#define OS_STR_TEST_CV		"CV_"
#define OS_STR_TEST_COMMON	"Common"
#define OS_STR_TEST_FLOAT	"Float"

HWND ghOsTestDlg;
COSTestResult gClsOtResult;

int gui_chk_ost[MAX_OS_TEST_PIN] = { IDC_CHK_OST_PIN1,
IDC_CHK_OST_PIN2,IDC_CHK_OST_PIN3,IDC_CHK_OST_PIN4,IDC_CHK_OST_PIN5,
IDC_CHK_OST_PIN6,IDC_CHK_OST_PIN7,IDC_CHK_OST_PIN8,IDC_CHK_OST_PIN9,
IDC_CHK_OST_PIN10,IDC_CHK_OST_PIN11,IDC_CHK_OST_PIN12,IDC_CHK_OST_PIN13,
IDC_CHK_OST_PIN14,IDC_CHK_OST_PIN15,IDC_CHK_OST_PIN16,IDC_CHK_OST_PIN17,
IDC_CHK_OST_PIN18,IDC_CHK_OST_PIN19,IDC_CHK_OST_PIN20,IDC_CHK_OST_PIN21,
IDC_CHK_OST_PIN22,IDC_CHK_OST_PIN23,IDC_CHK_OST_PIN24,IDC_CHK_OST_PIN25,
IDC_CHK_OST_PIN26,IDC_CHK_OST_PIN27 };

int gui_edit_ost[MAX_OS_TEST_PIN] = { IDC_EDT_OST_PIN1,
IDC_EDT_OST_PIN2,IDC_EDT_OST_PIN3,IDC_EDT_OST_PIN4,IDC_EDT_OST_PIN5,
IDC_EDT_OST_PIN6,IDC_EDT_OST_PIN7,IDC_EDT_OST_PIN8,IDC_EDT_OST_PIN9,
IDC_EDT_OST_PIN10,IDC_EDT_OST_PIN11,IDC_EDT_OST_PIN12,IDC_EDT_OST_PIN13,
IDC_EDT_OST_PIN14,IDC_EDT_OST_PIN15,IDC_EDT_OST_PIN16,IDC_EDT_OST_PIN17,
IDC_EDT_OST_PIN18,IDC_EDT_OST_PIN19,IDC_EDT_OST_PIN20,IDC_EDT_OST_PIN21,
IDC_EDT_OST_PIN22,IDC_EDT_OST_PIN23,IDC_EDT_OST_PIN24,IDC_EDT_OST_PIN25,
IDC_EDT_OST_PIN26,IDC_EDT_OST_PIN27 };

int gui_edit_oso[MAX_OS_TEST_PIN] = { IDC_EDT_OSO_PIN1,
IDC_EDT_OSO_PIN2,IDC_EDT_OSO_PIN3,IDC_EDT_OSO_PIN4,IDC_EDT_OSO_PIN5,
IDC_EDT_OSO_PIN6,IDC_EDT_OSO_PIN7,IDC_EDT_OSO_PIN8,IDC_EDT_OSO_PIN9,
IDC_EDT_OSO_PIN10,IDC_EDT_OSO_PIN11,IDC_EDT_OSO_PIN12,IDC_EDT_OSO_PIN13,
IDC_EDT_OSO_PIN14,IDC_EDT_OSO_PIN15,IDC_EDT_OSO_PIN16,IDC_EDT_OSO_PIN17,
IDC_EDT_OSO_PIN18,IDC_EDT_OSO_PIN19,IDC_EDT_OSO_PIN20,IDC_EDT_OSO_PIN21,
IDC_EDT_OSO_PIN22,IDC_EDT_OSO_PIN23,IDC_EDT_OSO_PIN24,IDC_EDT_OSO_PIN25,
IDC_EDT_OSO_PIN26,IDC_EDT_OSO_PIN27 };

int gui_edit_oss_upper[MAX_OS_TEST_PIN] = { IDC_EDT_OSS_U_PIN1,
IDC_EDT_OSS_U_PIN2,IDC_EDT_OSS_U_PIN3,IDC_EDT_OSS_U_PIN4,IDC_EDT_OSS_U_PIN5,
IDC_EDT_OSS_U_PIN6,IDC_EDT_OSS_U_PIN7,IDC_EDT_OSS_U_PIN8,IDC_EDT_OSS_U_PIN9,
IDC_EDT_OSS_U_PIN10,IDC_EDT_OSS_U_PIN11,IDC_EDT_OSS_U_PIN12,IDC_EDT_OSS_U_PIN13,
IDC_EDT_OSS_U_PIN14,IDC_EDT_OSS_U_PIN15,IDC_EDT_OSS_U_PIN16,IDC_EDT_OSS_U_PIN17,
IDC_EDT_OSS_U_PIN18,IDC_EDT_OSS_U_PIN19,IDC_EDT_OSS_U_PIN20,IDC_EDT_OSS_U_PIN21,
IDC_EDT_OSS_U_PIN22,IDC_EDT_OSS_U_PIN23,IDC_EDT_OSS_U_PIN24,IDC_EDT_OSS_U_PIN25,
IDC_EDT_OSS_U_PIN26,IDC_EDT_OSS_U_PIN27 };

int gui_edit_oss_lower[MAX_OS_TEST_PIN] = { IDC_EDT_OSS_L_PIN1,
IDC_EDT_OSS_L_PIN2,IDC_EDT_OSS_L_PIN3,IDC_EDT_OSS_L_PIN4,IDC_EDT_OSS_L_PIN5,
IDC_EDT_OSS_L_PIN6,IDC_EDT_OSS_L_PIN7,IDC_EDT_OSS_L_PIN8,IDC_EDT_OSS_L_PIN9,
IDC_EDT_OSS_L_PIN10,IDC_EDT_OSS_L_PIN11,IDC_EDT_OSS_L_PIN12,IDC_EDT_OSS_L_PIN13,
IDC_EDT_OSS_L_PIN14,IDC_EDT_OSS_L_PIN15,IDC_EDT_OSS_L_PIN16,IDC_EDT_OSS_L_PIN17,
IDC_EDT_OSS_L_PIN18,IDC_EDT_OSS_L_PIN19,IDC_EDT_OSS_L_PIN20,IDC_EDT_OSS_L_PIN21,
IDC_EDT_OSS_L_PIN22,IDC_EDT_OSS_L_PIN23,IDC_EDT_OSS_L_PIN24,IDC_EDT_OSS_L_PIN25,
IDC_EDT_OSS_L_PIN26,IDC_EDT_OSS_L_PIN27 };

void ListOut_OSTEST(LPCSTR format, ...)
{
	static int iIndex;
	char	szMes[180];
	va_list args;
	FILE* pf;
	char	savePath[260] = { 0 };

	va_start(args, format);
	vsprintf_s(szMes, format, args);
	iIndex = (int)SendDlgItemMessage(ghOsTestDlg, IDC_LISTOUT_OS, LB_ADDSTRING, 0, (LPARAM)szMes);
	SendDlgItemMessage(ghOsTestDlg, IDC_LISTOUT_OS, LB_SETCURSEL, iIndex, 0);
	va_end(args);

	sprintf_s(savePath, "%s\\ListOut_OS.log", gRootDir);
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

// O/S Test Main Dialog
void funcDlgOST_Read(HWND hDlg) {
	int i;
	char strParaName[MAX_PATH] = "OS_TestPin_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OST_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OST_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OST_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_TEST", strParaNameReal, "0", strVoltage, MAX_VALUE);

		if (strcmp(strVoltage, "1") == 0)
			CheckDlgButton(hDlg, gui_chk_ost[i], TRUE);
		else
			CheckDlgButton(hDlg, gui_chk_ost[i], FALSE);
	}
}

void funcDlgOST_Save(HWND hDlg, UINT wParam) {
	int nNo, i;
	char strParaName[MAX_PATH] = "OS_TestPin_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OST_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OST_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OST_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	nNo = 0;
	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		if (LOWORD(wParam) == gui_chk_ost[i]) {
			nNo = i;
			break;
		}
	}
	wsprintf(strParaNameReal, "%s%d", strParaName, nNo + 1);
	if (BST_CHECKED == SendDlgItemMessage(hDlg, LOWORD(wParam), BM_GETCHECK, 0, 0))
		HVS_OS_Write_String("HVS_OS_TEST", strParaNameReal, "1");
	else
		HVS_OS_Write_String("HVS_OS_TEST", strParaNameReal, "0");
}

void funcDlgOSTInit(HWND hDlg) {
	CheckRadioButton(hDlg, IDC_RDO_OST_OSM, IDC_RDO_OST_OSP, IDC_RDO_OST_OSM);
	CheckRadioButton(hDlg, IDC_RDO_OST_CC, IDC_RDO_OST_CV, IDC_RDO_OST_CC);

	funcDlgOST_Read(hDlg);
}

void funcDlgOSClear(HWND hDlg)
{
	char strText[32] = "";

	for (int i = 0; i < MAX_OS_TEST_PIN; i++) {
		SetDlgItemText(hDlg, gui_edit_ost[i], strText);
	}
}

BOOL CALLBACK OSTestDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam) {
	int i;

	switch (msg)
	{
	case WM_INITDIALOG:
		ghOsTestDlg = hDlg;
		funcDlgOSTInit(hDlg);
		break;

	case WM_CTLCOLOREDIT:
		for (i = 0; i < MAX_OS_TEST_PIN; i++)
		{
			if ((HWND)lParam == GetDlgItem(hDlg, gui_edit_ost[i])) {
				if (gClsOtResult.GetOSTestChkbox(i)) {
					if (gClsOtResult.GetOSTestResult(i) == OS_RESULT_OPEN) {
						SetTextColor((HDC)wParam, RGB(255, 255, 255));
						SetBkColor((HDC)wParam, RGB(255, 0, 0));
					}
					else if (gClsOtResult.GetOSTestResult(i) == OS_RESULT_SHORT) {
						SetTextColor((HDC)wParam, RGB(255, 255, 255));
						SetBkColor((HDC)wParam, RGB(255, 100, 0));
					}
					return FALSE;
				}
			}
		}
		return (BOOL)(DefWindowProc(hDlg, msg, wParam, lParam));

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_RDO_OST_OSM:
		case IDC_RDO_OST_OSP:
		case IDC_RDO_OST_CC:
		case IDC_RDO_OST_CV:
		case IDC_CHK_OST_FLOATING:
			funcDlgOST_Read(hDlg);
			break;

		case IDC_CHK_OST_PIN1:
		case IDC_CHK_OST_PIN2:
		case IDC_CHK_OST_PIN3:
		case IDC_CHK_OST_PIN4:
		case IDC_CHK_OST_PIN5:
		case IDC_CHK_OST_PIN6:
		case IDC_CHK_OST_PIN7:
		case IDC_CHK_OST_PIN8:
		case IDC_CHK_OST_PIN9:
		case IDC_CHK_OST_PIN10:
		case IDC_CHK_OST_PIN11:
		case IDC_CHK_OST_PIN12:
		case IDC_CHK_OST_PIN13:
		case IDC_CHK_OST_PIN14:
		case IDC_CHK_OST_PIN15:
		case IDC_CHK_OST_PIN16:
		case IDC_CHK_OST_PIN17:
		case IDC_CHK_OST_PIN18:
		case IDC_CHK_OST_PIN19:
		case IDC_CHK_OST_PIN20:
		case IDC_CHK_OST_PIN21:
		case IDC_CHK_OST_PIN22:
		case IDC_CHK_OST_PIN23:
		case IDC_CHK_OST_PIN24:
		case IDC_CHK_OST_PIN25:
		case IDC_CHK_OST_PIN26:
		case IDC_CHK_OST_PIN27:
		case IDC_CHK_OST_PIN28:
			funcDlgOST_Save(hDlg, wParam);
			break;

		case IDC_BTN_OST_TEST_START:
			funcDlgOSClear(hDlg);
			CreateThread(NULL, 0, ThreadOsTestSeq, 0, 0, 0);
			break;

		case IDC_BTN_OST_OPTION:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_OS_TEST_OPTION), hDlg, (DLGPROC)OSOptionDlgProc);
			break;

		case IDC_BTN_OST_SPEC:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_OS_TEST_SPEC), hDlg, (DLGPROC)OSSpecDlgProc);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

// O/S Test Option DIalog
void funcDlgOSO_Read(HWND hDlg) {
	int i;
	int nSleep;
	float fVolt;
	char strParaName[MAX_PATH] = "OSOption_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strValue[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSO_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSO_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_SLEEP, BM_GETCHECK, 0, 0))
		sprintf_s(strParaName, "OS_Sleep_");

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);
		if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_SLEEP, BM_GETCHECK, 0, 0)) {
			HVS_OS_Read_String("HVS_OS_SLEEP", strParaNameReal, "0", strValue, MAX_VALUE);
			nSleep = atoi(strValue);
			sprintf_s(strValue, "%d", nSleep);
			SetDlgItemText(hDlg, gui_edit_oso[i], strValue);
		}
		else {
			HVS_OS_Read_String("HVS_OS_OPTION", strParaNameReal, "0", strValue, MAX_VALUE);
			fVolt = (float)atof(strValue);
			sprintf_s(strValue, "%0.3f", fVolt);
			SetDlgItemText(hDlg, gui_edit_oso[i], strValue);
		}
	}
}

void funcDlgOSO_Save(HWND hDlg) {
	int i;
	char strParaName[MAX_PATH] = "OSOption_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strValue[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSO_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSO_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_SLEEP, BM_GETCHECK, 0, 0))
		sprintf_s(strParaName, "OS_Sleep_");

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		GetDlgItemText(hDlg, gui_edit_oso[i], strValue, MAX_VALUE);
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);

		if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_SLEEP, BM_GETCHECK, 0, 0))
			HVS_OS_Write_String("HVS_OS_SLEEP", strParaNameReal, strValue);
		else
			HVS_OS_Write_String("HVS_OS_OPTION", strParaNameReal, strValue);
	}
}

void funcDlgOSOInit(HWND hDlg) {
	CheckRadioButton(hDlg, IDC_RDO_OSO_OSM, IDC_RDO_OSO_OSP, IDC_RDO_OSO_OSM);
	CheckRadioButton(hDlg, IDC_RDO_OSO_CC, IDC_RDO_OSO_CV, IDC_RDO_OSO_CC);

	funcDlgOSO_Read(hDlg);
}

BOOL CALLBACK OSOptionDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam) {
	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgOSOInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_RDO_OSO_CC:
		case IDC_RDO_OSO_CV:
		case IDC_RDO_OSO_OSM:
		case IDC_RDO_OSO_OSP:
		case IDC_CHK_OSO_FLOATING:
		case IDC_CHK_OSO_SLEEP:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSO_SLEEP, BM_GETCHECK, 0, 0)) {
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_INPUT1, "Time");
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_INPUT2, "Time");
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_SOURCE, "Test Pin, Input Delay[ms]");
			}
			else {
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_INPUT1, "Input Source");
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_INPUT2, "Input Source");
				SetDlgItemText(hDlg, IDC_STATIC_OS_OPTION_SOURCE, "Test Pin, Input Source[uA]");
			}
			funcDlgOSO_Read(hDlg);
			break;

		case IDC_BTN_OSO_SAVE:
			funcDlgOSO_Save(hDlg);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

// O/S Test Spec DIalog
void funcDlgOSS_Read(HWND hDlg) {
	int i;
	float fVolt;
	char strParaName[MAX_PATH] = "OSSpec_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSS_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSS_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSS_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s_Lower%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_SPEC", strParaNameReal, "0", strVoltage, MAX_VALUE);
		fVolt = (float)atof(strVoltage);
		sprintf_s(strVoltage, "%0.3f", fVolt);
		SetDlgItemText(hDlg, gui_edit_oss_lower[i], strVoltage);
	}

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s_Upper%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_SPEC", strParaNameReal, "0", strVoltage, MAX_VALUE);
		fVolt = (float)atof(strVoltage);
		sprintf_s(strVoltage, "%0.3f", fVolt);
		SetDlgItemText(hDlg, gui_edit_oss_upper[i], strVoltage);
	}
}

void funcDlgOSS_Save(HWND hDlg) {
	int i;
	char strParaName[MAX_PATH] = "OSSpec_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSS_OSM, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_OSS_CC, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_OSS_FLOATING, BM_GETCHECK, 0, 0))
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		GetDlgItemText(hDlg, gui_edit_oss_lower[i], strVoltage, MAX_VALUE);
		wsprintf(strParaNameReal, "%s_Lower%d", strParaName, i + 1);
		HVS_OS_Write_String("HVS_OS_SPEC", strParaNameReal, strVoltage);
	}

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		GetDlgItemText(hDlg, gui_edit_oss_upper[i], strVoltage, MAX_VALUE);
		wsprintf(strParaNameReal, "%s_Upper%d", strParaName, i + 1);
		HVS_OS_Write_String("HVS_OS_SPEC", strParaNameReal, strVoltage);
	}
}

void funcDlgOSSInit(HWND hDlg) {
	CheckRadioButton(hDlg, IDC_RDO_OSS_OSM, IDC_RDO_OSS_OSP, IDC_RDO_OSS_OSM);
	CheckRadioButton(hDlg, IDC_RDO_OSS_CC, IDC_RDO_OSS_CV, IDC_RDO_OSS_CC);

	funcDlgOSS_Read(hDlg);
}

BOOL CALLBACK OSSpecDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam) {
	switch (msg)
	{
	case WM_INITDIALOG:
		funcDlgOSSInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_RDO_OSS_CC:
		case IDC_RDO_OSS_CV:
		case IDC_RDO_OSS_OSM:
		case IDC_RDO_OSS_OSP:
		case IDC_CHK_OSS_FLOATING:
			funcDlgOSS_Read(hDlg);
			break;

		case IDC_BTN_OSS_SAVE:
			funcDlgOSS_Save(hDlg);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

// INI File
BOOL HVS_OS_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize) {
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;

	nSensorType = gnCurrentSensorNo;
	wsprintf(filedir, "%s\\Ref\\%s\\HVS_OS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	BOOL bresult = GetPrivateProfileString(lpAppName, lpKey, lpDefault, lpReturn, nSize, filedir);
	return bresult;
}

BOOL HVS_OS_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str) {
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;

	nSensorType = gnCurrentSensorNo;
	wsprintf(filedir, "%s\\Ref\\%s\\HVS_OS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	BOOL bresult = WritePrivateProfileString(lpAppName, lpKey, str, filedir);
	return bresult;
}

BOOL OnTestSequence_OS(HWND hDlg, BOOL bP_M, BOOL bC_V, BOOL bC_F, char* pFilePath) {
	int i;
	float	fMeasuredVoltage = 0.0;
	char	strVoltage[MAX_VALUE] = { 0 };
	BOOL	bRetVal = TRUE;

	gClsOtResult.ReadIniOSTestSource(bP_M, bC_V, bC_F);
	gClsOtResult.ReadIniOSTestSpec(bP_M, bC_V, bC_F);
	gClsOtResult.ReadIniOSTestChkbox(bP_M, bC_V, bC_F);
	gClsOtResult.ReadIniOSTestSleep();
	gClsOtResult.InitMeasuredVals();

	// Enable O/S Mode
	bRetVal &= CHT_SEN_ExtPower(gnDeviceIndex, TRUE);
	pSleep(100);
	bRetVal &= CHT_I2C_OS_Reset(gnDeviceIndex);
	bRetVal &= CHT_OSTest_StartM(gnDeviceIndex, bP_M, bC_V, bC_F);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		if (gClsOtResult.GetOSTestChkbox(i)) {
			// O/S Test Sequence
			bRetVal &= CHT_OSTest_UnitPinM(gnDeviceIndex, i + 1, gClsOtResult.GetOSTestSource(i), 3, &fMeasuredVoltage, gClsOtResult.GetOSTestSleep(i));
			gClsOtResult.SetOSTestMeasured(i, fMeasuredVoltage);
			sprintf_s(strVoltage, "%0.3f", fMeasuredVoltage);
			SetDlgItemText(hDlg, gui_edit_ost[i], strVoltage);

			// Checking Measured Values with Spec
			if (fMeasuredVoltage > gClsOtResult.GetOSTestSpecUpper(i)) {
				if (bP_M == DCR_OSTEST_MINUS)
				{
					gClsOtResult.SetOSTestResult(i, OS_RESULT_SHORT);
					ListOut_OSTEST("[%d]%0.3f : Short", i + 1, fMeasuredVoltage);
				}
				else
				{
					gClsOtResult.SetOSTestResult(i, OS_RESULT_OPEN);
					ListOut_OSTEST("[%d]%0.3f : Open", i + 1, fMeasuredVoltage);
				}
			}
			else if (fMeasuredVoltage < gClsOtResult.GetOSTestSpecLower(i)) {
				if (bP_M == DCR_OSTEST_MINUS)
				{
					gClsOtResult.SetOSTestResult(i, OS_RESULT_OPEN);
					ListOut_OSTEST("[%d]%0.3f : Open", i + 1, fMeasuredVoltage);
				}
				else
				{
					gClsOtResult.SetOSTestResult(i, OS_RESULT_SHORT);
					ListOut_OSTEST("[%d]%0.3f : Short", i + 1, fMeasuredVoltage);
				}
			}
			else {
				gClsOtResult.SetOSTestResult(i, OS_RESULT_PASS);
				ListOut_OSTEST("[%d]%0.3f : PASS", i + 1, fMeasuredVoltage);
			}
		}
		else {
			gClsOtResult.SetOSTestMeasured(i, 0);
			gClsOtResult.SetOSTestResult(i, OS_RESULT_PASS);
		}
	}
	// Disable O/S Mode (= Enable Back to Image Mode)
	bRetVal &= CHT_OSTest_End(gnDeviceIndex);
	bRetVal &= CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
	pSleep(100);

	// Test Log Save
	gClsOtResult.SaveLogTestResult(bP_M, bC_V, bC_F, pFilePath);
	return bRetVal;
}

DWORD WINAPI ThreadOsTestSeq(LPVOID Temp) {
	BOOL bOS_PlusMinus = FALSE;
	BOOL bOS_SourceType = FALSE;
	BOOL bOS_Floating = FALSE;

	if (BST_CHECKED == SendDlgItemMessage(ghOsTestDlg, IDC_CHK_OST_MODE_ENB, BM_GETCHECK, 0, 0))	// OS Test mode : GPIO(OS)_0 : LOW, GPIO(OS)_1 --> HIGH
	{
		if (!CHT_GPIOWrite_OS(gnDeviceIndex, 0, 0))
			ListOut_OSTEST("Fail : GPIO_OS Write");
		else
			ListOut_OSTEST("GPIO_OS_0 : LOW");

		if (!CHT_GPIOWrite_OS(gnDeviceIndex, 1, 1))
			ListOut_OSTEST("Fail : GPIO_OS Write");
		else
			ListOut_OSTEST("GPIO_OS_1 : HIGH");

		ListOut_OSTEST("OS Test Mode Enb");
	}

	// Button Disable During Thread
	EnableWindow(GetDlgItem(ghOsTestDlg, IDC_BTN_OST_TEST_START), FALSE);

	if (BST_CHECKED == SendDlgItemMessage(ghOsTestDlg, IDC_RDO_OST_OSM, BM_GETCHECK, 0, 0))
		bOS_PlusMinus = (BOOL)DCR_OSTEST_MINUS;
	else
		bOS_PlusMinus = (BOOL)DCR_OSTEST_PLUS;

	if (BST_CHECKED == SendDlgItemMessage(ghOsTestDlg, IDC_RDO_OST_CC, BM_GETCHECK, 0, 0))
		bOS_SourceType = (BOOL)DCR_SOURCE_CC;
	else
		bOS_SourceType = (BOOL)DCR_SOURCE_CV;

	if (BST_CHECKED == SendDlgItemMessage(ghOsTestDlg, IDC_CHK_OST_FLOATING, BM_GETCHECK, 0, 0))
		bOS_Floating = (BOOL)FLOAT_MODE;
	else
		bOS_Floating = (BOOL)NON_FLOAT_MODE;

	// O/S Test Sequence
	OnTestSequence_OS(ghOsTestDlg, bOS_PlusMinus, bOS_SourceType, bOS_Floating);
	
	// OG GPIO Control : Image Test Mode(default)
	for (int i = 0; i < 2; i++)
	{
		if (!CHT_GPIOWrite_OS(gnDeviceIndex, i, 0))
			ListOut_OSTEST("Fail : GPIO_OS Write");
	}

	// Button Enable After Ending Thread
	EnableWindow(GetDlgItem(ghOsTestDlg, IDC_BTN_OST_TEST_START), TRUE);
	return TRUE;
}

void COSTestResult::ReadIniOSTestChkbox(BOOL bP_M, BOOL bC_V, BOOL bC_F) {
	int i;
	char strParaName[MAX_PATH] = "OS_TestPin_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (bP_M == DCR_OSTEST_MINUS)
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (bC_V == DCR_SOURCE_CC)
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (bC_F == FLOAT_MODE)
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_TEST", strParaNameReal, "0", strVoltage, MAX_VALUE);

		if (strcmp(strVoltage, "1") == 0)
			m_bOSChkbox[i] = TRUE;
		else
			m_bOSChkbox[i] = FALSE;
	}
}

void COSTestResult::ReadIniOSTestSpec(BOOL bP_M, BOOL bC_V, BOOL bC_F) {
	int i;
	char strParaName[MAX_PATH] = "OSSpec_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (bP_M == DCR_OSTEST_MINUS)
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (bC_V == DCR_SOURCE_CC)
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (bC_F == FLOAT_MODE)
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s_Lower%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_SPEC", strParaNameReal, "0", strVoltage, MAX_VALUE);
		m_fOSSpec[0][i] = (float)atof(strVoltage);
	}

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s_Upper%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_SPEC", strParaNameReal, "0", strVoltage, MAX_VALUE);
		m_fOSSpec[1][i] = (float)atof(strVoltage);
	}
}

void COSTestResult::ReadIniOSTestSource(BOOL bP_M, BOOL bC_V, BOOL bC_F) {
	int i;
	char strParaName[MAX_PATH] = "OSOption_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strVoltage[MAX_VALUE] = { 0 };

	if (bP_M == DCR_OSTEST_MINUS)
		strcat_s(strParaName, OS_STR_DIRECTION_M);
	else
		strcat_s(strParaName, OS_STR_DIRECTION_P);

	if (bC_V == DCR_SOURCE_CC)
		strcat_s(strParaName, OS_STR_TEST_CC);
	else
		strcat_s(strParaName, OS_STR_TEST_CV);

	if (bC_F == FLOAT_MODE)
		strcat_s(strParaName, OS_STR_TEST_FLOAT);
	else
		strcat_s(strParaName, OS_STR_TEST_COMMON);

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_OPTION", strParaNameReal, "0", strVoltage, MAX_VALUE);
		m_fOSSource[i] = (float)atof(strVoltage);
	}
}

void COSTestResult::ReadIniOSTestSleep() {
	int i;
	char strParaName[MAX_PATH] = "OS_Sleep_";
	char strParaNameReal[MAX_PATH] = { 0 };
	char strSleep[MAX_VALUE] = { 0 };

	for (i = 0; i < MAX_OS_TEST_PIN; i++) {
		wsprintf(strParaNameReal, "%s%d", strParaName, i + 1);
		HVS_OS_Read_String("HVS_OS_SLEEP", strParaNameReal, "0", strSleep, MAX_VALUE);
		m_nSleep[i] = atoi(strSleep);
	}
}

void COSTestResult::InitMeasuredVals() {
	memset(m_fOSMeasured, 0, sizeof(m_fOSMeasured));
	memset(m_nPass, OS_RESULT_PASS, sizeof(m_nPass));
}

float COSTestResult::GetOSTestSpecLower(int nPinNo) {
	return m_fOSSpec[0][nPinNo];
}

float COSTestResult::GetOSTestSpecUpper(int nPinNo) {
	return m_fOSSpec[1][nPinNo];
}

float COSTestResult::GetOSTestSource(int nPinNo) {
	return m_fOSSource[nPinNo];
}

BOOL COSTestResult::GetOSTestSleep(int nPinNo) {
	return m_nSleep[nPinNo];
}

BOOL COSTestResult::GetOSTestChkbox(int nPinNo) {
	return m_bOSChkbox[nPinNo];
}

void COSTestResult::SetOSTestMeasured(int nPinNo, float fMeasured) {
	m_fOSMeasured[nPinNo] = fMeasured;
}

void COSTestResult::SetOSTestResult(int nPinNo, int nResult) {
	m_nPass[nPinNo] = nResult;
}

int	COSTestResult::GetOSTestResult(int nPinNo) {
	return m_nPass[nPinNo];
}

void COSTestResult::SaveLogTestResult(BOOL bP_M, BOOL bC_V, BOOL bC_F, char* pFilePath) {
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	long	lFileLength = 0;
	int		i;
	SYSTEMTIME		sysTime;

	sprintf_s(strFilePath, "%s\\Bin", gRootDir);
	CreateDirectory(strFilePath, NULL);

	if (pFilePath == NULL)	sprintf_s(strFilePath, "%s\\Bin\\OS_Test_Result(%s_%s_%s).csv", gRootDir, bC_V == DCR_SOURCE_CC ? "CC" : "CV", bP_M == DCR_OSTEST_MINUS ? "M" : "P", bC_F == FLOAT_MODE ? "Float" : "Common");
	else					sprintf_s(strFilePath, "%s\\OS_Test_Result(%s_%s_%s).csv", pFilePath, bC_V == DCR_SOURCE_CC ? "CC" : "CV", bP_M == DCR_OSTEST_MINUS ? "M" : "P", bC_F == FLOAT_MODE ? "Float" : "Common");

	if (!fopen_s(&fpLogFile, strFilePath, "a+")) {
		fseek(fpLogFile, 0, SEEK_END);
		lFileLength = ftell(fpLogFile);
		if (lFileLength < 2) {
			fprintf_s(fpLogFile, "Time,OS_Type,OS_Direction,OS_Mode,");
			for (i = 0; i < MAX_OS_TEST_PIN; i++)
				fprintf_s(fpLogFile, "Pin%d_Source,", i + 1);
			for (i = 0; i < MAX_OS_TEST_PIN; i++)
				fprintf_s(fpLogFile, "Pin%d_Measured,", i + 1);
			for (i = 0; i < MAX_OS_TEST_PIN; i++)
				fprintf_s(fpLogFile, "Pin%d_Result,", i + 1);
			fprintf_s(fpLogFile, "\n");
		}

		GetLocalTime(&sysTime);
		fprintf_s(fpLogFile, "[%02d.%02d.%02d_%02d:%02d:%02d],", sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

		if (bC_V == DCR_SOURCE_CC)
			fprintf_s(fpLogFile, "CC,");
		else
			fprintf_s(fpLogFile, "CV,");

		if (bP_M == DCR_OSTEST_MINUS)
			fprintf_s(fpLogFile, "-,");
		else
			fprintf_s(fpLogFile, "+,");

		if (bC_F == FLOAT_MODE)
			fprintf_s(fpLogFile, "Float,");
		else
			fprintf_s(fpLogFile, "Common,");

		for (i = 0; i < MAX_OS_TEST_PIN; i++)
			fprintf_s(fpLogFile, "%.3f,", m_fOSSource[i]);
		for (i = 0; i < MAX_OS_TEST_PIN; i++)
			fprintf_s(fpLogFile, "%.3f,", m_fOSMeasured[i]);
		for (i = 0; i < MAX_OS_TEST_PIN; i++) {
			if (m_nPass[i] == OS_RESULT_PASS)
				fprintf_s(fpLogFile, "Pass,");
			else if (m_nPass[i] == OS_RESULT_SHORT)
				fprintf_s(fpLogFile, "Short,");
			else if (m_nPass[i] == OS_RESULT_OPEN)
				fprintf_s(fpLogFile, "Open,");
			else
				fprintf_s(fpLogFile, "-,");
		}

		fprintf_s(fpLogFile, "\n");
		fclose(fpLogFile);
	}
}