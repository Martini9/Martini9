#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<direct.h>
#include	"resource.h"
#include	"dlgAgingTest.h"
#include	"main.h"
#include	"dlgOSTest.h"


#define		BITERROR_POS_X			0
#define		BITERROR_POS_Y			1
#define		BITERROR_COUNT			2
#define		PATTERN_IMAGE_CMP_CNT	10
#define		GIS_IMG_CAPTRUE_CNT_MAX	64
#define		REAL_IMAGE_CNT			5
#define		MAX_GETFRAME_SINGLE		1
#define		PN9_PATTERN				0
#define		COLORBAR_PATTERN		1
#define		GRADATION_PATTERN		2
#define		GIS_GLP_SIZE_H			384

enum {
	FAIL_DP,
	FAIL_PWR,
	FAIL_MCLK,
	FAIL_ENB_RESET,
	FAIL_REG_I2C,
	FAIL_LINK_TRAIN,
	FAIL_RESOLUTION,
	FAIL_LVDS_START,
	FAIL_I2C_SET,
	FAIL_OS_TEST,
	FAIL_CAPTURE,
	FAIL_BITERROR
};

BOOL gbAgingTestSeqRun = FALSE;
HWND ghAgingDlg;
char gstrPatternName_PN9[MAX_AGING][MAX_PATH];
char gstrPatternName_Color[MAX_AGING][MAX_PATH];

CAgingTestResult gClsAtResult;

//std::string gstrSelectedMultiHeader = "None";

void CAgingTestResult::SetCurrentTestNo(int nTestNo)
{
	m_nCurrentTestNo = nTestNo;
}

void CAgingTestResult::SetCurrentAgingNo(int nAgingNo)
{
	m_nCurrentAgingNo = nAgingNo;
}

void CAgingTestResult::SetCurrentImageNo(int nImageNo)
{
	m_nCurrentImageNo = nImageNo;
}

int	CAgingTestResult::GetCurrentTestNo()
{
	return m_nCurrentTestNo;
}

int CAgingTestResult::GetCurrentAgingNo()
{
	return m_nCurrentAgingNo;
}

int CAgingTestResult::GetCurrentImageNo()
{
	return m_nCurrentImageNo;
}

void CAgingTestResult::ClearAgingFailCnt()
{
	int i;
	for (i = 0; i < MAX_AGING; i++)
		memset(m_nAgingFailCnt[i], 0, sizeof(m_nAgingFailCnt[i]));
}

void CAgingTestResult::CopySelectedComboText(HWND hDlg, int ncCmbId, char* pGetCmbTxt)
{
	// 콤보박스 핸들 얻기
	HWND hCombo = GetDlgItem(hDlg, ncCmbId);
	if (!hCombo) {
		pGetCmbTxt[0] = '\0';
		return;
	}

	// 1) 선택된 인덱스
	LRESULT idx = SendMessageA(hCombo, CB_GETCURSEL, 0, 0);
	if (idx == CB_ERR) {
		pGetCmbTxt[0] = '\0';
		return;
	}

	// 2) 텍스트 길이(종료 널문자 제외)
	int len = (int)SendMessageA(hCombo, CB_GETLBTEXTLEN, idx, 0);
	if (len <= 0) {
		pGetCmbTxt[0] = '\0';
		return;
	}

	// 3) 텍스트 복사 (널문자 포함)
	SendMessageA(
		hCombo,
		CB_GETLBTEXT,
		idx,
		reinterpret_cast<LPARAM>(pGetCmbTxt)
	);

	// 4) 끝에 ".ini"가 붙어 있으면 제거
	size_t slen = std::strlen(pGetCmbTxt);
	if (slen > 4 && std::strcmp(pGetCmbTxt + slen - 4, ".ini") == 0) {
		pGetCmbTxt[slen - 4] = '\0';
	}
}

void CAgingTestResult::AddAgingFailCnt(int nAgingNo, int nSensorOn, BOOL bAgingCapture, int nAgingBitError)
{
	int nFail = 0;

	if (nSensorOn != TRUE)
	{
		if (nSensorOn == -1)			nFail = FAIL_DP;
		else if (nSensorOn == -2)	nFail = FAIL_PWR;
		else if (nSensorOn == -3)	nFail = FAIL_MCLK;
		else if (nSensorOn == -4)	nFail = FAIL_ENB_RESET;
		else if (nSensorOn == -5)	nFail = FAIL_REG_I2C;
		else if (nSensorOn == -6)	nFail = FAIL_LINK_TRAIN;
		else if (nSensorOn == -7)	nFail = FAIL_RESOLUTION;
		else if (nSensorOn == -8)	nFail = FAIL_LVDS_START;
		else if (nSensorOn == -9)	nFail = FAIL_I2C_SET;
		else if (nSensorOn == -10)	nFail = FAIL_OS_TEST;

		m_nAgingFailCnt[nAgingNo - 1][nFail]++;
	}
	else if (!bAgingCapture || nAgingBitError > 0)
	{
		if (!bAgingCapture)			nFail = FAIL_CAPTURE;
		else 						nFail = FAIL_BITERROR;

		m_nAgingFailCnt[nAgingNo - 1][nFail]++;
	}
	else
		return;
}

int	CAgingTestResult::GetAgingFailCnt(int nAgingNo, int nFailType)
{
	if (nAgingNo < 0 || nAgingNo >= MAX_AGING || nFailType < 0 || nFailType >= MAX_FAIL_TYPE)
		return -1;
	else
		return m_nAgingFailCnt[nAgingNo][nFailType];
}

void funcUpdateUI_AT(HWND hDlg)
{
	int nValue;

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 1);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT1, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 1);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME1, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 2);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT2, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 2);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME2, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 3);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT3, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 3);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME3, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 4);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT4, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 4);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME4, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 5);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT5, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 5);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME5, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 6);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT6, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 6);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME6, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 7);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT7, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 7);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME7, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 8);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT8, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 8);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME8, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 9);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT9, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 9);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME9, nValue, FALSE);

	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", 0, 10);
	SetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT10, nValue, FALSE);
	nValue = HVS_Header_Read_Int("AGING_SET", "HVS_AGING_FRAME_SKP", 0, 10);
	SetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME10, nValue, FALSE);
}

int funcLastSelectSensorRead_AT(int nSensorCnt, int nAgingNo)
{
	int SelectMode = 0;
	char strFileName[MAX_PATH] = { 0 };
	char strSectionName[MAX_PATH] = { 0 };

	wsprintf(strSectionName, "HVS_Sensor_Aging%d", nAgingNo + 1);
	HVS_Option_Read_String("HVS_SENSOR", strSectionName, "0", strFileName, MAX_PATH);

	for (int i = 0; i < nSensorCnt; i++)
	{
		if (!strcmp(strFileName, gSensorName.Sensor_Unit[i].szSensorName))
		{
			SelectMode = i;
			break;
		}
	}

	return SelectMode;
}

void funcGetMultiSensorHeaderIni_AT(HWND hDlg, int nComboID, int nCurrentSensorNo)
{
	char strNoMultiSensor[32] = "None";
	char strFolderPath[MAX_PATH] = { 0 };
	char strFileName[MAX_PATH] = { 0 };
	int nIndex = 0;
	BOOL bSelected = FALSE;

	wsprintf(strFolderPath, "%s\\Ref\\%s", gRootDir, gSensorName.Sensor_Unit[nCurrentSensorNo].szSensorName);
	std::string strSelectedSingleIni = gSensorName.Sensor_Unit[nCurrentSensorNo].szSensorName;
	strSelectedSingleIni += ".ini";
	std::vector<std::string> v_strExclude = { "HVS_Header.ini", strSelectedSingleIni };

	auto vecStrFiles = funcGetFileList(strFolderPath, v_strExclude);

	SendMessage(GetDlgItem(hDlg, nComboID), CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(hDlg, nComboID, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)strNoMultiSensor);
	for (const auto& filename : vecStrFiles) {
		SendDlgItemMessage(hDlg, nComboID, CB_ADDSTRING, 0, (LPARAM)filename.c_str());
		nIndex++;

		if (bSelected != TRUE && strcmp(strFileName, filename.c_str()) == 0) {
			SendDlgItemMessage(hDlg, nComboID, CB_SETCURSEL, nIndex, 0);
			bSelected = TRUE;
		}
	}

	if(bSelected != TRUE)
		SendDlgItemMessage(hDlg, nComboID, CB_SETCURSEL, 0, 0);
}

void funcDlgATInit(HWND hDlg)
{
	int i;
	int nComboID, nComboMultiID, nEdtPatternWaitID, nEdtSkipFrameID;
	char strHeaderName[128];
	
	// Sensor Select COMBOBOX Initialize
	for (i = 0; i < gSensorName.iSenCount; i++)
	{
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET1, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET2, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET3, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET4, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET5, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET6, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET7, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET8, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET9, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
		SendDlgItemMessage(hDlg, IDC_CMB_AT_SENSOR_SET10, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
	}
	for (i = 0; i < MAX_AGING; i++)
	{
		nComboID = IDC_CMB_AT_SENSOR_SET1 + i;
		nComboMultiID = IDC_CMB_AT_MULTI_SENSOR_SET1 + i;
		nEdtPatternWaitID = IDC_EDT_AT_PATTERN_WAIT1 + i;
		nEdtSkipFrameID = IDC_EDT_AT_SKIP_FRAME1 + i;

		gnAgingSensorNo[i] = funcLastSelectSensorRead_AT(gSensorName.iSenCount, i);
		SendDlgItemMessage(hDlg, nComboID, CB_SETCURSEL, gnAgingSensorNo[i], 0L);
		funcGetMultiSensorHeaderIni_AT(hDlg, nComboMultiID, gnAgingSensorNo[i]);
		GetDlgItemText(hDlg, nComboMultiID, strHeaderName, sizeof(strHeaderName));
		gstrAgingHeader[i] = strHeaderName;

		EnableWindow(GetDlgItem(hDlg, nComboID), FALSE);
		EnableWindow(GetDlgItem(hDlg, nComboMultiID), FALSE);
		EnableWindow(GetDlgItem(hDlg, nEdtPatternWaitID), FALSE);
		EnableWindow(GetDlgItem(hDlg, nEdtSkipFrameID), FALSE);
	}

	SetDlgItemInt(hDlg, IDC_EDT_AT_TEST_CNT, 100, FALSE);
	CheckDlgButton(hDlg, IDC_CHECK_AT_PN9_PATTERN, TRUE);
	CheckDlgButton(hDlg, IDC_CHECK_AT_COLOR_PATTERN, TRUE);

	funcUpdateUI_AT(hDlg);
}

void SelectPatternImage(HWND hDlg, int nAgingNo)
{
	OPENFILENAME	 SFN;
	char			 lpstrFile[MAX_PATH] = { 0 };
	char			 SaveFileMessage[MAX_PATH] = { 0 };
	FILE* fp;

	memset(&SFN, 0, sizeof(OPENFILENAME));
	SFN.lStructSize = sizeof(OPENFILENAME);
	SFN.hwndOwner = hDlg;
	SFN.lpstrFilter = "raw file(*.raw)\0*.raw\0";
	SFN.lpstrFile = lpstrFile;
	SFN.nMaxFile = MAX_PATH;

	SFN.lpstrTitle = "Select the [PN9] pattern image for this setting file";
	if (GetOpenFileName(&SFN))
	{
		lstrcpy(gstrPatternName_PN9[nAgingNo], lpstrFile);
		ListOut("No%d_PN9 : %s", nAgingNo, gstrPatternName_PN9[nAgingNo]);
	}

	SFN.lpstrTitle = "Select the [Color] pattern image for this setting file";
	if (GetOpenFileName(&SFN))
	{
		lstrcpy(gstrPatternName_Color[nAgingNo], lpstrFile);
		ListOut("No%d_Color : %s", nAgingNo, gstrPatternName_Color[nAgingNo]);
	}
}

BOOL CALLBACK AgingTestDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	int nAgingSetPnt = 0;
	int nDlgItemID[4] = { 0 };
	char strSectionName[MAX_PATH] = { 0 };

	switch (msg)
	{
	case WM_INITDIALOG:
		ghAgingDlg = hDlg;
		funcDlgATInit(hDlg);
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDC_CHK_AT_SENSOR_SET1:
		case IDC_CHK_AT_SENSOR_SET2:
		case IDC_CHK_AT_SENSOR_SET3:
		case IDC_CHK_AT_SENSOR_SET4:
		case IDC_CHK_AT_SENSOR_SET5:
		case IDC_CHK_AT_SENSOR_SET6:
		case IDC_CHK_AT_SENSOR_SET7:
		case IDC_CHK_AT_SENSOR_SET8:
		case IDC_CHK_AT_SENSOR_SET9:
		case IDC_CHK_AT_SENSOR_SET10:
			nAgingSetPnt = (int)(LOWORD(wParam) - IDC_CHK_AT_SENSOR_SET1);
			nDlgItemID[0] = IDC_CMB_AT_SENSOR_SET1 + nAgingSetPnt;
			nDlgItemID[1] = IDC_EDT_AT_PATTERN_WAIT1 + nAgingSetPnt;
			nDlgItemID[2] = IDC_EDT_AT_SKIP_FRAME1 + nAgingSetPnt;
			nDlgItemID[3] = IDC_CMB_AT_MULTI_SENSOR_SET1 + nAgingSetPnt;
		
			if (BST_CHECKED == SendDlgItemMessage(hDlg, LOWORD(wParam), BM_GETCHECK, 0, 0))
			{
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[0]), TRUE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[1]), TRUE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[2]), TRUE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[3]), TRUE);
			}
			else
			{
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[0]), FALSE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[1]), FALSE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[2]), FALSE);
				EnableWindow(GetDlgItem(hDlg, nDlgItemID[3]), FALSE);
			}
			break;

		case IDC_CMB_AT_SENSOR_SET1:
		case IDC_CMB_AT_SENSOR_SET2:
		case IDC_CMB_AT_SENSOR_SET3:
		case IDC_CMB_AT_SENSOR_SET4:
		case IDC_CMB_AT_SENSOR_SET5:
		case IDC_CMB_AT_SENSOR_SET6:
		case IDC_CMB_AT_SENSOR_SET7:
		case IDC_CMB_AT_SENSOR_SET8:
		case IDC_CMB_AT_SENSOR_SET9:
		case IDC_CMB_AT_SENSOR_SET10:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				nAgingSetPnt = (int)(LOWORD(wParam) - IDC_CMB_AT_SENSOR_SET1);
				gnAgingSensorNo[nAgingSetPnt] = (int)SendDlgItemMessage(hDlg, LOWORD(wParam), CB_GETCURSEL, 0, 0L);
				wsprintf(strSectionName, "HVS_Sensor_Aging%d", nAgingSetPnt + 1);
				HVS_Option_Write_String("HVS_SENSOR", strSectionName, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingSetPnt]].szSensorName);
				funcGetMultiSensorHeaderIni_AT(hDlg, IDC_CMB_AT_MULTI_SENSOR_SET1 + nAgingSetPnt, gnAgingSensorNo[nAgingSetPnt]);
				funcUpdateUI_AT(hDlg);
			}
			break;

		case IDC_CMB_AT_MULTI_SENSOR_SET1:
		case IDC_CMB_AT_MULTI_SENSOR_SET2:
		case IDC_CMB_AT_MULTI_SENSOR_SET3:
		case IDC_CMB_AT_MULTI_SENSOR_SET4:
		case IDC_CMB_AT_MULTI_SENSOR_SET5:
		case IDC_CMB_AT_MULTI_SENSOR_SET6:
		case IDC_CMB_AT_MULTI_SENSOR_SET7:
		case IDC_CMB_AT_MULTI_SENSOR_SET8:
		case IDC_CMB_AT_MULTI_SENSOR_SET9:
		case IDC_CMB_AT_MULTI_SENSOR_SET10:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				nAgingSetPnt = (int)(LOWORD(wParam) - IDC_CMB_AT_MULTI_SENSOR_SET1);
				HWND hCombo = GetDlgItem(hDlg, IDC_CMB_AT_MULTI_SENSOR_SET1 + nAgingSetPnt);
				gstrAgingHeader[nAgingSetPnt] = funcGetSelectedComboText(hCombo);
				funcUpdateUI_AT(hDlg);
			}
			break;

		case IDC_CHK_AT_UNIQUE_PATTERN1:
		case IDC_CHK_AT_UNIQUE_PATTERN2:
		case IDC_CHK_AT_UNIQUE_PATTERN3:
		case IDC_CHK_AT_UNIQUE_PATTERN4:
		case IDC_CHK_AT_UNIQUE_PATTERN5:
		case IDC_CHK_AT_UNIQUE_PATTERN6:
		case IDC_CHK_AT_UNIQUE_PATTERN7:
		case IDC_CHK_AT_UNIQUE_PATTERN8:
		case IDC_CHK_AT_UNIQUE_PATTERN9:
		case IDC_CHK_AT_UNIQUE_PATTERN10:
			nAgingSetPnt = (int)(LOWORD(wParam) - IDC_CHK_AT_UNIQUE_PATTERN1);
			if (BST_CHECKED == SendDlgItemMessage(hDlg, LOWORD(wParam), BM_GETCHECK, 0, 0))
				SelectPatternImage(hDlg, nAgingSetPnt);
			break;

		case IDC_CHK_AT_TEST_START:
		{
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_TEST_START, BM_GETCHECK, 0, 0))
			{
				if(BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHECK_AT_GIS_GLP, BM_GETCHECK, 0, 0))
					CreateThread(NULL, 0, ThreadAgingGisSeq, 0, 0, 0);
				else
					CreateThread(NULL, 0, ThreadAgingSeq, 0, 0, 0);
			}
			else
				gbAgingTestSeqRun = FALSE;
		}
			break;

		case IDC_BTN_AT_INIT_SETTING:
			funcUpdateUI_AT(hDlg);
			break;

		case IDC_BTN_AT_SAVE_SETTING:
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET1, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT1, 0, FALSE), 1);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME1, 0, FALSE), 1);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET2, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT2, 0, FALSE), 2);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME2, 0, FALSE), 2);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET3, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT3, 0, FALSE), 3);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME3, 0, FALSE), 3);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET4, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT4, 0, FALSE), 4);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME4, 0, FALSE), 4);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET5, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT5, 0, FALSE), 5);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME5, 0, FALSE), 5);
			}

			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET6, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT6, 0, FALSE), 6);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME6, 0, FALSE), 6);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET7, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT7, 0, FALSE), 7);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME7, 0, FALSE), 7);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET8, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT8, 0, FALSE), 8);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME8, 0, FALSE), 8);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET9, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT9, 0, FALSE), 9);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME9, 0, FALSE), 9);
			}
			if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_CHK_AT_SENSOR_SET10, BM_GETCHECK, 0, 0))
			{
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_PATTERN_SLP", GetDlgItemInt(hDlg, IDC_EDT_AT_PATTERN_WAIT10, 0, FALSE), 10);
				HVS_Header_Write_Int("AGING_SET", "HVS_AGING_FRAME_SKP", GetDlgItemInt(hDlg, IDC_EDT_AT_SKIP_FRAME10, 0, FALSE), 10);
			}

			funcUpdateUI_AT(hDlg);
			break;
		}
		break;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

BOOL funcLoadPatternRawFile(BYTE* pBuffer, int nType, int nAgingNo)
{
	FILE* fpRawFile;
	char	strFilePath[MAX_PATH] = { 0 };
	DWORD	dwFileSize;
	int nIDC_PATTERN_CHECK[MAX_AGING] = { IDC_CHK_AT_UNIQUE_PATTERN1,IDC_CHK_AT_UNIQUE_PATTERN2,IDC_CHK_AT_UNIQUE_PATTERN3,IDC_CHK_AT_UNIQUE_PATTERN4,IDC_CHK_AT_UNIQUE_PATTERN5,IDC_CHK_AT_UNIQUE_PATTERN6,IDC_CHK_AT_UNIQUE_PATTERN7,IDC_CHK_AT_UNIQUE_PATTERN8,IDC_CHK_AT_UNIQUE_PATTERN9,IDC_CHK_AT_UNIQUE_PATTERN10};

	if (nType == PN9_PATTERN)
	{
		// Load PN9 Pattern Raw File

		if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, nIDC_PATTERN_CHECK[nAgingNo - 1], BM_GETCHECK, 0, 0))
			memcpy(strFilePath, gstrPatternName_PN9[nAgingNo - 1], sizeof(strFilePath));
		else {
			if (gstrAgingHeader[nAgingNo - 1] == "None")
				sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName);
			else
				sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}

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

		if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, nIDC_PATTERN_CHECK[nAgingNo - 1], BM_GETCHECK, 0, 0))
			memcpy(strFilePath, gstrPatternName_Color[nAgingNo - 1], sizeof(strFilePath));
		else {
			if (gstrAgingHeader[nAgingNo - 1] == "None")
				sprintf_s(strFilePath, "%s\\ref\\%s\\Color_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName);
			else
				sprintf_s(strFilePath, "%s\\ref\\%s\\Color_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}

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

		if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, nIDC_PATTERN_CHECK[nAgingNo - 1], BM_GETCHECK, 0, 0))
			memcpy(strFilePath, gstrPatternName_Color[nAgingNo - 1], sizeof(strFilePath));
		else {
			if (gstrAgingHeader[nAgingNo - 1] == "None")
				sprintf_s(strFilePath, "%s\\ref\\%s\\Gradation_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName);
			else
				sprintf_s(strFilePath, "%s\\ref\\%s\\Gradation_pattern_%d_%d.raw", gRootDir, gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}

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

	return TRUE;
}

BOOL funcSaveBitErrorRawFile(char* pstrPath, BYTE* pBuffer, int nAgingNo, int nTestCnt, int nImageNo)
{
	FILE* fpRawFile;
	char	strFilePath[MAX_PATH] = { 0 };

	sprintf_s(strFilePath, "%s\\BitError_T%d_%d_%d.raw", pstrPath, nAgingNo, nTestCnt, nImageNo);
	if (fopen_s(&fpRawFile, strFilePath, "wb"))
	{
		ListOut("Fail : Save Raw File Path Open Error");
		return FALSE;
	}

	if (gClsCheetahBdCnt.GetDataFormat() == 8)
		fwrite(pBuffer, sizeof(char), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fpRawFile);
	else if (gClsCheetahBdCnt.GetDataFormat() == 10 || gClsCheetahBdCnt.GetDataFormat() == 12)
		fwrite(pBuffer, sizeof(WORD), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fpRawFile);

	fclose(fpRawFile);

	return TRUE;
}

void funcSaveAgingLogData(char* pstrPath, int (*pnBitError)[PATTERN_IMAGE_CMP_CNT + (3 * REAL_IMAGE_CNT)], BOOL* pbCapture, int nAgingNo, int nTestCnt, int nSensorOn)
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	long	lFileLength = 0;
	int		i, nErrorCnt, nImageCnt;
	SYSTEMTIME	 sysTime;

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_REAL_IMAGE_CHECK, BM_GETCHECK, 0, 0))
		nImageCnt = PATTERN_IMAGE_CMP_CNT + (3 * REAL_IMAGE_CNT);
	else
		nImageCnt = PATTERN_IMAGE_CMP_CNT;

	sprintf_s(strFilePath, "%s\\BitErrorResult%d.csv", pstrPath, nAgingNo);
	if (!fopen_s(&fpLogFile, strFilePath, "a+"))
	{
		fseek(fpLogFile, 0, SEEK_END);
		lFileLength = ftell(fpLogFile);

		if (lFileLength < 2)
		{
			fprintf_s(fpLogFile, "Test No.,Time,");
			for (i = 0; i < nImageCnt; i++)
				fprintf_s(fpLogFile, "PixelCompare%d,", i + 1);
			fprintf_s(fpLogFile, "NoiseImageCnt,");
			for (i = 0; i < nImageCnt; i++)
				fprintf_s(fpLogFile, "Capture%d,", i + 1);
			fprintf_s(fpLogFile, "CaptureFailCnt,\n");
		}

		GetLocalTime(&sysTime);
		fprintf_s(fpLogFile, "%d,[%02d.%02d.%02d_%02d:%02d:%02d],", nTestCnt, sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

		if (nSensorOn != TRUE)
		{
			if (nSensorOn == -1)			fprintf_s(fpLogFile, "DP Initialize Sequence Fail,\n");
			else if (nSensorOn == -2)	fprintf_s(fpLogFile, "Power On Sequence Fail,\n");
			else if (nSensorOn == -3)	fprintf_s(fpLogFile, "MCLK Set Sequence Fail,\n");
			else if (nSensorOn == -4)	fprintf_s(fpLogFile, "ENB/Reset Sequence Fail,\n");
			else if (nSensorOn == -5)	fprintf_s(fpLogFile, "Register Set(I2C) Sequence Fail,\n");
			else if (nSensorOn == -6)	fprintf_s(fpLogFile, "Link Training Check Sequence Fail,\n");
			else if (nSensorOn == -7)	fprintf_s(fpLogFile, "Resolution size Fail,\n");
			else if (nSensorOn == -8)	fprintf_s(fpLogFile, "LVDS Start Fail,\n");
			else if (nSensorOn == -9)	fprintf_s(fpLogFile, "I2C_Set Fail,\n");
			else if (nSensorOn == -10)	fprintf_s(fpLogFile, "OS_TEST Fail,\n");
		}
		else
		{
			nErrorCnt = 0;
			for (i = 0; i < nImageCnt; i++)
			{
				if (pnBitError[BITERROR_COUNT][i] > 0)
				{
					fprintf_s(fpLogFile, "Error.Pixel-Count:%d_x:%d_y:%d,", pnBitError[BITERROR_COUNT][i], pnBitError[BITERROR_POS_X][i], pnBitError[BITERROR_POS_Y][i]);
					nErrorCnt++;
				}
				else
					fprintf_s(fpLogFile, ",");
			}
			fprintf_s(fpLogFile, "%d,", nErrorCnt);

			nErrorCnt = 0;
			for (i = 0; i < nImageCnt; i++)
			{
				if (pbCapture[i])
					fprintf_s(fpLogFile, "Capture PASS,");
				else
				{
					fprintf_s(fpLogFile, "Capture FAIL,");
					nErrorCnt++;
				}
			}
			fprintf_s(fpLogFile, "%d,\n", nErrorCnt);
		}

		fclose(fpLogFile);
	}
}

void funcSaveAgingGisLogData(char* pstrPath, int (*pnBitError)[GIS_IMG_CAPTRUE_CNT_MAX], BOOL* pbCapture, int nAgingNo, int nTestCnt, int nSensorOn, int nRealCaptureCnt = 1)
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	long	lFileLength = 0;
	int		i, nErrorCnt, nImageCnt;
	SYSTEMTIME	 sysTime;

	nImageCnt = GIS_IMG_CAPTRUE_CNT_MAX;

	sprintf_s(strFilePath, "%s\\BitErrorResult%d.csv", pstrPath, nAgingNo);
	if (!fopen_s(&fpLogFile, strFilePath, "a+"))
	{
		fseek(fpLogFile, 0, SEEK_END);
		lFileLength = ftell(fpLogFile);

		if (lFileLength < 2)
		{
			fprintf_s(fpLogFile, "Test No.,Time,");
			for (i = 0; i < nImageCnt; i++)
				fprintf_s(fpLogFile, "PixelCompare%d,", i + 1);
			fprintf_s(fpLogFile, "NoiseImageCnt,");
			for (i = 0; i < nImageCnt; i++)
				fprintf_s(fpLogFile, "Capture%d,", i + 1);
			fprintf_s(fpLogFile, "CaptureFailCnt,\n");
		}

		GetLocalTime(&sysTime);
		fprintf_s(fpLogFile, "%d,[%02d.%02d.%02d_%02d:%02d:%02d],", nTestCnt, sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

		if (nSensorOn != TRUE)
		{
			if (nSensorOn == -1)			fprintf_s(fpLogFile, "DP Initialize Sequence Fail,\n");
			else if (nSensorOn == -2)	fprintf_s(fpLogFile, "Power On Sequence Fail,\n");
			else if (nSensorOn == -3)	fprintf_s(fpLogFile, "MCLK Set Sequence Fail,\n");
			else if (nSensorOn == -4)	fprintf_s(fpLogFile, "ENB/Reset Sequence Fail,\n");
			else if (nSensorOn == -5)	fprintf_s(fpLogFile, "Register Set(I2C) Sequence Fail,\n");
			else if (nSensorOn == -6)	fprintf_s(fpLogFile, "Link Training Check Sequence Fail,\n");
			else if (nSensorOn == -7)	fprintf_s(fpLogFile, "Resolution size Fail,\n");
			else if (nSensorOn == -8)	fprintf_s(fpLogFile, "LVDS Start Fail,\n");
			else if (nSensorOn == -9)	fprintf_s(fpLogFile, "I2C_Set Fail,\n");
			else if (nSensorOn == -10)	fprintf_s(fpLogFile, "OS_TEST Fail,\n");
		}
		else
		{
			nErrorCnt = 0;
			for (i = 0; i < nImageCnt; i++)
			{
				if (pnBitError[BITERROR_COUNT][i] > 0)
				{
					fprintf_s(fpLogFile, "Error.Pixel-Count:%d_x:%d_y:%d,", pnBitError[BITERROR_COUNT][i], pnBitError[BITERROR_POS_X][i], pnBitError[BITERROR_POS_Y][i]);
					nErrorCnt++;
				}
				else
					fprintf_s(fpLogFile, ",");
			}
			fprintf_s(fpLogFile, "%d,", nErrorCnt);

			nErrorCnt = 0;
			for (i = 0; i < nImageCnt; i++)
			{
				if (i < nRealCaptureCnt)
				{
					if (pbCapture[i])
						fprintf_s(fpLogFile, "Capture PASS,");
					else
					{
						fprintf_s(fpLogFile, "Capture FAIL,");
						nErrorCnt++;
					}
				}
				else
					fprintf_s(fpLogFile, "-,");
			}
			fprintf_s(fpLogFile, "%d,\n", nErrorCnt);
		}

		fclose(fpLogFile);
	}
}

void	funcSaveAgingTestInfo(char* pstrPath, SYSTEMTIME StartTime, BOOL bResult, BOOL* bAgingRUN, int* nAgingCnt, int* nAging_SleepTime, int* nAging_SkipFrame, char strSensorSetting[][MAX_PATH], int nAgingFailCnt[][MAX_FAIL_TYPE])
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	SYSTEMTIME sysTime;

	sprintf_s(strFilePath, "%s\\TestInfo[%s].csv", pstrPath, bResult ? "PASS" : "FAIL");
	if (!fopen_s(&fpLogFile, strFilePath, "a+"))
	{
		GetLocalTime(&sysTime);

		//DLL Version 추가 필요

		fprintf_s(fpLogFile, "1. Aging Test Start Time, %02d-%02d-%02d %02d:%02d:%02d,\n", StartTime.wYear, StartTime.wMonth, StartTime.wDay, StartTime.wHour, StartTime.wMinute, StartTime.wSecond);
		fprintf_s(fpLogFile, "2. Aging Test End Time, %02d-%02d-%02d %02d:%02d:%02d,\n", sysTime.wYear, sysTime.wMonth, sysTime.wDay, sysTime.wHour, sysTime.wMinute, sysTime.wSecond);
		fprintf_s(fpLogFile, "3. DLL Version, %d\n", 1);
		fprintf_s(fpLogFile, "4. Test Info,\n");

		for (int i = 1; i <= MAX_AGING; i++)
		{
			if (bAgingRUN[i - 1] != TRUE)	continue;

			fprintf_s(fpLogFile, "[Index : %d], Sensor Setting, %s,\n", i, strSensorSetting[i - 1]);
			fprintf_s(fpLogFile, ",Aging Count, %d,\n", nAgingCnt[i - 1]);
			fprintf_s(fpLogFile, ",Pattern Wait, %d,\n", nAging_SleepTime[i - 1]);
			fprintf_s(fpLogFile, ",Skip Frame, %d,\n", nAging_SkipFrame[i - 1]);

			//Fail List
			if (nAgingFailCnt[i - 1][FAIL_DP] != 0)			fprintf_s(fpLogFile, ",FAIL : DP_Init, %d,\n", nAgingFailCnt[i - 1][FAIL_DP]);
			if (nAgingFailCnt[i - 1][FAIL_PWR] != 0)			fprintf_s(fpLogFile, ",FAIL : PowerSet, %d,\n", nAgingFailCnt[i - 1][FAIL_PWR]);
			if (nAgingFailCnt[i - 1][FAIL_MCLK] != 0)		fprintf_s(fpLogFile, ",FAIL : MCLK, %d,\n", nAgingFailCnt[i - 1][FAIL_MCLK]);
			if (nAgingFailCnt[i - 1][FAIL_ENB_RESET] != 0)	fprintf_s(fpLogFile, ",FAIL : Reset/ENB Set, %d,\n", nAgingFailCnt[i - 1][FAIL_ENB_RESET]);
			if (nAgingFailCnt[i - 1][FAIL_REG_I2C] != 0)		fprintf_s(fpLogFile, ",FAIL : RegisterSet(I2C), %d,\n", nAgingFailCnt[i - 1][FAIL_REG_I2C]);
			if (nAgingFailCnt[i - 1][FAIL_LINK_TRAIN] != 0)	fprintf_s(fpLogFile, ",FAIL : LinkDone, %d,\n", nAgingFailCnt[i - 1][FAIL_LINK_TRAIN]);
			if (nAgingFailCnt[i - 1][FAIL_RESOLUTION] != 0)	fprintf_s(fpLogFile, ",FAIL : Resolution, %d,\n", nAgingFailCnt[i - 1][FAIL_RESOLUTION]);
			if (nAgingFailCnt[i - 1][FAIL_LVDS_START] != 0)	fprintf_s(fpLogFile, ",FAIL : LVDS_Start, %d,\n", nAgingFailCnt[i - 1][FAIL_LVDS_START]);
			if (nAgingFailCnt[i - 1][FAIL_I2C_SET] != 0)		fprintf_s(fpLogFile, ",FAIL : I2C_SET, %d,\n", nAgingFailCnt[i - 1][FAIL_I2C_SET]);
			if (nAgingFailCnt[i - 1][FAIL_OS_TEST] != 0)		fprintf_s(fpLogFile, ",FAIL : OS_TEST, %d,\n", nAgingFailCnt[i - 1][FAIL_OS_TEST]);
			if (nAgingFailCnt[i - 1][FAIL_CAPTURE] != 0)		fprintf_s(fpLogFile, ",FAIL : Capture, %d,\n", nAgingFailCnt[i - 1][FAIL_CAPTURE]);
			if (nAgingFailCnt[i - 1][FAIL_BITERROR] != 0)	fprintf_s(fpLogFile, ",FAIL : BitError, %d,\n", nAgingFailCnt[i - 1][FAIL_BITERROR]);
		}
		fclose(fpLogFile);
	}
}

void funcUpdateUI_AT_TestStatus(HWND hDlg, BOOL bIsTesting)
{
	BOOL bUI;

	if (bIsTesting)		bUI = FALSE;
	else				bUI = TRUE;

	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET1), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET2), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET3), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET4), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET5), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET6), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET7), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET8), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET9), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_AT_SENSOR_SET10), bUI);

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET1, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET1), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT1), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME1), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET2, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET2), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT2), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME2), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET3, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET3), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT3), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME3), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET4, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET4), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT4), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME4), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET5, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET5), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT5), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME5), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET6, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET6), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT6), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME6), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET7, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET7), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT7), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME7), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET8, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET8), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT8), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME8), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET9, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET9), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT9), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME9), bUI);
	}

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET10, BM_GETCHECK, 0, 0))
	{
		EnableWindow(GetDlgItem(hDlg, IDC_CMB_AT_SENSOR_SET10), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_PATTERN_WAIT10), bUI);
		EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_SKIP_FRAME10), bUI);
	}

	EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_TEST_CNT), bUI);
	EnableWindow(GetDlgItem(hDlg, IDC_EDT_AT_LOG_DATA_FOLDER), bUI);
}

DWORD WINAPI ThreadAgingSeq(LPVOID Temp)
{
	DWORD k;
	int		i, j, nAgingNo, nImageNo, nAgingTstCnt, nI2cSleep, nSkipFrame, nSensorOn;
	int		nAgingEdtId[2] = { 0 };
	char	strAgingFolerName[MAX_PATH] = { 0 };
	char	strLogFolderPath[MAX_PATH] = { 0 };
	char	strTemp[MAX_PATH] = { 0, };
	int		nAgingBitError[3][PATTERN_IMAGE_CMP_CNT + (3 * REAL_IMAGE_CNT)] = { 0 };
	BOOL	bAgingCapture[PATTERN_IMAGE_CMP_CNT + (3 * REAL_IMAGE_CNT)] = { TRUE };
	BYTE* pPatternCmpBuf;

	BOOL bAgingResult = TRUE;
	BOOL bAgingRUN[MAX_AGING];
	int nAgingCnt[MAX_AGING];
	int nAgingFailCnt[MAX_AGING][MAX_FAIL_TYPE];
	int nAging_I2CSleep[MAX_AGING];
	int nAging_SkipFrame[MAX_AGING];
	char strSensorSetting[MAX_AGING][MAX_PATH];
	SYSTEMTIME		sysTime;

	BOOL			bLineSkip = FALSE;

	char strGetHeaderTxt[MAX_PATH] = { 0 };
	int	nCmbHeaderId[MAX_AGING] = { IDC_CMB_AT_MULTI_SENSOR_SET1, IDC_CMB_AT_MULTI_SENSOR_SET2, IDC_CMB_AT_MULTI_SENSOR_SET3, IDC_CMB_AT_MULTI_SENSOR_SET4, IDC_CMB_AT_MULTI_SENSOR_SET5,
									IDC_CMB_AT_MULTI_SENSOR_SET6, IDC_CMB_AT_MULTI_SENSOR_SET7, IDC_CMB_AT_MULTI_SENSOR_SET8, IDC_CMB_AT_MULTI_SENSOR_SET9, IDC_CMB_AT_MULTI_SENSOR_SET10 };
	DWORD dwSignRow = 0;

	memset(bAgingRUN, 0, sizeof(bAgingRUN));
	memset(nAgingCnt, 0, sizeof(nAgingCnt));
	memset(nAging_I2CSleep, 0, sizeof(nAging_I2CSleep));
	memset(nAging_SkipFrame, 0, sizeof(nAging_SkipFrame));
	for (i = 0; i < MAX_AGING; i++)	memset(nAgingFailCnt[i], 0, sizeof(int) * MAX_FAIL_TYPE);
	for (i = 0; i < MAX_AGING; i++)	memset(strSensorSetting[i], 0, sizeof(char) * MAX_PATH);


	GetWindowText(GetDlgItem(ghAgingDlg, IDC_EDT_AT_LOG_DATA_FOLDER), strAgingFolerName, MAX_PATH);
	nAgingTstCnt = GetDlgItemInt(ghAgingDlg, IDC_EDT_AT_TEST_CNT, 0, 0);

	wsprintf(strLogFolderPath, "%s\\Bin", gRootDir);
	CreateDirectory(strLogFolderPath, NULL);
	wsprintf(strLogFolderPath, "%s\\Bin\\Aging", gRootDir);
	CreateDirectory(strLogFolderPath, NULL);
	wsprintf(strLogFolderPath, "%s\\Bin\\Aging\\%s", gRootDir, strAgingFolerName);
	CreateDirectory(strLogFolderPath, NULL);

	gbAgingTestSeqRun = TRUE;
	gnPlayMode = PLAYMODE_AGING_TEST;

	funcUpdateUI_AT_TestStatus(ghAgingDlg, TRUE);
	gClsAtResult.ClearAgingFailCnt();
	GetLocalTime(&sysTime);

	if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_NVM_TEST, BM_GETCHECK, 0, 0))
		gClsCheetahBdCnt.SetNvmOnOff(TRUE);
	else
		gClsCheetahBdCnt.SetNvmOnOff(FALSE);

	for (i = 1; i <= nAgingTstCnt; i++)
	{
		gClsAtResult.SetCurrentTestNo(i);
		for (nAgingNo = 1; nAgingNo <= MAX_AGING; nAgingNo++)
		{
			gClsAtResult.SetCurrentAgingNo(nAgingNo);

			if (!gbAgingTestSeqRun)
			{
				// Thread End
				nAgingNo = MAX_AGING + 1;
				i = nAgingTstCnt + 1;
				break;
			}

			if (nAgingNo == 1 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET1, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 2 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET2, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 3 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET3, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 4 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET4, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 5 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET5, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 6 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET6, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 7 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET7, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 8 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET8, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 9 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET9, BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 10 && BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET10, BM_GETCHECK, 0, 0))	continue;
			ListOut(" * Debug : Test%d-%d", i, nAgingNo);

			if (i == 1)
			{
				bAgingRUN[nAgingNo - 1] = TRUE;
				strcpy_s(strSensorSetting[nAgingNo - 1], gSensorName.Sensor_Unit[gnAgingSensorNo[nAgingNo - 1]].szSensorName);
			}

			// Read Current Test INI Parameters
			gClsCheetahBdCnt.ReadIni(nAgingNo);

			switch (nAgingNo)
			{
			case 1:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT1;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME1;
				break;
			case 2:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT2;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME2;
				break;
			case 3:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT3;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME3;
				break;
			case 4:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT4;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME4;
				break;
			case 5:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT5;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME5;
				break;
			case 6:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT6;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME6;
				break;
			case 7:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT7;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME7;
				break;
			case 8:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT8;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME8;
				break;
			case 9:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT9;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME9;
				break;
			case 10:
				nAgingEdtId[0] = IDC_EDT_AT_PATTERN_WAIT10;
				nAgingEdtId[1] = IDC_EDT_AT_SKIP_FRAME10;
				break;
			}

			// Read Parameters by EDITBOX
			nI2cSleep = GetDlgItemInt(ghAgingDlg, nAgingEdtId[0], 0, 0);
			nSkipFrame = GetDlgItemInt(ghAgingDlg, nAgingEdtId[1], 0, 0);
			nAging_I2CSleep[nAgingNo - 1] = nI2cSleep;
			nAging_SkipFrame[nAgingNo - 1] = nSkipFrame;
			nAgingCnt[nAgingNo - 1]++;

			// Aging Test Log Parameters Initialize
			memset(nAgingBitError[BITERROR_POS_X], 0, sizeof(nAgingBitError[BITERROR_POS_X]));
			memset(nAgingBitError[BITERROR_POS_Y], 0, sizeof(nAgingBitError[BITERROR_POS_Y]));
			memset(nAgingBitError[BITERROR_COUNT], 0, sizeof(nAgingBitError[BITERROR_COUNT]));
			memset(bAgingCapture, TRUE, sizeof(bAgingCapture));

			// Real Image Buffer Data Clear
			memset(gpDataBuffer, 0, sizeof(gpDataBuffer));

			//OS Test
			if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_OS_TEST, BM_GETCHECK, 0, 0))
			{
				BOOL  bResult = FALSE;

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_MINUS, DCR_SOURCE_CC, NON_FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS-CC(NON_FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_PLUS, DCR_SOURCE_CC, NON_FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS+CC(NON_FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_MINUS, DCR_SOURCE_CC, FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS-CC(FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_PLUS, DCR_SOURCE_CC, FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS+CC(FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_MINUS, DCR_SOURCE_CV, NON_FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS-CV(NON_FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_PLUS, DCR_SOURCE_CV, NON_FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS+CV(NON_FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_MINUS, DCR_SOURCE_CV, FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS-CV(FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);

				bResult = OnTestSequence_OS(ghOsTestDlg, DCR_OSTEST_PLUS, DCR_SOURCE_CV, FLOAT_MODE);
				if (!bResult)
				{
					ListOut("[OS TEST]OS+CV(FLOAT) fail...");
					CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
					Sleep(100);

					nAgingFailCnt[nAgingNo - 1][FAIL_OS_TEST]++;
					bAgingResult = FALSE;
					nSensorOn = -10;
					funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
					gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
					Parsing_ImageData(gpDataBuffer);
					continue;
				}
				pSleep(200);
			}

			// Cheetah Power On Sequence
			gClsAtResult.CopySelectedComboText(ghAgingDlg, nCmbHeaderId[nAgingNo - 1], strGetHeaderTxt);

			if ((nAgingNo != 1) && (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0)))
				nSensorOn = gClsCheetahBdCnt.SeqSensorOn_ChangeMode(nAgingNo, strGetHeaderTxt);
			else
				nSensorOn = gClsCheetahBdCnt.SeqSensorOn(nAgingNo, strGetHeaderTxt);

			if (nSensorOn != TRUE)
			{
				if (nSensorOn == -1)			nAgingFailCnt[nAgingNo - 1][FAIL_DP]++;
				else if (nSensorOn == -2)	nAgingFailCnt[nAgingNo - 1][FAIL_PWR]++;
				else if (nSensorOn == -3)	nAgingFailCnt[nAgingNo - 1][FAIL_MCLK]++;
				else if (nSensorOn == -4)	nAgingFailCnt[nAgingNo - 1][FAIL_ENB_RESET]++;
				else if (nSensorOn == -5)	nAgingFailCnt[nAgingNo - 1][FAIL_REG_I2C]++;
				else if (nSensorOn == -6)	nAgingFailCnt[nAgingNo - 1][FAIL_LINK_TRAIN]++;
				else if (nSensorOn == -7)	nAgingFailCnt[nAgingNo - 1][FAIL_RESOLUTION]++;
				else if (nSensorOn == -8)	nAgingFailCnt[nAgingNo - 1][FAIL_LVDS_START]++;
				else						nAgingFailCnt[nAgingNo - 1][FAIL_I2C_SET]++;
				bAgingResult = FALSE;

				if (BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0))
				{
					gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
					Sleep(500);
				}

				funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
				gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
				Parsing_ImageData(gpDataBuffer);
				continue;
			}

			BYTE* Pn9Buffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
			BYTE* ColorBuffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
			BYTE* pRefBuffer;

			if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_REAL_IMAGE_CHECK, BM_GETCHECK, 0, 0))
			{
				for (k = 0; k < 3; k++)
				{
					sprintf_s(strTemp, "[EXPOSURE_%d]", k + 1);
					gClsCheetahBdCnt.SeqRegisterSet(strTemp, TRUE, nAgingNo, strGetHeaderTxt);
					pSleep(nI2cSleep);

					// Skip Frame
					for (j = 0; j < nSkipFrame; j++)
					{
						if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
							ListOut("Skip Frame %d Pass", j + 1);
						else
							ListOut("Skip Frame %d Fail", j + 1);
					}

					// Image Capture & Pixel Comparison Test Sequence(Real Image)
					for (nImageNo = 1; nImageNo <= REAL_IMAGE_CNT; nImageNo++)
					{
						gClsAtResult.SetCurrentImageNo(nImageNo);

						// Pixel Compare Sequence
						if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
						{
							if (gClsCheetahBdCnt.seqCheckRealImgae_CRC())
								ListOut("Real Image[%d] %d Pass", k, nImageNo);
							else {
								ListOut("Real Image[%d] %d Fail : CRC", k, nImageNo);
								nAgingBitError[BITERROR_COUNT][nImageNo - 1 + PATTERN_IMAGE_CMP_CNT + (k * REAL_IMAGE_CNT)] = 1;
								nAgingFailCnt[nAgingNo - 1][FAIL_BITERROR]++;
								bAgingResult = FALSE;
							}
							Parsing_ImageData(gpDataBuffer);
						}
						else
						{
							// Capture Fail
							bAgingCapture[nImageNo - 1 + PATTERN_IMAGE_CMP_CNT + (k * REAL_IMAGE_CNT)] = FALSE;
							nAgingFailCnt[nAgingNo - 1][FAIL_CAPTURE]++;
							bAgingResult = FALSE;
							ListOut("Real Image %d Fail : Capture", nImageNo);

							if (TRUE != CHT_BoardReset(gnDeviceIndex))
								ListOut("SFP Reset Fail");
							else
								ListOut("SFP Reset Pass");
						}
						gClsAtResult.AddAgingFailCnt(nAgingNo, TRUE, bAgingCapture[nImageNo - 1 + PATTERN_IMAGE_CMP_CNT + (k * REAL_IMAGE_CNT)], nAgingBitError[BITERROR_COUNT][nImageNo - 1 + PATTERN_IMAGE_CMP_CNT + (k * REAL_IMAGE_CNT)]);
						Parsing_ImageData(gpDataBuffer);
					}
				}
			}

			// Image Capture & Pixel Comparison Test Sequence(Pattern Image)							
			funcLoadPatternRawFile(Pn9Buffer, PN9_PATTERN, nAgingNo);
			funcLoadPatternRawFile(ColorBuffer, COLORBAR_PATTERN, nAgingNo);

			for (nImageNo = 1; nImageNo <= 10; nImageNo++)
			{
				// Pattern Commands I2C Write
				if (nImageNo % 2 == 1 && BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_PN9_PATTERN, BM_GETCHECK, 0, 0))
				{
					pRefBuffer = Pn9Buffer;
					gClsAtResult.CopySelectedComboText(ghAgingDlg, nCmbHeaderId[nAgingNo-1], strGetHeaderTxt);
					gClsCheetahBdCnt.SeqRegisterSet("[PATTERN_PN9]", TRUE, nAgingNo, strGetHeaderTxt);
					pSleep(nI2cSleep);
				}
				else if (nImageNo % 2 == 0 && BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_COLOR_PATTERN, BM_GETCHECK, 0, 0))
				{
					pRefBuffer = ColorBuffer;
					gClsAtResult.CopySelectedComboText(ghAgingDlg, nCmbHeaderId[nAgingNo - 1], strGetHeaderTxt);
					gClsCheetahBdCnt.SeqRegisterSet("[PATTERN_COLOR]", TRUE, nAgingNo, strGetHeaderTxt);
					pSleep(nI2cSleep);
				}
				else
					continue;

				// Skip Frame
				for (j = 0; j < nSkipFrame; j++)
				{
					if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
						ListOut("Skip Frame %d Pass", j + 1);
					else
						ListOut("Skip Frame %d Fail", j + 1);
				}

				if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_SIGNATURE_SINGLE_ROW, BM_GETCHECK, 0, 0))
				{
					if (gClsCheetahBdCnt.GetDataFormat() == 8)
						dwSignRow = gClsCheetahBdCnt.GetSizeX();
					else
						dwSignRow = gClsCheetahBdCnt.GetSizeX() * 2;
				}
				else
					dwSignRow = 0;

				gClsAtResult.SetCurrentImageNo(nImageNo);
				// Pixel Compare Sequence
				if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
				{
					ListOut("Test Frame %d Pass", nImageNo);
					Parsing_ImageData(gpDataBuffer);

					if (gClsCheetahBdCnt.GetDataFormat() == 8)
						pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop());
					else
						pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2);

					for (k = 0; k < gClsCheetahBdCnt.GetPxlCount() - dwSignRow; k++)
					{
						if (pRefBuffer[k] != pPatternCmpBuf[k])
						{
							if (nAgingBitError[BITERROR_COUNT][nImageNo - 1] == 0)
							{
								ListOut("Fail : Bit Error");
								nAgingBitError[BITERROR_POS_X][nImageNo - 1] = k % gClsCheetahBdCnt.GetDataXSize();
								nAgingBitError[BITERROR_POS_Y][nImageNo - 1] = k / gClsCheetahBdCnt.GetDataXSize();
							}
							nAgingBitError[BITERROR_COUNT][nImageNo - 1]++;
						}
					}

					// Save BitError Raw File
					if (nAgingBitError[BITERROR_COUNT][nImageNo - 1] > 0)
					{
						funcSaveBitErrorRawFile(strLogFolderPath, pPatternCmpBuf, nAgingNo, i, nImageNo);
						nAgingFailCnt[nAgingNo - 1][FAIL_BITERROR]++;
						bAgingResult = FALSE;
					}
				}
				else
				{
					// Capture Fail
					bAgingCapture[nImageNo - 1] = FALSE;
					nAgingFailCnt[nAgingNo - 1][FAIL_CAPTURE]++;
					bAgingResult = FALSE;
					ListOut("Test Frame %d Fail", nImageNo);
				}
				gClsAtResult.AddAgingFailCnt(nAgingNo, TRUE, bAgingCapture[nImageNo - 1], nAgingBitError[BITERROR_COUNT][nImageNo - 1]);
				Parsing_ImageData(gpDataBuffer);
			}

			if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_REAL_AE_TEST, BM_GETCHECK, 0, 0)) 
			{
				gClsCheetahBdCnt.SeqRegisterSet("[PATTERN_ORIGINAL]", TRUE, nAgingNo, strGetHeaderTxt);
				pSleep(nI2cSleep);

				if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
					ListOut("AE[before] Capture PASS");
				else
					ListOut("AE[before] Capture FAIL");
				Parsing_ImageData(gpDataBuffer);
				Sleep(100);

				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AE_TYPES, CB_GETCURSEL, 0, 0);
				BYTE buf[8];
				AutoExposureParameters param;
				if (selected == 0)	param.modeOfExposure = AutoExposureParameters::CHT_AE_Planar;
				else if (selected == 1) param.modeOfExposure = AutoExposureParameters::CHT_AE_SFR;
				else if (selected == 2) param.modeOfExposure = AutoExposureParameters::CHT_AE_Collimator;
				gClsCheetahBdCnt.m_aeLastMode = selected;

				param.cfaOrder = gClsCheetahBdCnt.GetOutMode();    //
				param.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
				param.roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_WIDTH", gClsCheetahBdCnt.GetSizeX(), 0);
				param.roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_STARTX", 0, 0);
				param.roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_HEIGHT", gClsCheetahBdCnt.GetSizeY(), 0);
				param.roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_STARTY", 0, 0);
				param.imgSizeY = gClsCheetahBdCnt.GetSizeY();
				param.imgSizeX = gClsCheetahBdCnt.GetSizeX();
				param.BlankFrameCount = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BlankFrameCount", 1, 0);
				param.targetBrightness_Min = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BrightnessLower", 760, 0);
				param.targetBrightness_Max = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BrightnessUpper", 780, 0);
				param.pllMclk = DWORD(gClsCheetahBdCnt.GetMCLKVal() * 1000000.0); //currently setting mclk frequency by Hz
				param.ExposureTimeStart = HVS_Header_Read_Float("SENSOR_SET", "HVS_SENSOR_AE_PreviousTime", 1, 0);
				param.nDataFormat = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_DATA_BIT", 10, 0);
				param.n12bitMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_12bit_Mode", 0, 0);

				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_AE_DEBUG_MODE, BM_GETCHECK, 0, 0)) {
					int nMultiplyX = 0;
					DWORD dwXsize = 0, dwCount = 0;

					if (gClsCheetahBdCnt.GetDataFormat() == 8)			nMultiplyX = 1;		// YUV
					else if (gClsCheetahBdCnt.GetDataFormat() == 10)	nMultiplyX = 2;		// 8bit
					else if (gClsCheetahBdCnt.GetDataFormat() == 12)	nMultiplyX = 2;		// 10-12bit
					gClsCheetahBdCnt.CalDummySize();
					dwXsize = nMultiplyX * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.GetDummySize());
					dwCount = dwXsize * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

					param.DebugMode = TRUE;
					param.dwImgSize = dwCount;
					param.nDummySize = gClsCheetahBdCnt.GetDummySize();
				}
				else
					param.DebugMode = FALSE;

				param.targetBrightness_100Rank = HVS_Header_Read_Float("SENSOR_SET", "HVS_SENSOR_AE_SfrAeRank100", 85, 0); //0 < value <100 
				if (param.targetBrightness_100Rank < 10)	param.targetBrightness_100Rank = 85;

				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x0389, 3, buf)) {
					param.FineIntergrateTime = (buf[0] << 16) | (buf[1] << 8) | (buf[2]);
				}
				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x015A, 2, buf)) {
					param.LineLength = (buf[0] << 8) | (buf[1]);
				}
				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x0306, 2, buf)) {
					param.pllVtMpy = (buf[0] << 8) | (buf[1]);
				}
				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x0304, 1, buf)) {
					param.pllVtPreDiv = buf[0];
				}
				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x0301, 1, buf)) {
					param.pllVtpxckDiv = buf[0];
				}
				if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x0303, 1, buf)) {
					param.pllSynckDiv = buf[0];
				}
				float lastTime = 1;
				auto startTime = GetTimeStart();
				auto ret = CHT_ISP_AutoExposure(gnDeviceIndex, &param, &lastTime);
				if (ret == TRUE && param.opStatus == 3) {
					ListOut("AutoExposure[%s] has OKAY! %.3fms -- %f//%f", selected == 0 ? "D50" : (selected == 1 ? "SFR" : "COLLI"), GetTimeFinish(startTime), param.ExposureTimeStart, lastTime);
					HVS_Header_Write_Float("SENSOR_SET", "HVS_SENSOR_AE_PreviousTime", lastTime, 0);
					if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x14D, 3, buf)) {
						HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_AE_PreviousCode", (buf[0] << 16) | (buf[1] << 8) | (buf[2]), 0);
					}

					if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
						ListOut("AE[After] Capture PASS");
					else
						ListOut("AE[After] Capture FAIL");
					Parsing_ImageData(gpDataBuffer);
					Sleep(100);
				}
				else {
					ListOut("AutoExposure[%s] has FAIL! %.3fms -- %f//%f[%d]", selected == 0 ? "D50" : (selected == 1 ? "SFR" : "COLLI"), GetTimeFinish(startTime), param.ExposureTimeStart, lastTime, param.opStatus);
				}
			}

			if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_VCM_TEST, BM_GETCHECK, 0, 0)) 
			{
				gClsCheetahBdCnt.SeqRegisterSet("[PATTERN_ORIGINAL]", TRUE, nAgingNo, strGetHeaderTxt);
				pSleep(nI2cSleep);

				if (gClsCheetahBdCnt.VCM_Init(0, 0, TRUE) != TRUE)
					ListOut("VCM Init FAIL!!!");

				gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(-1023) & 0x7ff);
				Sleep(100);
				if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
					ListOut("VCM[-1023] Capture PASS");
				else
					ListOut("VCM[-1023] Capture FAIL");
				Parsing_ImageData(gpDataBuffer);
				Sleep(100);

				gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(1023) & 0x7ff);
				Sleep(100);
				if (gClsCheetahBdCnt.SeqGetSingleImage_Trigger_Ex(gpDataBuffer, MAX_GETFRAME_SINGLE))
					ListOut("VCM[1023] Capture PASS");
				else
					ListOut("VCM[1023] Capture FAIL");
				Parsing_ImageData(gpDataBuffer);
				Sleep(100);
			}

			delete[] Pn9Buffer;
			delete[] ColorBuffer;

			// Cheetah Power Off Sequence
			if (BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
				Sleep(500);
			}
			// Save Log Data
			funcSaveAgingLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, TRUE);
		}

		// Cheetah Power Off Sequence
		if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0))
		{
			gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
			Sleep(500);
		}
	}

	gbAgingTestSeqRun = FALSE;
	gnPlayMode = PLAYMODE_AGING_END;

	// Aging Test End Display
	memset(gpDataBuffer, 0, sizeof(gpDataBuffer));
	Parsing_ImageData(gpDataBuffer);

	SendMessage(GetDlgItem(ghAgingDlg, IDC_CHK_AT_TEST_START), BM_SETCHECK, BST_UNCHECKED, 0);
	funcUpdateUI_AT_TestStatus(ghAgingDlg, FALSE);
	funcSaveAgingTestInfo(strLogFolderPath, sysTime, bAgingResult, bAgingRUN, nAgingCnt, nAging_I2CSleep, nAging_SkipFrame, strSensorSetting, nAgingFailCnt);

	return TRUE;
}

BOOL funcSaveGisRawFileInAging(char* pstrPath, BYTE* pBuffer, BOOL isGlpData = FALSE, WORD wGlpSizeV = 0)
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
		if (wGlpSizeV > 0)
			fwrite(gpDataBuffer, sizeof(BYTE), GIS_GLP_SIZE_H * wGlpSizeV, fpRawFile);
		else
			ListOut("Fail : GLP V-Size Error (%d)", wGlpSizeV);
	}

	fclose(fpRawFile);
	return TRUE;
}

DWORD	WINAPI		ThreadAgingGisSeq(LPVOID Temp)
{
	// User Interface
	int	nCmbHeaderId[MAX_AGING] = { IDC_CMB_AT_MULTI_SENSOR_SET1, IDC_CMB_AT_MULTI_SENSOR_SET2, IDC_CMB_AT_MULTI_SENSOR_SET3, IDC_CMB_AT_MULTI_SENSOR_SET4, IDC_CMB_AT_MULTI_SENSOR_SET5,
									IDC_CMB_AT_MULTI_SENSOR_SET6, IDC_CMB_AT_MULTI_SENSOR_SET7, IDC_CMB_AT_MULTI_SENSOR_SET8, IDC_CMB_AT_MULTI_SENSOR_SET9, IDC_CMB_AT_MULTI_SENSOR_SET10 };
	// Parameter from UI
	int nAgingTstCnt;
	// Parameters for Aging Test
	int nAgingCnt[MAX_AGING] = { 0, };
	int nAgingFailCnt[MAX_AGING][MAX_FAIL_TYPE] = { 0, };
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bAgingResult = TRUE;
	char strAppIndex[32] = { 0, };
	char strCycleNo[32] = { 0, };
	char strRead[MAX_ADDRESS] = { 0, };
	GIS_I2C_Info stGisI2cInfo[64];
	//Parameters for Log Savings
	char	strLogFolderPath[MAX_PATH] = { 0 };
	char	strAgingFolerName[MAX_PATH] = { 0 };
	int		nAgingBitError[3][GIS_IMG_CAPTRUE_CNT_MAX] = { 0 };
	BOOL	bAgingCapture[GIS_IMG_CAPTRUE_CNT_MAX] = { TRUE };

	nAgingTstCnt = GetDlgItemInt(ghAgingDlg, IDC_EDT_AT_TEST_CNT, 0, 0);
	GetWindowText(GetDlgItem(ghAgingDlg, IDC_EDT_AT_LOG_DATA_FOLDER), strAgingFolerName, MAX_PATH);
	
	// Aging Test Start Status Set
	gbAgingTestSeqRun = TRUE;
	gnPlayMode = PLAYMODE_AGING_TEST;

	wsprintf(strLogFolderPath, "%s\\Bin", gRootDir);
	CreateDirectory(strLogFolderPath, NULL);
	wsprintf(strLogFolderPath, "%s\\Bin\\Aging", gRootDir);
	CreateDirectory(strLogFolderPath, NULL);
	wsprintf(strLogFolderPath, "%s\\Bin\\Aging\\%s", gRootDir, strAgingFolerName);
	CreateDirectory(strLogFolderPath, NULL);

	// Aging Test Start
	gClsAtResult.ClearAgingFailCnt();
	funcUpdateUI_AT_TestStatus(ghAgingDlg, TRUE);
	for (int i = 1; i <= nAgingTstCnt; i++)
	{
		gClsAtResult.SetCurrentTestNo(i);
		for (int nAgingNo = 1; nAgingNo <= MAX_AGING; nAgingNo++)
		{
			if (!gbAgingTestSeqRun)
			{
				// Aging Test End
				nAgingNo = MAX_AGING + 1;
				i = nAgingTstCnt + 1;
				break;
			}

			gClsAtResult.SetCurrentAgingNo(nAgingNo);

			if (nAgingNo == 1	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET1,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 2	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET2,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 3	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET3,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 4	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET4,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 5	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET5,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 6	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET6,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 7	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET7,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 8	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET8,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 9	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET9,	BM_GETCHECK, 0, 0))	continue;
			if (nAgingNo == 10	&& BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHK_AT_SENSOR_SET10, BM_GETCHECK, 0, 0))	continue;

			// Aging Test Log Parameters Initialize
			memset(nAgingBitError[BITERROR_POS_X], 0, sizeof(nAgingBitError[BITERROR_POS_X]));
			memset(nAgingBitError[BITERROR_POS_Y], 0, sizeof(nAgingBitError[BITERROR_POS_Y]));
			memset(nAgingBitError[BITERROR_COUNT], 0, sizeof(nAgingBitError[BITERROR_COUNT]));
			memset(bAgingCapture, TRUE, sizeof(bAgingCapture));

			ListOut(" * Debug : Test%d-%d", i, nAgingNo);

			// Read Current Test INI Parameters
			gClsCheetahBdCnt.ReadIni(nAgingNo);
			DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
			DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());
			BOOL bGisGlpOn = FALSE;
			if (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_GIS_GLP_ON, BM_GETCHECK, 0, 0))	bGisGlpOn = TRUE;
			else																							bGisGlpOn = FALSE;

			nAgingCnt[nAgingNo - 1]++;

			// Cheetah Power On Sequence
			int nSensorOn = FALSE;
			memset(gpDataBuffer, 0, sizeof(gpDataBuffer));		// Real Image Buffer Data Clear
			gClsAtResult.CopySelectedComboText(ghAgingDlg, nCmbHeaderId[nAgingNo - 1], strGetHeaderTxt);

			if ((nAgingNo != 1) && (BST_CHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0)))
				nSensorOn = gClsCheetahBdCnt.SeqSensorOn_ChangeMode(nAgingNo, strGetHeaderTxt);
			else
				nSensorOn = gClsCheetahBdCnt.SeqSensorOn(nAgingNo, strGetHeaderTxt);

			if (nSensorOn != TRUE)
			{
				if (nSensorOn == -1)		nAgingFailCnt[nAgingNo - 1][FAIL_DP]++;
				else if (nSensorOn == -2)	nAgingFailCnt[nAgingNo - 1][FAIL_PWR]++;
				else if (nSensorOn == -3)	nAgingFailCnt[nAgingNo - 1][FAIL_MCLK]++;
				else if (nSensorOn == -4)	nAgingFailCnt[nAgingNo - 1][FAIL_ENB_RESET]++;
				else if (nSensorOn == -5)	nAgingFailCnt[nAgingNo - 1][FAIL_REG_I2C]++;
				else if (nSensorOn == -6)	nAgingFailCnt[nAgingNo - 1][FAIL_LINK_TRAIN]++;
				else if (nSensorOn == -7)	nAgingFailCnt[nAgingNo - 1][FAIL_RESOLUTION]++;
				else if (nSensorOn == -8)	nAgingFailCnt[nAgingNo - 1][FAIL_LVDS_START]++;
				else						nAgingFailCnt[nAgingNo - 1][FAIL_I2C_SET]++;

				bAgingResult = FALSE;
				if (BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0))
				{
					gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
					Sleep(500);
				}

				funcSaveAgingGisLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, nSensorOn);
				gClsAtResult.AddAgingFailCnt(nAgingNo, nSensorOn);
				Parsing_ImageData(gpDataBuffer);
				continue;
			}

			int iCaptureCnt = 0;
			// GIS Test Sequence
			{
				int nGisStep = HVS_GIS_Read_Int("GIS_INFO", "CYCLE_COUNT", 0);
				if (nGisStep <= 0 || nGisStep > MAX_I2CSYNC_SIZE)
				{
					ListOut("Fail : GIS Step Error(%d)", nGisStep);

					gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
					Sleep(500);

					nAgingNo = MAX_AGING + 1;
					i = nAgingTstCnt + 1;
					break;
				}

				// GIS Info Setting
				for (int iCycle = 0; iCycle < nGisStep; iCycle++)
				{
					sprintf_s(strCycleNo, "CYCLE%d", iCycle + 1);
					stGisI2cInfo[iCycle].nSkipCnt = HVS_GIS_Read_Int(strCycleNo, "SKIP_COUNT", 0);
					stGisI2cInfo[iCycle].nCaptureCnt = HVS_GIS_Read_Int(strCycleNo, "CAPTURE_COUNT", 1);

					iCaptureCnt = iCaptureCnt + stGisI2cInfo[iCycle].nCaptureCnt;

					stGisI2cInfo[iCycle].nStep_EOF = HVS_GIS_Read_Int(strCycleNo, "EOF_STEP_COUNT", 1);
					for (int i = 0; i < stGisI2cInfo[iCycle].nStep_EOF; i++)
					{
						//Slave Address
						sprintf_s(strAppIndex, "EOF_SLAVEADDR_%d", i + 1);
						HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
						stGisI2cInfo[iCycle].btSlaveAddr_EOF[i] = (WORD)strtol(strRead, NULL, 16);

						//Write count
						sprintf_s(strAppIndex, "EOF_WRITE_COUNT_%d", i + 1);
						stGisI2cInfo[iCycle].nWriteCnt_EOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 2);
					}

					sprintf_s(strAppIndex, "[EOF_WRITE_CYCLE%d]", iCycle + 1);
					gClsCheetahBdCnt.SeqGetDataGIS(strAppIndex, stGisI2cInfo[iCycle].btWriteBuf_EOF);

					stGisI2cInfo[iCycle].nStep_SOF = HVS_GIS_Read_Int(strCycleNo, "SOF_STEP_COUNT", 2);
					for (int i = 0; i < stGisI2cInfo[iCycle].nStep_SOF; i++)
					{
						//Slave Address
						sprintf_s(strAppIndex, "SOF_SLAVEADDR_WRITE_%d", i + 1);
						HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
						stGisI2cInfo[iCycle].btSlaveAddr_Write_SOF[i] = (WORD)strtol(strRead, NULL, 16);

						//Write count
						sprintf_s(strAppIndex, "SOF_WRITE_COUNT_%d", i + 1);
						stGisI2cInfo[iCycle].nWriteCnt_SOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 0);

						//Slave Address
						sprintf_s(strAppIndex, "SOF_SLAVEADDR_READ_%d", i + 1);
						HVS_GIS_Read_String(strCycleNo, strAppIndex, "0x10", strRead, MAX_ADDRESS);
						stGisI2cInfo[iCycle].btSlaveAddr_Read_SOF[i] = (WORD)strtol(strRead, NULL, 16);

						//Read count
						sprintf_s(strAppIndex, "SOF_READ_COUNT_%d", i + 1);
						stGisI2cInfo[iCycle].nReadCnt_SOF[i] = HVS_GIS_Read_Int(strCycleNo, strAppIndex, 0);
					}

					sprintf_s(strAppIndex, "[SOF_WRITE_CYCLE%d]", iCycle + 1);
					gClsCheetahBdCnt.SeqGetDataGIS(strAppIndex, stGisI2cInfo[iCycle].btWriteBuf_SOF);
				}

				// Buffer Initialization
				for (int nGisIndex = 0; nGisIndex < nGisStep; nGisIndex++)
				{
					gpI2CSyncBuffer[nGisIndex] = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
					gpGlpSyncBuffer[nGisIndex] = new BYTE[MAX_SINGLE_GLP_DATA];
				}
				int* pnGlpSizeV;
				if (bGisGlpOn)
					pnGlpSizeV = new int[nGisStep];

				ListOut(" GIS Test Start ");
				int nReturnGis = FALSE;
				nReturnGis = CHT_LVDS_GetFrame_I2CSync(gnDeviceIndex, dwCount, nGisStep, stGisI2cInfo, gpI2CSyncBuffer, bGisGlpOn, gpGlpSyncBuffer);
				ListOut(" GIS Test End ");

				if (nReturnGis)
				{
					BOOL bLoadRawFiles = TRUE;

					BYTE* Pn9Buffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
					BYTE* ColorBuffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];
					BYTE* GradationBuffer = new BYTE[gClsCheetahBdCnt.GetPxlCount()];

					bLoadRawFiles &= funcLoadPatternRawFile(Pn9Buffer, PN9_PATTERN, nAgingNo);
					bLoadRawFiles &= funcLoadPatternRawFile(ColorBuffer, COLORBAR_PATTERN, nAgingNo);
					bLoadRawFiles &= funcLoadPatternRawFile(GradationBuffer, GRADATION_PATTERN, nAgingNo);

					if (bLoadRawFiles != TRUE)
					{
						ListOut("Fail : Load Ref Raw File");

						delete[] Pn9Buffer;
						delete[] ColorBuffer;
						delete[] GradationBuffer;

						nAgingNo = MAX_AGING + 1;
						i = nAgingTstCnt + 1;
						break;
					}

					char strJpgPath[MAX_PATH] = { 0 };
					char strRawPath[MAX_PATH] = { 0 };
					char strGlpPath[MAX_PATH] = { 0 };
					
					BYTE* pPatternCmpBuf = 0;
					BYTE* pRefBuffer;
					int nGetBitErrPosX, nGetBitErrPosY;

					ListOut("[GIS] Image Compare");
					BOOL bBitErrorChk;
					for (int nGisIndex = 0; nGisIndex < iCaptureCnt; nGisIndex++)
					{
						gClsAtResult.SetCurrentImageNo(nGisIndex+1);
						Parsing_ImageData(gpI2CSyncBuffer[nGisIndex]);

						if (nGisIndex % 3 == 0)
							pRefBuffer = ColorBuffer;
						else if (nGisIndex % 3 == 1)
							pRefBuffer = Pn9Buffer;
						else
							pRefBuffer = GradationBuffer;

						if (gClsCheetahBdCnt.GetDataFormat() == 8)
							pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop());
						else
							pPatternCmpBuf = gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2);

						bBitErrorChk = TRUE;
						for (int k = 0; k < gClsCheetahBdCnt.GetPxlCount(); k++)
						{
							if (pRefBuffer[k] != pPatternCmpBuf[k])
							{
								if (nAgingBitError[BITERROR_COUNT][nGisIndex - 1] == 0)
								{
									bBitErrorChk = FALSE;
									ListOut("Bit Error : %d ( %d, %d )", nGisIndex + 1, nGetBitErrPosX, nGetBitErrPosY);
									nAgingBitError[BITERROR_POS_X][nGisIndex - 1] = k % gClsCheetahBdCnt.GetDataXSize();
									nAgingBitError[BITERROR_POS_Y][nGisIndex - 1] = k / gClsCheetahBdCnt.GetDataXSize();
								}
								nAgingBitError[BITERROR_COUNT][nGisIndex - 1]++;
							}
						}

						if (bBitErrorChk != TRUE)
						{
							// Image Data Raw Save
							sprintf_s(strRawPath, "%s\\Raw%02d.raw", strLogFolderPath, nGisIndex + 1);
							funcSaveGisRawFileInAging(strRawPath, pPatternCmpBuf);

							// GLP Data Raw Save
							if (bGisGlpOn)
							{
								sprintf_s(strGlpPath, "%s\\Glp%02d.raw", strLogFolderPath, nGisIndex + 1);
								funcSaveGisRawFileInAging(strGlpPath, gpGlpSyncBuffer[nGisIndex], TRUE, stGisI2cInfo[nGisIndex].wGetGlpSizeV);
							}
						}
					}

					delete[] Pn9Buffer;
					delete[] ColorBuffer;
					delete[] GradationBuffer;
				}

				// Buffer Deallocation
				if (bGisGlpOn)
					delete[] pnGlpSizeV;
				for (int nGisIndex = 0; nGisIndex < iCaptureCnt; nGisIndex++)
				{
					delete[] gpI2CSyncBuffer[nGisIndex];
					delete[] gpGlpSyncBuffer[nGisIndex];
				}
			}

			// Cheetah Power Down Sequence
			if (BST_UNCHECKED == SendDlgItemMessage(ghAgingDlg, IDC_CHECK_AT_CHANGE_MODE, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.SeqSensorOff(nAgingNo, strGetHeaderTxt);
				Sleep(500);
			}

			// Save Log Data
			funcSaveAgingGisLogData(strLogFolderPath, nAgingBitError, bAgingCapture, nAgingNo, i, TRUE, iCaptureCnt);
		}
	}

	gbAgingTestSeqRun = FALSE;
	gnPlayMode = PLAYMODE_AGING_END;

	// Aging Test End Display
	memset(gpDataBuffer, 0, sizeof(gpDataBuffer));
	Parsing_ImageData(gpDataBuffer);

	SendMessage(GetDlgItem(ghAgingDlg, IDC_CHK_AT_TEST_START), BM_SETCHECK, BST_UNCHECKED, 0);
	funcUpdateUI_AT_TestStatus(ghAgingDlg, FALSE);

	return TRUE;
}