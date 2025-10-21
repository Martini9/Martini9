#include <Windows.h>
#include <Windowsx.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include <tchar.h>
#include <io.h>
#include <direct.h>
#include <conio.h>
#include "main.h"
#include "resource.h"
#include "dlgSensorVoltageSet.h"
#include "dlgSensorMCLKSet.h"
#include "dlgCurrentMeasure.h"
#include "dlgSensorIOSet.h"
#include "dlgGPIOControl.h"
#include "dlgAgingTest.h"
#include "dlgEngineerModeDebug.h"
#include "dlgOSTest.h"
#include <thread>
#include "HyAutoFocus.h"
#include "algorithm"

////Debug
//#ifdef _DEBUG
//#ifdef UNICODE
//#pragma comment(linker, "/entry:wWinMainCRTStartup /subsystem:console")?
//#else
//#pragma comment(linker, "/entry:WinMainCRTStartup /subsystem:console")
//#endif
//#endif

#define		MAX_OIS_READ	8000
#define		TRIGGER_NORMAL	0
#define		TRIGGER_VCH1	1
#define		TRIGGER_VCH2	2
#define		MAX_HW_TRIG_BUF_SIZE 50

HINSTANCE		ghInstApp;
HWND			ghMainDlg;
HWND			ghDisplayDlg;
HWND			ghDisplayDlg_CH2;
HBITMAP			g_hbit;

BOOL			gbEngineerMode;
int				gnFwMode;

char			gRootDir[MAX_PATH];
int				gnDeviceIndex;
int				gnPlayMode;
int				gnCurrentSensorNo;
int				gnAgingSensorNo[MAX_AGING] = { 0 };
int				gnSetTimer1 = 0, gnSetTimer2 = 0;
SENSOR_TEST		gSensorName;

std::string		gstrCurrentHeader = "None";
std::string		gstrAgingHeader[MAX_AGING];

// BYTE			gpDataBuffer[MAX_DATA_X * MAX_DATA_Y * 2];
// BYTE			gpRawBuffer[MAX_DATA_X * MAX_DATA_Y * 2];
// BYTE			gpBmpBuffer[MAX_DATA_X * MAX_DATA_Y * 3];
// BYTE			gpRefBuffer[MAX_DATA_X * MAX_DATA_Y * 2];

float fEyeScanData[65535];

int				gnCsvBuffer[MAX_DATA_X * MAX_DATA_Y];
BYTE*			gpDataBuffer = nullptr;
BYTE*			gpRawBuffer = nullptr;
BYTE*			gpBmpBuffer = nullptr;
BYTE* 			gpRefBuffer = nullptr;
BYTE*			gpI2CSyncBuffer[MAX_I2CSYNC_SIZE] = { nullptr, };
BYTE*			gpGlpSyncBuffer[MAX_I2CSYNC_SIZE] = { nullptr, };
BYTE*			gpHwTrigBuffer[MAX_HW_TRIG_BUF_SIZE] = { nullptr, };
DWORD*			gnHwTrigErrorInfos[MAX_HW_TRIG_BUF_SIZE];

CCheetahBdCnt	gClsCheetahBdCnt;
CImage			gClsImage;

#pragma region 1.Internal Functions for Multi Sensor Sections Test Sequence

std::vector<std::string> funcGetFileList(const char strSetFolderPath[MAX_PATH], const std::vector<std::string>& v_strExcludeList)
{
	std::vector<std::string> files;
	char searchPath[MAX_PATH];
	WIN32_FIND_DATAA findData;
	HANDLE hFind;

	snprintf(searchPath, MAX_PATH, "%s\\*.*", strSetFolderPath);
	hFind = FindFirstFileA(searchPath, &findData);
	if (hFind == INVALID_HANDLE_VALUE)
		return files;

	do 
	{
		const char* name = findData.cFileName;
		if (strcmp(name, ".") == 0 ||
			strcmp(name, "..") == 0)
			continue;

		// excludeList 에 있으면 skip
		if (std::find(v_strExcludeList.begin(), v_strExcludeList.end(), name) != v_strExcludeList.end())
			continue;

		// 파일만 가져오기 위한 조건문
		if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) 
			continue;

		// "HVS_Header..." 파일명만 저장
		if (strstr(findData.cFileName, "HVS_Header") != 0)
		{
			files.emplace_back(findData.cFileName);
		}
		
	} while (FindNextFileA(hFind, &findData));

	FindClose(hFind);
	return files;
}
void funcGetMultiSensorHeaderIni(HWND hDlg)
{
	char strNoMultiSensor[32] = "None";
	char strFolderPath[MAX_PATH] = { 0 };
	wsprintf(strFolderPath, "%s\\Ref\\%s", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);

	// gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName, HVS_Header
	std::string strSelectedSingleIni = gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName;
	strSelectedSingleIni += ".ini";
	std::vector<std::string> v_strExclude = { "HVS_Header.ini", strSelectedSingleIni };

	auto vecStrFiles = funcGetFileList(strFolderPath, v_strExclude);

	SendMessage(GetDlgItem(hDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET), CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(hDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)strNoMultiSensor);
	for (const auto& filename : vecStrFiles)
		SendDlgItemMessage(hDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, CB_ADDSTRING, 0, (LPARAM)filename.c_str());
	SendDlgItemMessage(hDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, CB_SETCURSEL, 0, 0);

	gstrCurrentHeader = "None";
	ListOut("[Selected Multi Sensor] : None");
}
std::string funcGetSelectedComboText(HWND hCombo)
{
	// 1) 현재 선택된 인덱스 가져오기
	LRESULT idx = SendMessageA(hCombo, CB_GETCURSEL, 0, 0);
	if (idx == CB_ERR) {
		return "";  // 선택된 항목이 없으면
	}

	// 2) 해당 인덱스의 텍스트 길이 가져오기
	int len = (int)SendMessageA(hCombo, CB_GETLBTEXTLEN, idx, 0);
	if (len <= 0) {
		return "";
	}

	// 3) std::string에 충분한 크기 확보
	std::string text;
	text.resize(len);

	// 4) 실제 텍스트 가져와서 내부 버퍼(&text[0])에 복사
	SendMessageA(hCombo, CB_GETLBTEXT, idx, reinterpret_cast<LPARAM>(&text[0]));

	return text;
}

#pragma endregion

int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpszCmdParam, int nCmdShow)
{
	WNDCLASS	wndClass;
	LPCTSTR		lpszClass;
	char		strFileTitle[MAX_PATH];
	const DWORD dwExStyle = 0;

	ghInstApp = hInstance;
	gnPlayMode = PLAYMODE_INIT - 1;

	gpDataBuffer = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
	gpRawBuffer = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
	gpBmpBuffer = new BYTE[MAX_DATA_X * MAX_DATA_Y * 3];
	gpRefBuffer = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
	
	if (!hPrevInstance)
	{
		wsprintf(strFileTitle, "[Cheetah] Image Display");

		lpszClass = (LPCTSTR)strFileTitle;

		wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
		//wndClass.hIcon = LoadIcon(hInstance, TEXT("HYCAPIcon"));
		wndClass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON));
		wndClass.lpszMenuName = NULL;
		wndClass.lpszClassName = lpszClass;

		wndClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
		wndClass.hInstance = hInstance;
		wndClass.style = CS_BYTEALIGNCLIENT | CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS;
		wndClass.lpfnWndProc = (WNDPROC)DIsplayDlgProc;
		wndClass.cbWndExtra = 0;
		wndClass.cbClsExtra = 0;

		if (!RegisterClass(&wndClass))
			return FALSE;
	}

	ghDisplayDlg = CreateWindowEx(dwExStyle, lpszClass,
		lpszClass,
		WS_OVERLAPPEDWINDOW | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZE,
		0, 0,
		640, 480,
		(HWND)NULL,
		(HMENU)NULL,
		hInstance,
		(LPSTR)NULL);
	ShowWindow(ghDisplayDlg, nCmdShow);

	DialogBox(hInstance, MAKEINTRESOURCE(IDD_DLG_MAIN), HWND_DESKTOP, MainDlgProc);

	return 0;
}


// Display Dialog Procedure
void Display_fps(HWND hDlg)
{
	static BOOL fps_first = TRUE;
	static LARGE_INTEGER start_time, end_time, freq;
	static int	display_count;
	double		gap;
	char		strDisplay[64];

	if (fps_first) {
		display_count = 0;
		QueryPerformanceCounter(&start_time);
		fps_first = FALSE;
	}
	else {
		QueryPerformanceCounter(&end_time);
		QueryPerformanceFrequency(&freq);
		gap = ((double)(end_time.QuadPart - start_time.QuadPart)) / ((double)freq.QuadPart);

		if (gap >= 2) { //up-date per 2 second
			fps_first = TRUE;
			memset(strDisplay, NULL, sizeof(strDisplay));
			sprintf_s(strDisplay, "%0.3f", (float)(display_count / gap));
			SetDlgItemText(hDlg, IDC_EDT_MAIN_FRAME_RATE, strDisplay);
		}
	}
	display_count++;
}


LONG WINAPI DIsplayDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case	WM_CREATE:
		// xPos = 0;
		// yPos = 0;
		// xMax = 640;
		// yMax = 480;
		return 0;

	case	WM_INITMENU:
		break;

	case	WM_CLOSE: {
		if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP)
			CHT_LVDS_Stop(gnDeviceIndex);
		CHT_LVDS_Close(gnDeviceIndex);
		CHT_CloseDevice();
		PostQuitMessage(0);
	}return 0;

	case	WM_DESTROY:
		PostQuitMessage(0);
		break;

	case	WM_PAINT: {
		PAINTSTRUCT		ps;
		HDC				hdc;
		hdc = BeginPaint(hwnd, &ps);
		gClsImage.DisplayImage(ghDisplayDlg, hdc, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		Display_fps(ghMainDlg);
		EndPaint(hwnd, &ps);
	}return 0;

	case	WM_TIMER:
		switch ((WPARAM)wParam)
		{
		case 1: {
			auto nTimeout = (gClsCheetahBdCnt.GetImgTimeout() / 500) * 2;
			if (nTimeout <= 0)	nTimeout = 4;

			if (gClsCheetahBdCnt.GetStdDevMode() != FALSE)
				gnSetTimer1 = 0;
			else
				gnSetTimer1++;

			if (gnSetTimer1 >= nTimeout) // Time Out : 500 * 30 [ms]
			{
				gnSetTimer1 = 0;
				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_AUTO_STOP, BM_GETCHECK, 0, 0))
				{
					ListOut("Fail : Image Capture Time Out");
					SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
					return 0;
				}
			}
		}break;
		case 2:
			break;
		case 3:
			break;
		}
		return 0;

	case WM_SIZE:
		return 0;

	case WM_LBUTTONDOWN:
		//Mx = LOWORD(lParam);
		//My = HIWORD(lParam);
		//bCapture = TRUE;
		SetCapture(hwnd);
		return 0;
		// Presses the mouse and move
	case WM_MOUSEMOVE:
		return 0;
		// end
	case WM_LBUTTONUP:
		//bCapture = FALSE;
		ReleaseCapture();
		return 0;

	} // switch
	return (long)DefWindowProc(hwnd, msg, wParam, lParam);
}

// Main Dialog Procedure
int funcLastSelectSensorRead(int nSensorCnt)
{
	int SelectMode = 0;
	char strFileName[MAX_PATH] = { 0 };

	HVS_Option_Read_String("HVS_SENSOR", "HVS_Sensor_Mode", "0", strFileName, MAX_PATH);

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

void funcSensorSetLoad()
{
	if (&gSensorName == NULL)	return;
	memset(&gSensorName, 0x00, sizeof(SENSOR_TEST));

	WIN32_FIND_DATA	findData;
	LPCTSTR			searchPath1;
	char			filename[MAX_PATH] = { 0 };
	char strRootDir[MAX_PATH];
	_getcwd(strRootDir, MAX_PATH);
	wsprintf(filename, (TEXT("%s\\Ref\\*.*")), strRootDir);
	searchPath1 = filename;

	HANDLE h = FindFirstFile(searchPath1, &findData);
	BOOL bContine = TRUE;
	int DirNum = 0;
	if (h != INVALID_HANDLE_VALUE)
	{
		while (bContine)
		{
			if (MAX_SENSORLIST <= DirNum) break;
			if (findData.cFileName[0] != '.' && (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && strlen(findData.cFileName) >= 3) {
				wsprintf(gSensorName.Sensor_Unit[DirNum].szSensorName, (TEXT("%s")), findData.cFileName);
				DirNum++;
			}
			bContine = FindNextFile(h, &findData);
		}
	}
	FindClose(h);
	gSensorName.iSenCount = DirNum;
}

void funcUpdateUI(HWND hDlg)
{
	int nI2cFormat, nI2cRadio;
	char strAddress[MAX_ADDRESS] = { 0 };

	// I2C Format RADIO BUTTON Initialize
	nI2cFormat = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_I2CMODE", 0);
	if (nI2cFormat == 0)			nI2cRadio = IDC_RDO_MAIN_I2C_8_8;
	else if (nI2cFormat == 1)	nI2cRadio = IDC_RDO_MAIN_I2C_8_16;
	else if (nI2cFormat == 2)	nI2cRadio = IDC_RDO_MAIN_I2C_16_8;
	else if (nI2cFormat == 3)	nI2cRadio = IDC_RDO_MAIN_I2C_16_16;
	else
	{
		nI2cRadio = IDC_RDO_MAIN_I2C_8_8;
		ListOut("Fail : Reading HVS_Header.ini");
	}
	CheckRadioButton(hDlg, IDC_RDO_MAIN_I2C_8_8, IDC_RDO_MAIN_I2C_16_16, nI2cRadio);

	SendDlgItemMessage(hDlg, IDC_CMB_MAIN_I2C_SPEED, CB_SETCURSEL, gClsCheetahBdCnt.GetI2cSpeed() - 1, 0L);

	// I2C Slave EDITBOX Initialize
	HVS_Header_Read_String("SENSOR_SET", "HVS_SENSOR_SLAVEADDR", "0x00", strAddress, MAX_ADDRESS);
	SetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_SLAVE, strAddress);

	// UI BUTTON Initialize
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_PLAY), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_STOP), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_AGING), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SAVE_IMG), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_VOLTAGE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_MCLK), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_CURRENT), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_IO), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_GPIO), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_I2C_WRITE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_I2C_READ), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_OIS_TEST_START), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_MAIN_OIS_EX), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_CHK_MAIN_OIS_DUAL_ID), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_EYESCAN_INIT), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_OPEN), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_EYESCAN_GET), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_FW_UPDATE), FALSE);
	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_OS_TEST), FALSE);
	EnableWindow(GetDlgItem(ghMainDlg, IDC_EDT_MAIN_MULTI_FRAME_CNT), FALSE);
	EnableWindow(GetDlgItem(ghMainDlg, IDC_BTN_MAIN_MULTI_FRAME_CAPTURE), FALSE);
	//	EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_ENGINEER_MODE_DEBUG),	FALSE);		

		// UI BUTTON Update
	if (gClsCheetahBdCnt.GetRxBdConnectStatus() && gClsCheetahBdCnt.GetTxBdConnectStatus())
	{
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_PLAY), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_STOP), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_AGING), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SAVE_IMG), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_VOLTAGE), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_MCLK), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_CURRENT), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_IO), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_GPIO), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_I2C_WRITE), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_I2C_READ), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_OIS_TEST_START), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_CHK_MAIN_OIS_EX), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_EYESCAN_INIT), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_SENSOR_OPEN), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_EYESCAN_GET), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_FW_UPDATE), TRUE);
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_OS_TEST), TRUE);
		//		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_ENGINEER_MODE_DEBUG),	TRUE);		
	}

	if (gClsCheetahBdCnt.GetRxBdConnectStatus())
		EnableWindow(GetDlgItem(hDlg, IDC_BTN_MAIN_FW_UPDATE), TRUE);
}

void funcBatchPreload(int nI2CSetMode, int nSensorSetIndex)
{
	// Batch Index
	std::vector<std::vector<regCommandSet>> vvRegisterSettings;

	// Batch Nmae ( Unified Ini File System with Batch Function )
	std::vector<std::shared_ptr<char>> strFileContents;
	const char* strRegContents[256];

	if (nI2CSetMode == I2CSET_LEGACY)
	{
		ListOut("Preload Mode : Legacy");
	}
	else if (nI2CSetMode == I2CSET_BATCH_INDEX)
	{
		ListOut("Preload Mode : Batch_Index");

		int nPrevSetSensorNo = gnCurrentSensorNo;
		for (int i = 0; i < gSensorName.iSenCount; i++) 
		{
			char strFilePath[2048];
			const char* pStrSettingName = gSensorName.Sensor_Unit[i].szSensorName;
			wsprintf(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, pStrSettingName, pStrSettingName);

			FILE* pf = nullptr;
			fopen_s(&pf, strFilePath, "r+");
			if (pf == nullptr)	continue;
			fseek(pf, 0, SEEK_END);
			long lFileLength = ftell(pf);
			rewind(pf);

			std::shared_ptr<char> arrSingleIniCmds(new char[lFileLength + 16], std::default_delete<char[]>());
			fread(arrSingleIniCmds.get(), lFileLength, 1, pf);
			fclose(pf);

			gnCurrentSensorNo = i;
			gClsCheetahBdCnt.ReadIni();

			auto vReg = ReadRegisterSetFile(arrSingleIniCmds.get(), "", gClsCheetahBdCnt.GetSlaveAddr(), gClsCheetahBdCnt.GetI2cMode(), TRUE);
			vvRegisterSettings.push_back(vReg);
		}
		gnCurrentSensorNo = nPrevSetSensorNo;

		if (vvRegisterSettings.size())
		{
#if 1
			auto ret = CHT_Batch_Preload(gnDeviceIndex, 0, vvRegisterSettings);
#else
			std::vector<regCommandSetPack> vPackage;
			for (auto& e : vvRegisterSettings) {
				regCommandSetPack pkg;
				pkg.count = e.size();
				pkg.pCommandList = e.data();
				vPackage.push_back(pkg);
			}
			auto ret = CHT_Batch_PreloadPtr(gnDeviceIndex, 0, vPackage.data(), vPackage.size());
#endif
			if (ret != TRUE)
				ListOut("%d = CHT_Batch_Preload() has fail!", ret);
		}
	}
	else if (nI2CSetMode == I2CSET_BATCH_NAME)
	{
		ListOut("Preload Mode : Batch_Name");

		for (int i = 0; i < gSensorName.iSenCount; i++) 
		{
			char strFilePath[2048];
			auto settingName = gSensorName.Sensor_Unit[i].szSensorName;
			wsprintf(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, settingName, settingName);

			FILE* pf = nullptr;
			fopen_s(&pf, strFilePath, "r+");
			if (pf == nullptr)	continue;
			fseek(pf, 0, SEEK_END);
			auto fileLength = ftell(pf);
			rewind(pf);
			std::shared_ptr<char> buf(new char[fileLength + 16], std::default_delete<char[]>());
			fread(buf.get(), fileLength, 1, pf);
			fclose(pf);

			strFileContents.push_back(buf);
			auto index = strFileContents.size() - 1;
			strRegContents[index] = buf.get();
		}
		
		auto ret = CHT_Batch_LoadSingleRegisterSettings(gnDeviceIndex, 0, strRegContents[nSensorSetIndex], gClsCheetahBdCnt.GetSlaveAddr(), gClsCheetahBdCnt.GetI2cMode(), TRUE);
	}
}

void funcDlgMainInit(HWND hDlg)
{
	int i;
	char chRxIndexNo[MAX_PATH] = { 0 };

	// Rx-B'd Index No. COMBOBOX Initialize
	for (i = 0; i < 4; i++)
	{
		wsprintf(chRxIndexNo, "%d", i);
		SendDlgItemMessage(hDlg, IDC_CMB_MAIN_RX_INDEX, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)chRxIndexNo);
	}
	SendDlgItemMessage(hDlg, IDC_CMB_MAIN_RX_INDEX, CB_SETCURSEL, gnDeviceIndex, 0L);

	for (i = 0; i < 10; i++)
	{
		wsprintf(chRxIndexNo, "%d00", i + 1);
		SendDlgItemMessage(hDlg, IDC_CMB_MAIN_I2C_SPEED, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)chRxIndexNo);
	}

	// Sensor Select COMBOBOX Initialize
	// ChangeSplite(&gSensorName);
	funcSensorSetLoad();
	for (i = 0; i < gSensorName.iSenCount; i++)
		SendDlgItemMessage(hDlg, IDC_CMB_MAIN_SENSOR_SELECT, CB_ADDSTRING, 0, (LPARAM)(LPCTSTR)gSensorName.Sensor_Unit[i].szSensorName);
	gnCurrentSensorNo = funcLastSelectSensorRead(gSensorName.iSenCount);
	SendDlgItemMessage(hDlg, IDC_CMB_MAIN_SENSOR_SELECT, CB_SETCURSEL, gnCurrentSensorNo, 0L);

	gClsCheetahBdCnt.m_enbBatchMode = 0;
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_ADDSTRING, 0, (LPARAM)"Legacy I2C mode");
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_ADDSTRING, 0, (LPARAM)"Normal Batch Exeution I2C mode");
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_ADDSTRING, 0, (LPARAM)"Burst Batch Exeution I2C mode");
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_ADDSTRING, 0, (LPARAM)"Preload Batch Index Exeution I2C mode");
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_ADDSTRING, 0, (LPARAM)"Preload Batch Name Exeution I2C mode");
	SendDlgItemMessage(hDlg, IDC_BATCHEXECUTION_SELECTION, CB_SETCURSEL, gClsCheetahBdCnt.m_enbBatchMode, 0);

	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AE_TYPES, CB_ADDSTRING, 0, (LPARAM)"0:D50");
	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AE_TYPES, CB_ADDSTRING, 0, (LPARAM)"1:Sfr");
	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AE_TYPES, CB_ADDSTRING, 0, (LPARAM)"2:Collimator");
	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AE_TYPES, CB_SETCURSEL, 0, 0);

	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AF_TYPES, CB_ADDSTRING, 0, (LPARAM)"0:Tenengrad");
	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AF_TYPES, CB_ADDSTRING, 0, (LPARAM)"1:Laplacian");
	SendDlgItemMessage(hDlg, IDC_BTN_MAIN_AF_TYPES, CB_SETCURSEL, 0, 0);

	SendDlgItemMessage(hDlg, IDC_COMBO_MAIN_BERT, CB_ADDSTRING, 0, (LPARAM)"NONE");
	SendDlgItemMessage(hDlg, IDC_COMBO_MAIN_BERT, CB_ADDSTRING, 0, (LPARAM)"PN9com + RSD");
	SendDlgItemMessage(hDlg, IDC_COMBO_MAIN_BERT, CB_ADDSTRING, 0, (LPARAM)"Only RSD");
	SendDlgItemMessage(hDlg, IDC_COMBO_MAIN_BERT, CB_SETCURSEL, 0, 0);

	gClsCheetahBdCnt.ReadIni();
	gnCurrentSensorNo = funcLastSelectSensorRead(gSensorName.iSenCount);
	if (gClsCheetahBdCnt.SeqRxBdConnect() == TRUE)		// Rx-B'd Connect
		funcBatchPreload(gClsCheetahBdCnt.m_enbBatchMode, gnCurrentSensorNo);
	SendMessage(GetDlgItem(hDlg, IDC_CHK_MAIN_AUTO_STOP), BM_SETCHECK, BST_CHECKED, 0);
	gClsCheetahBdCnt.ReadIni();		// Read ini.file

	funcUpdateUI(hDlg);
	gbEngineerMode = FALSE;

	funcGetMultiSensorHeaderIni(hDlg);
}

void funcSnapshot(HWND hDlg)
{
	if (gnPlayMode == PLAYMODE_PLAY)
	{
		KillTimer(ghDisplayDlg, 1);  //Timer stop during snapshot
		if (!gClsImage.SaveImageToFile(hDlg, g_hbit, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY())) {
			ListOut("Fail : Couldn't Save Image File");
		}
		SetTimer(ghDisplayDlg, 1, 500, NULL);
	}
}

void funcI2cWrite(HWND hDlg)
{
	DWORD	wRegSlv;
	DWORD	wRegAddr;
	DWORD	wRegData;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];
	int		nI2cMode = 0;

	GetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);
	GetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_DATA, strRegData, MAX_VALUE);
	sscanf_s(strRegData, "%x", &wRegData);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;


	if (!gClsCheetahBdCnt.I2cWrite(nI2cMode, wRegSlv, wRegAddr, wRegData))
		ListOut("Fail : I2C Write, Addr=0x%x Data=0x%x", wRegAddr, wRegData);

}

void funcI2cRead(HWND hDlg)
{
	int		nRegData = 0, nI2cMode = 0;
	int	wRegSlv;
	int	wRegAddr;
	char	strRegSlv[MAX_VALUE];
	char	strRegAddr[MAX_VALUE];
	char	strRegData[MAX_VALUE];

	GetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_SLAVE, strRegSlv, MAX_VALUE);
	sscanf_s(strRegSlv, "%x", &wRegSlv);
	GetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_ADDR, strRegAddr, MAX_VALUE);
	sscanf_s(strRegAddr, "%x", &wRegAddr);

	if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_8_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_8_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT8_BIT16;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_16_8, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT8;
	else if (BST_CHECKED == SendDlgItemMessage(hDlg, IDC_RDO_MAIN_I2C_16_16, BM_GETCHECK, 0, 0))
		nI2cMode = BIT16_BIT16;

	nRegData = gClsCheetahBdCnt.I2cRead(nI2cMode, wRegSlv, wRegAddr);
	if (nRegData == -1)
		ListOut("Fail : I2C Read, Addr=0x%x", wRegAddr);
	else
	{
		sprintf_s(strRegData, "%x", nRegData);
		SetDlgItemText(hDlg, IDC_EDT_MAIN_I2C_DATA, strRegData);
	}
}


BOOL CALLBACK DIsplayCH2_DlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam)
{
	PAINTSTRUCT		ps;
	HDC				hdc;
	RECT			rectDisplayDlg;
	int				nWidth_DispDlg, nHeight_DispDlg;

	switch (msg)
	{
	case WM_INITDIALOG:
		ghDisplayDlg_CH2 = hDlg;
		GetWindowRect(ghDisplayDlg, &rectDisplayDlg);
		nWidth_DispDlg = (int)(rectDisplayDlg.right - rectDisplayDlg.left);
		nHeight_DispDlg = (int)(rectDisplayDlg.bottom - rectDisplayDlg.top);
		MoveWindow(hDlg, (int)rectDisplayDlg.left, (int)rectDisplayDlg.bottom, nWidth_DispDlg, nHeight_DispDlg, TRUE);
		break;

	case	WM_PAINT:
		hdc = BeginPaint(hDlg, &ps);
		gClsImage.DisplayImage(hDlg, hdc, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		EndPaint(hDlg, &ps);
		return 0;

	case	WM_TIMER:
		switch ((WPARAM)wParam)
		{
		case 1:
			if (gClsCheetahBdCnt.GetStdDevMode() != FALSE)
				gnSetTimer2 = 0;
			else
				gnSetTimer2++;

			if (gnSetTimer2 >= 10) // Time Out : 500 * 10 [ms]
			{
				gnSetTimer2 = 0;

				ListOut("Fail : Image Capture Time Out");
				SendMessage(ghMainDlg, WM_COMMAND, IDC_BTN_MAIN_STOP, 0);
				return 0;
			}
			break;
		case 2:
			break;
		case 3:
			break;
		}
		return 0;

	case WM_CLOSE:
		EndDialog(hDlg, 0);
		break;
	}

	return FALSE;
}

void HwTrgAcquireCallback(LPVOID caller, int nBoard, int nCount, BYTE* img, DWORD* error) {
	Parsing_ImageData(img);
	DWORD sdpFrameId = error[24];
	ListOut("Trig : %dth, FrameID : %d acquired!", nCount, sdpFrameId);
	//if terminated this function, the buffer of img and error will be release.
}

INT_PTR WINAPI MainDlgProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam)
{
	RECT		rectMainDlg;
	RECT		rectDisplayDlg;
	int			nWidth_DispDlg, nHeight_DispDlg, nI2cSpeed;
	BOOL		bEngineerMode;
	HWND		hEngDlg = NULL, hDisPlay_CH2 = NULL, hCurrentDlg = NULL;;

	switch (iMessage)
	{
	case WM_INITDIALOG:
		ghMainDlg = hWnd;
		_getcwd(gRootDir, MAX_PATH);	// SDP Program File Path
		gnDeviceIndex = HVS_Option_Read_Int("BOARD_SET", "INDEX_NUM", 0);	// Read Rx-B'd Index Number from HVS_OPTION.ini
		bEngineerMode = HVS_Option_Read_Int("BOARD_SET", "ENGINEER_MODE", 0);
		ShowWindow(GetDlgItem(hWnd, IDC_BTN_MAIN_ENGINEER_MODE_DEBUG), bEngineerMode);

		gnPlayMode = PLAYMODE_INIT - 1;		// SDP Program Mode Init

		// Move Display Dialog to the right side of Main Dialog
		GetWindowRect(ghMainDlg, &rectMainDlg);
		GetWindowRect(ghDisplayDlg, &rectDisplayDlg);
		nWidth_DispDlg = (int)(rectDisplayDlg.right - rectDisplayDlg.left);
		nHeight_DispDlg = (int)(rectDisplayDlg.bottom - rectDisplayDlg.top);
		MoveWindow(ghDisplayDlg, (int)rectMainDlg.right, (int)rectMainDlg.top, nWidth_DispDlg, nHeight_DispDlg, TRUE);

		funcDlgMainInit(hWnd);			// UI Initialize
		// gClsCheetahBdCnt.SeqRegisterSetBatch_Preloading_Depth();
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
			// New DIALOG
		case IDC_BTN_MAIN_SENSOR_VOLTAGE:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_SENSOR_VOLTAGE_SET), hWnd, (DLGPROC)SensorVoltageSetDlgProc);
			break;
		case IDC_BTN_MAIN_SENSOR_MCLK:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_SENSOR_MCLK_SET), hWnd, (DLGPROC)SensorMCLKSetDlgProc);
			break;
		case IDC_BTN_MAIN_CURRENT:
			//DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_CURRENT_MEASUREMENT), hWnd, (DLGPROC)CurrentMeasureDlgProc);
			hCurrentDlg = CreateDialog(ghInstApp, MAKEINTRESOURCE(IDD_DLG_CURRENT_MEASUREMENT), hWnd, (DLGPROC)CurrentMeasureDlgProc);
			ShowWindow(hCurrentDlg, SW_SHOW);
			break;
		case IDC_BTN_MAIN_SENSOR_IO:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_SENSOR_IO), hWnd, (DLGPROC)SensorIOSetDlgProc);
			break;
		case IDC_BTN_MAIN_GPIO:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_GPIO), hWnd, (DLGPROC)GpioControlDlgProc);
			break;
		case IDC_BTN_MAIN_AGING:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_AGING_TEST), hWnd, (DLGPROC)AgingTestDlgProc);
			break;
		case IDC_BTN_MAIN_OS_TEST:
			DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_OS_TEST), hWnd, (DLGPROC)OSTestDlgProc);
			break;
		case IDC_BTN_MAIN_FW_UPDATE:
			if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_RDO_MAIN_FW_UPDATE_TX, BM_GETCHECK, 0, 0))
				gnFwMode = FW_UPDATE_TX;
			else
				gnFwMode = FW_UPDATE_RX;

			CreateThread(NULL, 0, ThreadFWSeq, 0, 0, 0);
			break;
		case IDC_BTN_MAIN_ENGINEER_MODE_DEBUG:
			//DialogBox(ghInstApp, MAKEINTRESOURCE(IDD_DLG_ENGINEER), hWnd, (DLGPROC)EngineerModeDebugDlgProc);
			if (!gbEngineerMode)
			{
				hEngDlg = CreateDialog(ghInstApp, MAKEINTRESOURCE(IDD_DLG_ENGINEER), hWnd, (DLGPROC)EngineerModeDebugDlgProc);
				ShowWindow(hEngDlg, SW_SHOW);
			}
			else
				SetFocus(hEngDlg);
			break;

			// COMBOBOX
		case IDC_CMB_MAIN_RX_INDEX:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				gnDeviceIndex = (int)SendDlgItemMessage(hWnd, IDC_CMB_MAIN_RX_INDEX, CB_GETCURSEL, 0, 0L);
				HVS_Option_Write_Int("BOARD_SET", "INDEX_NUM", gnDeviceIndex);
				if (gClsCheetahBdCnt.SeqRxBdConnect() == TRUE)	// Rx-B'd Connect
					funcBatchPreload(gClsCheetahBdCnt.m_enbBatchMode, gnCurrentSensorNo);
				funcUpdateUI(hWnd);
			}
			break;
		case IDC_CMB_MAIN_SENSOR_SELECT:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				gnCurrentSensorNo = (int)SendDlgItemMessage(hWnd, IDC_CMB_MAIN_SENSOR_SELECT, CB_GETCURSEL, 0, 0L);
				HVS_Option_Write_String("HVS_SENSOR", "HVS_Sensor_Mode", gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);
				// gClsCheetahBdCnt.SeqRegisterSetBatch_Preloading_Depth();
				gClsCheetahBdCnt.ReadIni();

				funcGetMultiSensorHeaderIni(hWnd);
				funcUpdateUI(hWnd);
			}
			break;

		case IDC_CMB_MAIN_I2C_SPEED:
			if (CBN_SELCHANGE == HIWORD(wParam))
			{
				nI2cSpeed = (int)SendDlgItemMessage(hWnd, IDC_CMB_MAIN_I2C_SPEED, CB_GETCURSEL, 0, 0L);
				HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_I2CSPEED", nI2cSpeed + 1);
				gClsCheetahBdCnt.SetI2cSpeed(nI2cSpeed + 1);
				CHT_I2C_SYS_Set_Clock(gnDeviceIndex, nI2cSpeed + 1);
			}
			break;
		case IDC_CHK_MAIN_MULTI_FRAME:
			{
				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_MULTI_FRAME, BM_GETCHECK, 0, 0)) {
					EnableWindow(GetDlgItem(ghMainDlg, IDC_EDT_MAIN_MULTI_FRAME_CNT), TRUE);
					EnableWindow(GetDlgItem(ghMainDlg, IDC_BTN_MAIN_MULTI_FRAME_CAPTURE), TRUE);
				}
				else
				{
					EnableWindow(GetDlgItem(ghMainDlg, IDC_EDT_MAIN_MULTI_FRAME_CNT), FALSE);
					EnableWindow(GetDlgItem(ghMainDlg, IDC_BTN_MAIN_MULTI_FRAME_CAPTURE), FALSE);
				}
			}
			break;
			// BUTTON
		case IDC_BTN_MAIN_PLAY:
			gClsCheetahBdCnt.ReadIni();
			gClsCheetahBdCnt.SetHwTrigModeOn(FALSE);
			CreateThread(NULL, 0, ThreadPlaySeq, 0, 0, 0);
			EnableWindow(GetDlgItem(ghMainDlg, IDC_CHK_MAIN_MULTI_FRAME), FALSE);
			break;

		case IDC_BTN_MAIN_STOP:
			CreateThread(NULL, 0, ThreadStopSeq, 0, 0, 0);
			EnableWindow(GetDlgItem(ghMainDlg, IDC_CHK_MAIN_MULTI_FRAME), TRUE);
			break;

		case IDC_BTN_MAIN_MULTI_FRAME_CAPTURE:{
				int nFrameCnt = GetDlgItemInt(hWnd, IDC_EDT_MAIN_MULTI_FRAME_CNT, NULL, FALSE);
				int nRetValGetFrame;
				DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
				DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

				if (nFrameCnt < 9)
				{
					for (int i = 0; i < nFrameCnt; i++) {
						gpHwTrigBuffer[i] = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
						gnHwTrigErrorInfos[i] = new DWORD[25];
					}

					nRetValGetFrame = CHT_LVDS_GetMultiFrameEx(gnDeviceIndex, gClsCheetahBdCnt.GetVirtualChannel(), dwCount, nFrameCnt, gpHwTrigBuffer, gnHwTrigErrorInfos, TRUE);
					ListOut("CHT_LVDS_GetMultiFrameEx : %d", nRetValGetFrame);
					ListOut("Get Frame count : %d", nFrameCnt);

					if (nRetValGetFrame == TRUE) {
						for (int i = 0; i < nFrameCnt; i++) {
							sprintf_s(gClsImage.m_strDisplayMessage, "Frame No : %d", gnHwTrigErrorInfos[i][24]);
							Parsing_ImageData(gpHwTrigBuffer[i]);
							ListOut("Frame No : %d", gnHwTrigErrorInfos[i][24]);
						}
					}
				}
				else
					ListOut("Frame Count Limit : 8");
			}
			break;

		case IDC_CHECK_HW_TRIG_INIT:
			if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_HW_TRIG_INIT, BM_GETCHECK, 0, 0)) {
				for (int i = 0; i < MAX_HW_TRIG_BUF_SIZE; i++) {
				gpHwTrigBuffer[i] = new BYTE[MAX_DATA_X * MAX_DATA_Y * 2];
				gnHwTrigErrorInfos[i] = new DWORD[25];
				}
			}
			else {
				for (int i = 0; i < MAX_HW_TRIG_BUF_SIZE; i++) {
					delete[] gpHwTrigBuffer[i];
					delete[] gnHwTrigErrorInfos[i];
				}
			}
			break;

		case IDC_BTN_MAIN_HW_TRIG_STREAM_ON:
		{
			char strGetHeaderTxt[MAX_PATH] = { 0 };
			gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);

			int nSensorOn = 0;
			gClsCheetahBdCnt.ReadIni();
			gClsCheetahBdCnt.SetHwTrigModeOn(TRUE);

			nSensorOn = gClsCheetahBdCnt.SeqSensorOn(0, strGetHeaderTxt);
			if (nSensorOn != TRUE)
				gClsCheetahBdCnt.SeqSensorOff(0, strGetHeaderTxt);
			else
				ListOut("[Sensor ON] PASS");
		}
			break;

		case IDC_BTN_MAIN_HW_TRIG_START: if (1) {
			if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_HW_TRIG_START, BM_GETCHECK, 0, 0)) {
				DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
				DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());
				int nImgCnt = 1000000;
				BOOL bRetVal = CHT_LVDS_HwTrigger_Start_Callback(gnDeviceIndex, TRIGGER_NORMAL, dwCount, nImgCnt, hWnd, HwTrgAcquireCallback, TRUE);
				ListOut("HW Trigger Start : %s", bRetVal == TRUE ? "PASS" : "FAIL");
			}
			else {
				int nFrameCnt = 0;
				BOOL bRetVal = CHT_LVDS_HwTrigger_Status(gnDeviceIndex, &nFrameCnt);
				ListOut("HW Trigger Status : %d[%d]", nFrameCnt, bRetVal);

				bRetVal = CHT_LVDS_HwTrigger_Stop(gnDeviceIndex);
				ListOut("HW Trigger Stop : %s", bRetVal == TRUE ? "PASS" : "FAIL");

				FILE* fpRawFile;
				char	strFolderPath[MAX_PATH] = { 0 };
				char	strFilePath[MAX_PATH] = { 0 };
				SYSTEMTIME	time;
				GetLocalTime(&time);


				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_HW_TRIG_DEBUG, BM_GETCHECK, 0, 0)) {
					int nIndex = nFrameCnt;
					if (nIndex > MAX_HW_TRIG_BUF_SIZE)	nIndex = MAX_HW_TRIG_BUF_SIZE;

					sprintf_s(strFolderPath, "%s\\Log", gRootDir);
					CreateDirectory(strFolderPath, NULL);
					sprintf_s(strFolderPath, "%s\\HW_Trigger", strFolderPath);
					CreateDirectory(strFolderPath, NULL);
					sprintf_s(strFolderPath, "%s\\%04d%02d%02d_%02d%02d%02d", strFolderPath, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
					CreateDirectory(strFolderPath, NULL);

					int nChtBdCntTotalSizeY = gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm();

					for (int i = 0; i < nIndex; i++) 
					{
						sprintf_s(strFilePath, "%s\\%d.raw", strFolderPath, i);
						if (fopen_s(&fpRawFile, strFilePath, "wb"))
							ListOut("Fail : Save Raw File Path Open Error[%d]", i);
						else {
							if (8 == gClsCheetahBdCnt.GetDataFormat()) {		//8Bit mode
								gClsImage.Make8BitFunction(gpHwTrigBuffer[i], gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
								fwrite(gpRawBuffer, sizeof(char), gClsCheetahBdCnt.GetSizeX() * nChtBdCntTotalSizeY, fpRawFile);
							}
							else if (10 == gClsCheetahBdCnt.GetDataFormat())//10Bit Mode
							{
								gClsImage.Make10BitFunction(gpHwTrigBuffer[i], gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
								fwrite(gpRawBuffer, sizeof(WORD), gClsCheetahBdCnt.GetSizeX() * nChtBdCntTotalSizeY, fpRawFile);
							}
							fclose(fpRawFile);
						}
					}
				}

			}

		}else {
			std::thread th([&]() {
				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_HW_TRIG_START, BM_GETCHECK, 0, 0))
				{
					DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
					DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());
					int nImgCnt = 5;
					BOOL bRetVal = TRUE;

					for (int i = 0; i < 50; i++) {
						for (int j = 0; j < 25; j++) {
							gnHwTrigErrorInfos[i][j] = 0;
						}
					}

					bRetVal = CHT_LVDS_HwTrigger_Start(gnDeviceIndex, TRIGGER_NORMAL, dwCount, nImgCnt, gpHwTrigBuffer, gnHwTrigErrorInfos, TRUE);
					ListOut("HW Trigger Start : %s", bRetVal == TRUE ? "PASS" : "FAIL");
				}
				else
				{
					BOOL bRetVal = TRUE;
					bRetVal = CHT_LVDS_HwTrigger_Stop(gnDeviceIndex);
					ListOut("HW Trigger Stop : %s", bRetVal == TRUE ? "PASS" : "FAIL");

					FILE* fpRawFile;
					char	strFolderPath[MAX_PATH] = { 0 };
					char	strFilePath[MAX_PATH] = { 0 };
					SYSTEMTIME	time;
					GetLocalTime(&time);

					int nFrameCnt = 0;
					bRetVal = CHT_LVDS_HwTrigger_Status(gnDeviceIndex, &nFrameCnt);
					ListOut("HW Trigger Status : %d[%d]", nFrameCnt, bRetVal);

					if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_HW_TRIG_DEBUG, BM_GETCHECK, 0, 0)) {
						int nIndex = nFrameCnt;
						if (nIndex > MAX_HW_TRIG_BUF_SIZE)	nIndex = MAX_HW_TRIG_BUF_SIZE;

						sprintf_s(strFolderPath, "%s\\Log", gRootDir);
						CreateDirectory(strFolderPath, NULL);
						sprintf_s(strFolderPath, "%s\\HW_Trigger", strFolderPath);
						CreateDirectory(strFolderPath, NULL);
						sprintf_s(strFolderPath, "%s\\%04d%02d%02d_%02d%02d%02d", strFolderPath, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
						CreateDirectory(strFolderPath, NULL);

						int nChtBdCntTotalSizeY = gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm();

						for (int i = 0; i < nIndex; i++) 
						{
							sprintf_s(strFilePath, "%s\\%d.raw", strFolderPath, i);
							if (fopen_s(&fpRawFile, strFilePath, "wb"))
								ListOut("Fail : Save Raw File Path Open Error[%d]", i);
							else {
								if (8 == gClsCheetahBdCnt.GetDataFormat()) {		//8Bit mode
									gClsImage.Make8BitFunction(gpHwTrigBuffer[i], gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
									fwrite(gpRawBuffer, sizeof(char), gClsCheetahBdCnt.GetSizeX() * nChtBdCntTotalSizeY, fpRawFile);
								}
								else if (10 == gClsCheetahBdCnt.GetDataFormat())//10Bit Mode
								{
									gClsImage.Make10BitFunction(gpHwTrigBuffer[i], gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
									fwrite(gpRawBuffer, sizeof(WORD), gClsCheetahBdCnt.GetSizeX() * nChtBdCntTotalSizeY, fpRawFile);
								}
								fclose(fpRawFile);
							}
							ListOut("[ErrorInfo_%d]%d %d %d %d %d", i + 1, gnHwTrigErrorInfos[i][20], gnHwTrigErrorInfos[i][21], gnHwTrigErrorInfos[i][22], gnHwTrigErrorInfos[i][23], gnHwTrigErrorInfos[i][24]);
						}

						if (bRetVal < -9)
							ListOut("[ErrorInfo_%d]%d %d %d %d %d", nIndex + 1, gnHwTrigErrorInfos[nIndex][20], gnHwTrigErrorInfos[nIndex][21], gnHwTrigErrorInfos[nIndex][22], gnHwTrigErrorInfos[nIndex][23], gnHwTrigErrorInfos[nIndex][24]);
					}
				}
				});
			th.detach();
		}break;


			break;

		case IDC_BTN_MAIN_HW_TRIG_STATUS:
		{
			int nFrameCnt = 0;
			BOOL bRetVal = TRUE;
			bRetVal = CHT_LVDS_HwTrigger_Status(gnDeviceIndex, &nFrameCnt);
			ListOut("HW Trigger Status : %d[%d]", nFrameCnt, bRetVal);
		}
			break;

		case IDC_BTN_MAIN_SAVE_IMG:
			funcSnapshot(ghMainDlg);
			break;

		case IDC_BTN_MAIN_OIS_TEST_START:
			//if(gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP)
			CreateThread(NULL, 0, ThreadOisSeq, 0, 0, 0);
			break;
		case IDC_BTN_MAIN_CLEAR_LISTOUT:
			SendDlgItemMessage(hWnd, IDC_LISTOUT, LB_RESETCONTENT, 0, 0);
			break;
		case IDC_BTN_MAIN_I2C_WRITE:
			funcI2cWrite(hWnd);
			break;

		case IDC_BTN_MAIN_AF_SET: {
				auto roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_WIDTH", 0, 0);
				auto roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTX", 0, 0);
				auto roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_HEIGHT", 0, 0);
				auto roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTY", 0, 0);
				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AF_TYPES, CB_GETCURSEL, 0, 0);

				AutoFocusParameters p;
				if (selected == 0)	p.modeOfScore = AutoFocusParameters::CHT_AF_Tenengrad;
				else if (selected == 1) p.modeOfScore = AutoFocusParameters::CHT_AF_Laplacian;

				p.cfaOrder = gClsCheetahBdCnt.GetOutMode();
				p.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
				p.roiSizeX = roiSizeX;
				p.roiSizeY = roiSizeY;
				p.roiStartX = roiStartX;
				p.roiStartY = roiStartY;
				p.imgSizeX = gClsCheetahBdCnt.GetSizeX();
				p.imgSizeY = gClsCheetahBdCnt.GetSizeY();
				p.nDataFormat = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_DATA_BIT", 10, 0);
				p.n12bitMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_12bit_Mode", 0, 0);

				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_AF_DEBUG_MODE, BM_GETCHECK, 0, 0))
					p.DebugMode = TRUE;
				else
					p.DebugMode = FALSE;

				auto ret = CHT_ISP_FocusScore_Set(gnDeviceIndex, &p);
				ListOut("AF Focus Start %s", ret == TRUE?"PASS":"FAIL");
			}break;
		case IDC_BTN_MAIN_AF_READ:{
			std::thread th([&]() {
				int nPlayMode = gnPlayMode;

				int64_t scoreFocus = 0;
				auto roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_WIDTH", gClsCheetahBdCnt.GetSizeX(), 0);
				auto roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTX", 0, 0);
				auto roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_HEIGHT", gClsCheetahBdCnt.GetSizeY(), 0);
				auto roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTY", 0, 0);
				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AF_TYPES, CB_GETCURSEL, 0, 0);

				AutoFocusParameters p;
				if (selected == 0)	p.modeOfScore = AutoFocusParameters::CHT_AF_Tenengrad;
				else if (selected == 1) p.modeOfScore = AutoFocusParameters::CHT_AF_Laplacian;

				p.cfaOrder = gClsCheetahBdCnt.GetOutMode();
				p.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
				p.roiSizeX = roiSizeX;
				p.roiSizeY = roiSizeY;
				p.roiStartX = roiStartX;
				p.roiStartY = roiStartY;
				p.imgSizeX = gClsCheetahBdCnt.GetSizeX();
				p.imgSizeY = gClsCheetahBdCnt.GetSizeY();
				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_AF_DEBUG_MODE, BM_GETCHECK, 0, 0)) {
					gnPlayMode = PLAYMODE_SKIP;
					Sleep(100);

					int nMultiplyX = 0;
					DWORD dwXsize = 0, dwCount = 0;

					if (gClsCheetahBdCnt.GetDataFormat() == 8)			nMultiplyX = 1;		// YUV
					else if (gClsCheetahBdCnt.GetDataFormat() == 10)	nMultiplyX = 2;		// 8bit
					else if (gClsCheetahBdCnt.GetDataFormat() == 12)	nMultiplyX = 2;		// 10-12bit
					gClsCheetahBdCnt.CalDummySize();
					dwXsize = nMultiplyX * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.GetDummySize());
					dwCount = dwXsize * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

					p.DebugMode = TRUE;
					p.dwImgSize = dwCount;
					p.nDummySize = gClsCheetahBdCnt.GetDummySize();
				}
				else
					p.DebugMode = FALSE;

				auto ret = CHT_ISP_FocusScore_Read(gnDeviceIndex, &p, &scoreFocus);
				ListOut("AF Focus Read %s[%lld]", ret == TRUE ? "PASS" : "FAIL", scoreFocus);
				gnPlayMode = nPlayMode;
				});
			th.detach();
		}break;

		case IDC_BTN_MAIN_AF_SCAN:{
			std::thread th([&]() {
				int nPlayMode = gnPlayMode;

				int64_t scoreFocus[2048] = { 0, };
				int nStabilization_Time = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_Stabilization_Time", 0, 0);
				int nScanLower = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ScanLower", 0, 0);
				int nScanUpper = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ScanUpper", 0, 0);
				auto roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_WIDTH", gClsCheetahBdCnt.GetSizeX(), 0);
				auto roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTX", 0, 0);
				auto roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_HEIGHT", gClsCheetahBdCnt.GetSizeY(), 0);
				auto roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTY", 0, 0);
				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AF_TYPES, CB_GETCURSEL, 0, 0);

				AutoFocusParameters p;
				if (selected == 0)	p.modeOfScore = AutoFocusParameters::CHT_AF_Tenengrad;
				else if (selected == 1) p.modeOfScore = AutoFocusParameters::CHT_AF_Laplacian;

				p.cfaOrder = gClsCheetahBdCnt.GetOutMode();
				p.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
				p.roiSizeX = roiSizeX;
				p.roiSizeY = roiSizeY;
				p.roiStartX = roiStartX;
				p.roiStartY = roiStartY;
				p.imgSizeX = gClsCheetahBdCnt.GetSizeX();
				p.imgSizeY = gClsCheetahBdCnt.GetSizeY();

				gnPlayMode = PLAYMODE_SKIP;
				Sleep(100);

				int nRetVal = TRUE;
				int nMultiplyX = 0;
				DWORD dwXsize = 0, dwCount = 0;

				if (gClsCheetahBdCnt.GetDataFormat() == 8)			nMultiplyX = 1;		// YUV
				else if (gClsCheetahBdCnt.GetDataFormat() == 10)	nMultiplyX = 2;		// 8bit
				else if (gClsCheetahBdCnt.GetDataFormat() == 12)	nMultiplyX = 2;		// 10-12bit
				gClsCheetahBdCnt.CalDummySize();
				dwXsize = nMultiplyX * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.GetDummySize());
				dwCount = dwXsize * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

				if (nScanUpper > 2048)	nScanUpper = 2048;

				for (int nDacCode = nScanLower; nDacCode < nScanUpper; nDacCode++) {
					nRetVal = gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(nDacCode) & 0x7ff);
					if (nRetVal != TRUE)	ListOut("VCM Move[%d] FAIL", nDacCode);
					Sleep(nStabilization_Time);

					auto ret = CHT_ISP_FocusScore_Read(gnDeviceIndex, &p, &scoreFocus[nDacCode]);
					if (nRetVal != TRUE)	ListOut("AF Focus Read[%d] FAIL", nDacCode);
				}

				FILE* fpLogFile;
				char	strFolderPath[MAX_PATH] = { 0 };
				char	strFileName[MAX_PATH] = { 0 };
				SYSTEMTIME	time;
				GetLocalTime(&time);

				sprintf_s(strFolderPath, "%s\\Log", gRootDir);
				CreateDirectory(strFolderPath, NULL);
				sprintf_s(strFolderPath, "%s\\AF_TEST", strFolderPath);
				CreateDirectory(strFolderPath, NULL);

				sprintf_s(strFileName, "%s\\AfScan%04d%02d%02d_%02d%02d%02d.csv", strFolderPath, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
				if (!fopen_s(&fpLogFile, strFileName, "a+"))
				{
					fprintf_s(fpLogFile, "Score mode, %s,\n", selected == 0 ? "Tenengrad" : "Laplacian");
					fprintf_s(fpLogFile, "ROI_Start_X, %d,\n", roiStartX);
					fprintf_s(fpLogFile, "ROI_Size_X, %d,\n", roiSizeX);
					fprintf_s(fpLogFile, "ROI_Start_Y, %d,\n", roiStartY);
					fprintf_s(fpLogFile, "ROI_Size_Y, %d,\n", roiSizeY);
					fprintf_s(fpLogFile, "\n");

					fprintf_s(fpLogFile, "Dac Code, Result Score,\n");
					for (int nDacCode = nScanLower; nDacCode < nScanUpper; nDacCode++)
						fprintf_s(fpLogFile, "%d,%lld,\n", static_cast<uint16_t>(nDacCode) & 0x7ff, scoreFocus[nDacCode]);
					fprintf_s(fpLogFile, "\n");
					fclose(fpLogFile);
				}

				gnPlayMode = nPlayMode;
				});
			th.detach();
		}break;

		case IDC_BTN_MAIN_AF_SEARCH: {
			std::thread th([&]() {
				int nPlayMode = gnPlayMode;
				int nRetVal = TRUE;

				int64_t scoreFocus[2048] = { 0, };
				int nDacCode[2048] = { 0, };
				int nIndex = 0;
				int nPSearch_Cnt = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_PeakSearch_Count", 9, 0);
				int nStabilization_Time = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_Stabilization_Time", 0, 0);
				int nStartDac = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_SEARCH_START", 0, 0);
				int nStep = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_SEARCH_STEP", 0, 0);
				int nCount = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_SEARCH_COUNT", 0, 0);
				auto roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_WIDTH", gClsCheetahBdCnt.GetSizeX(), 0);
				auto roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTX", 0, 0);
				auto roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_HEIGHT", gClsCheetahBdCnt.GetSizeY(), 0);
				auto roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AF_ROI_STARTY", 0, 0);
				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AF_TYPES, CB_GETCURSEL, 0, 0);

				AutoFocusParameters p;
				if (selected == 0)	p.modeOfScore = AutoFocusParameters::CHT_AF_Tenengrad;
				else if (selected == 1) p.modeOfScore = AutoFocusParameters::CHT_AF_Laplacian;

				p.cfaOrder = gClsCheetahBdCnt.GetOutMode();
				p.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
				p.roiSizeX = roiSizeX;
				p.roiSizeY = roiSizeY;
				p.roiStartX = roiStartX;
				p.roiStartY = roiStartY;
				p.imgSizeX = gClsCheetahBdCnt.GetSizeX();
				p.imgSizeY = gClsCheetahBdCnt.GetSizeY();
				if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHECK_AF_DEBUG_MODE, BM_GETCHECK, 0, 0)) {
					gnPlayMode = PLAYMODE_SKIP;
					Sleep(100);

					int nMultiplyX = 0;
					DWORD dwXsize = 0, dwCount = 0;

					if (gClsCheetahBdCnt.GetDataFormat() == 8)			nMultiplyX = 1;		// YUV
					else if (gClsCheetahBdCnt.GetDataFormat() == 10)	nMultiplyX = 2;		// 8bit
					else if (gClsCheetahBdCnt.GetDataFormat() == 12)	nMultiplyX = 2;		// 10-12bit
					gClsCheetahBdCnt.CalDummySize();
					dwXsize = nMultiplyX * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.GetDummySize());
					dwCount = dwXsize * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

					p.DebugMode = TRUE;
					p.dwImgSize = dwCount;
					p.nDummySize = gClsCheetahBdCnt.GetDummySize();
				}
				else
					p.DebugMode = FALSE;

				for (int i = 0; i < nCount; i++) {
					nRetVal = gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(nStartDac) & 0x7ff);
					if (nRetVal != TRUE) {
						ListOut("VCM Move[%d] FAIL", nStartDac);
						break;
					}
					Sleep(nStabilization_Time);

					auto ret = CHT_ISP_FocusScore_Read(gnDeviceIndex, &p, &scoreFocus[nIndex]);
					if (nRetVal != TRUE)
						ListOut("AF Focus Read[%d] FAIL", nStartDac);
					else {
						ListOut("[%d] %d", nStartDac, scoreFocus[nIndex]);
					}

					nDacCode[nIndex] = nStartDac;
					nStartDac += nStep;
					nIndex++;
				}

//Debug
#if 0
				p.DebugMode = TRUE;
				int nDebugIndex = 0;
				int nDebugDacCode[2048];
				int64_t DebugScoreFocus[2048] = { 0, };
				for (int i = 0; i < nIndex; i++) {
					if (nDacCode[i] % 10 == 0) {
						nDebugDacCode[nDebugIndex] = nDacCode[i];
						DebugScoreFocus[nDebugIndex] = scoreFocus[i];
						nDebugIndex++;
					}
				}

				FILE* fpLogFile;
				char	strFolderPath[MAX_PATH] = { 0 };
				char	strFileName[MAX_PATH] = { 0 };
				SYSTEMTIME	time;
				GetLocalTime(&time);

				sprintf_s(strFolderPath, "%s\\Log", gRootDir);
				CreateDirectory(strFolderPath, NULL);
				sprintf_s(strFolderPath, "%s\\AF_TEST", strFolderPath);
				CreateDirectory(strFolderPath, NULL);

				sprintf_s(strFileName, "%s\\AfSearch(Debug)%04d%02d%02d_%02d%02d%02d.csv", strFolderPath, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
				if (!fopen_s(&fpLogFile, strFileName, "a+"))
				{
					fprintf_s(fpLogFile, "Dac Code, Result Score,\n");
					for (int i = 0; i < nIndex; i++)
						fprintf_s(fpLogFile, "%d,%lld,\n", nDacCode[i], scoreFocus[i]);
					fprintf_s(fpLogFile, "\n");

					fprintf_s(fpLogFile, "Dac Code[Debug], Result Score[Debug],\n");
					for (int i = 0; i < nDebugIndex; i++)
						fprintf_s(fpLogFile, "%d,%lld,\n", nDebugDacCode[i], DebugScoreFocus[i]);
					fprintf_s(fpLogFile, "\n");
					fclose(fpLogFile);
				}
				nRetVal = CHT_ISP_FocusScore_Search(&p, 0, nDebugDacCode, DebugScoreFocus, nDebugIndex, nPSearch_Cnt);
#else // 0
				nRetVal = CHT_ISP_FocusScore_Search(&p, 0, nDacCode, scoreFocus, nIndex, nPSearch_Cnt);
#endif
				ListOut("AF Search %s : %d", nRetVal >= 0 ? "PASS" : "FAIL", nRetVal);
				gnPlayMode = nPlayMode;
				});
			th.detach();
		}break;

		case IDC_BTN_MAIN_AE_TEST: {
			std::thread th([&]() {
				BYTE buf[1024];
				int nPlayMode = gnPlayMode;
				gnPlayMode = PLAYMODE_SKIP;
				Sleep(100);

				auto selected = SendDlgItemMessage(ghMainDlg, IDC_BTN_MAIN_AE_TYPES, CB_GETCURSEL, 0, 0);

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
					ListOut("AutoExposure has OKAY! %.3fms -- %f//%f", GetTimeFinish(startTime), param.ExposureTimeStart, lastTime);
					HVS_Header_Write_Float("SENSOR_SET", "HVS_SENSOR_AE_PreviousTime", lastTime, 0);
					if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x14D, 3, buf)) {
						HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_AE_PreviousCode", (buf[0] << 16) | (buf[1] << 8) | (buf[2]), 0);
					}
				}
				else {
					ListOut("AutoExposure has FAIL! %.3fms -- %f//%f[%d]", GetTimeFinish(startTime), param.ExposureTimeStart, lastTime, param.opStatus);
				}
				gnPlayMode = nPlayMode;
				});
			th.detach();
		}break;
		case IDC_BTN_MAIN_I2C_READ:
			funcI2cRead(hWnd);
			break;

			// CHECKBOX
		case IDC_CHK_MAIN_OIS_AF_INIT:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHK_MAIN_OIS_AF_INIT, BM_GETCHECK, 0, 0)) {
				if (gClsCheetahBdCnt.VCM_Init(0, 0, TRUE) != TRUE)
					ListOut("VCM Init FAIL!!!");
			}
			break;

		case IDC_CHK_MAIN_OIS_EX:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHK_MAIN_OIS_EX, BM_GETCHECK, 0, 0))
				EnableWindow(GetDlgItem(hWnd, IDC_CHK_MAIN_OIS_DUAL_ID), TRUE);
			else
				EnableWindow(GetDlgItem(hWnd, IDC_CHK_MAIN_OIS_DUAL_ID), FALSE);
			break;
		case IDC_BTN_MAIN_VCM_MAX:
			gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(-1023) & 0x7ff);
			sprintf_s(gClsImage.m_strDisplayMessage2, "\r\nDAC %5d \t:", -1023);
			break;
		case IDC_BTN_MAIN_VCM_MIN:
			gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(1023) & 0x7ff);
			sprintf_s(gClsImage.m_strDisplayMessage2, "\r\nDAC %5d \t:", 1023);
			break;
		case IDC_BTN_MAIN_VCM_SET: {
			int dac = GetDlgItemInt(hWnd, IDC_EDT_MAIN_VCM_VALUE, nullptr, TRUE);
			gClsCheetahBdCnt.VCM_Move(0, 0, 0x74 << 1, static_cast<uint16_t>(dac) & 0x7ff);
		}break;
		case IDC_CHK_MAIN_OIS_DUAL_ID:
			//if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHK_MAIN_OIS_DUAL_ID, BM_GETCHECK, 0, 0))
			//{
			//	if (gClsCheetahBdCnt.VCM_Init(0, 0, TRUE) != TRUE)
			//		ListOut("VCM Init FAIL!!!");
			//}
			break;

			//EYESCAN
		case IDC_BTN_MAIN_EYESCAN_INIT:	{
			int nLane = GetDlgItemInt(ghMainDlg, IDC_EDT_MAIN_EYESCAN_INIT, FALSE, FALSE);
			int nPrescale = GetDlgItemInt(ghMainDlg, IDC_EDT_MAIN_EYESCAN_PRESCALE, FALSE, FALSE);

			if ((3 >= nLane && nLane >= 0) && (12 >= nPrescale && nPrescale >= 3))
			{
				ListOut("EyeScan Init Processing..");
				if (TRUE == CHT_EyeScan_Init(gnDeviceIndex, nLane, nPrescale))
					ListOut("EyeScan Init Done..");
				else
					ListOut("FAIL : CHT_EyeScan_Init");
			}
			else
			{
				ListOut("FAIL : Input Parameter Error");
				ListOut(" * Lane : 0~3");
				ListOut(" * Prescale : 3~12");
			}
		}break;

		case IDC_BTN_MAIN_SENSOR_OPEN:
			{
			char strGetHeaderTxt[MAX_PATH] = { 0 };
				gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
				gClsCheetahBdCnt.SeqSensorOn_EyeScan();
			}
			break;

		case IDC_BTN_MAIN_AUTO_EYESCAN:
			CreateThread(NULL, 0, ThreadAutoEyescanSeq, 0, 0, 0);
			break;

		case IDC_BTN_MAIN_EYESCAN_GET:
		{
			float fWidth, fHeight;
			int nLane = GetDlgItemInt(ghMainDlg, IDC_BTN_MAIN_EYESCAN_INIT, FALSE, FALSE);
			int nPrescale = GetDlgItemInt(ghMainDlg, IDC_EDT_MAIN_EYESCAN_PRESCALE, FALSE, FALSE);

			if ((3 >= nLane && nLane >= 0) && (12 >= nPrescale && nPrescale >= 3))
			{
				CHT_EyeScan_GetData(gnDeviceIndex, nLane, nPrescale, fEyeScanData, &fWidth, &fHeight);
				funcSaveEyeScanData(fEyeScanData);
				ListOut("Width of Eye : %f", fWidth);
				ListOut("Height of Eye : %f", fHeight);
				ListOut("EyeScan Get Done..");
			}
			else
			{
				ListOut("FAIL : Input Parameter Error");
				ListOut(" * Lane : 0~3");
				ListOut(" * Prescale : 3~12");
			}
		}break;

		case IDC_CHECK_DISPLAY_VCH:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_DISPLAY_VCH, BM_GETCHECK, 0, 0))
			{
				gClsCheetahBdCnt.SetVirtualChannel(TRUE);
				//hDisPlay_CH2 = CreateDialog(ghInstApp, MAKEINTRESOURCE(IDC_CHECK_DISPLAY_VCH), hWnd, (DLGPROC)DIsplayCH2_DlgProc);
				//ShowWindow(hDisPlay_CH2, SW_SHOW);
			}
			else
			{
				gClsCheetahBdCnt.SetVirtualChannel(FALSE);
				//EndDialog(ghDisplayDlg_CH2, FALSE);
			}
			break;

		case IDC_CHECK_STD_DEV_ON:
		case IDC_CHECK_STD_DEV_SAVE_IMG:
			if (BST_UNCHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_STD_DEV_ON, BM_GETCHECK, 0, 0))
				gClsCheetahBdCnt.SetStdDevMode(0);
			else if(BST_UNCHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_STD_DEV_SAVE_IMG, BM_GETCHECK, 0, 0))
				gClsCheetahBdCnt.SetStdDevMode(1);
			else
				gClsCheetahBdCnt.SetStdDevMode(2);
			break;

		case IDC_CHECK_PLDO_SET:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_PLDO_SET, BM_GETCHECK, 0, 0)) {
				SendMessage(GetDlgItem(hWnd, IDC_CHECK_PLDO_SET_OS), BM_SETCHECK, BST_UNCHECKED, 0);
				gClsCheetahBdCnt.SetPLDOMode(1);
			}
			else
				gClsCheetahBdCnt.SetPLDOMode(FALSE);
			break;

		case IDC_CHECK_PLDO_SET_OS:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_PLDO_SET_OS, BM_GETCHECK, 0, 0)) {
				SendMessage(GetDlgItem(hWnd, IDC_CHECK_PLDO_SET), BM_SETCHECK, BST_UNCHECKED, 0);
				gClsCheetahBdCnt.SetPLDOMode(2);
			}
			else
				gClsCheetahBdCnt.SetPLDOMode(FALSE);
			break;

		case IDC_CHECK_GLP_ENABLE:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_GLP_ENABLE, BM_GETCHECK, 0, 0))
				gClsCheetahBdCnt.SetGLPOnOff(TRUE);
			else
				gClsCheetahBdCnt.SetGLPOnOff(FALSE);
			break;

		case IDC_CHECK_REG_CRC:
			if (BST_CHECKED == SendDlgItemMessage(hWnd, IDC_CHECK_REG_CRC, BM_GETCHECK, 0, 0))
				gClsCheetahBdCnt.SetRegCRC32(TRUE);
			else
				gClsCheetahBdCnt.SetRegCRC32(FALSE);
			break;

		case IDC_BATCHEXECUTION_SELECTION: 
			if (CBN_SELCHANGE == HIWORD(wParam)) 
			{
				gClsCheetahBdCnt.m_enbBatchMode = SendDlgItemMessage(hWnd, IDC_BATCHEXECUTION_SELECTION, CB_GETCURSEL, 0, 0);
				funcBatchPreload(gClsCheetahBdCnt.m_enbBatchMode, gnCurrentSensorNo);
			}
			break;

		case IDC_CMB_MAIN_MULTI_SENSOR_SET:
		{
			HWND hCmbMulti = GetDlgItem(hWnd, IDC_CMB_MAIN_MULTI_SENSOR_SET);
			std::string strGetText = funcGetSelectedComboText(hCmbMulti);
			if (gstrCurrentHeader != strGetText)
				ListOut("[Selected Multi Sensor] : %s", strGetText.c_str());

			gstrCurrentHeader = strGetText;
		}
			break;

		case IDC_COMBO_MAIN_BERT: {
			gClsCheetahBdCnt.m_bertOnStream = SendDlgItemMessage(hWnd, IDC_COMBO_MAIN_BERT, CB_GETCURSEL, 0, 0);

		}break;
		}
		break;

	case WM_CLOSE:
		if (gnPlayMode == PLAYMODE_PLAY || gnPlayMode == PLAYMODE_SKIP)
			CHT_LVDS_Stop(gnDeviceIndex);

		CHT_CloseDevice();
		EndDialog(hWnd, 0);

		break;
	}

	return FALSE;
}

UINT HVS_Option_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault)
{
	char	filedir[MAX_PATH] = { 0 };

	wsprintf(filedir, "%s\\Ref\\HVS_OPTION.ini", gRootDir);

	return GetPrivateProfileInt(lpAppName, lpKey, nDefault, filedir);
}

BOOL HVS_Option_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize)
{
	char	filedir[MAX_PATH] = { 0 };

	wsprintf(filedir, "%s\\Ref\\HVS_OPTION.ini", gRootDir);

	BOOL bresult = GetPrivateProfileString(lpAppName, lpKey, lpDefault, lpReturn, nSize, filedir);
	return bresult;
}

BOOL HVS_Option_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData)
{
	char	filedir[MAX_PATH] = { 0 };

	wsprintf(filedir, "%s\\Ref\\HVS_OPTION.ini", gRootDir);

	char buf[50] = { 0 };
	sprintf_s(buf, "%d", nData);

	return WritePrivateProfileString(lpAppName, lpKey, buf, filedir);
}

BOOL HVS_Option_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str)
{
	char	filedir[MAX_PATH] = { 0 };

	wsprintf(filedir, "%s\\Ref\\HVS_OPTION.ini", gRootDir);

	BOOL bresult = WritePrivateProfileString(lpAppName, lpKey, str, filedir);
	return bresult;
}

UINT HVS_Header_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if (strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());

	return GetPrivateProfileInt(lpAppName, lpKey, nDefault, filedir);
}

BOOL HVS_Header_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if(strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());

	BOOL bresult = GetPrivateProfileString(lpAppName, lpKey, lpDefault, lpReturn, nSize, filedir);
	return bresult;
}

float HVS_Header_Read_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fDefault, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char strReturn[20] = { 0 };
	float	fValue = 0;
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if (strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());

	if (GetPrivateProfileString(lpAppName, lpKey, "0.0", strReturn, 20, filedir))
		fValue = (float)atof(strReturn);

	return fValue;
}

BOOL HVS_Header_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char buf[50] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if (strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());
	sprintf_s(buf, "%d", nData);

	return WritePrivateProfileString(lpAppName, lpKey, buf, filedir);
}

BOOL HVS_Header_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if (strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());

	BOOL bresult = WritePrivateProfileString(lpAppName, lpKey, str, filedir);
	return bresult;
}

BOOL HVS_Header_Write_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fData, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char buf[50] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
		strHeaderIni = gstrCurrentHeader;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
		strHeaderIni = gstrAgingHeader[nAgingNo - 1];
	}

	if (strHeaderIni == "None")
		wsprintf(filedir, "%s\\Ref\\%s\\HVS_Header.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	else
		wsprintf(filedir, "%s\\Ref\\%s\\%s", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strHeaderIni.c_str());
	sprintf_s(buf, "%.3f", fData);

	return WritePrivateProfileString(lpAppName, lpKey, buf, filedir);
}

UINT HVS_GIS_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	return GetPrivateProfileInt(lpAppName, lpKey, nDefault, filedir);
}

BOOL HVS_GIS_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	BOOL bresult = GetPrivateProfileString(lpAppName, lpKey, lpDefault, lpReturn, nSize, filedir);
	return bresult;
}

float HVS_GIS_Read_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fDefault, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char strReturn[20] = { 0 };
	float	fValue = 0;
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	if (GetPrivateProfileString(lpAppName, lpKey, "0.0", strReturn, 20, filedir))
		fValue = (float)atof(strReturn);

	return fValue;
}

BOOL HVS_GIS_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char buf[50] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	sprintf_s(buf, "%d", nData);

	return WritePrivateProfileString(lpAppName, lpKey, buf, filedir);
}

BOOL HVS_GIS_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	BOOL bresult = WritePrivateProfileString(lpAppName, lpKey, str, filedir);
	return bresult;
}

BOOL HVS_GIS_Write_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fData, int nAgingNo)
{
	char filedir[MAX_PATH] = { 0 };
	char buf[50] = { 0 };
	int nSensorType;
	std::string strHeaderIni;

	if (nAgingNo <= 0) {
		nSensorType = gnCurrentSensorNo;
	}
	else {
		nSensorType = gnAgingSensorNo[nAgingNo - 1];
	}

	wsprintf(filedir, "%s\\Ref\\%s\\GIS_Info.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	sprintf_s(buf, "%.3f", fData);
	return WritePrivateProfileString(lpAppName, lpKey, buf, filedir);
}

void ListOut(LPCSTR format, ...)
{
	char szMes[1024];
	va_list args;
	va_start(args, format);
	vsprintf_s(szMes, format, args);
	va_end(args);
	SendDlgItemMessage(ghMainDlg, IDC_LISTOUT, LB_SETCURSEL, SendDlgItemMessage(ghMainDlg, IDC_LISTOUT, LB_ADDSTRING, 0, (LPARAM)szMes), 0);

	char savePath[1024] = { 0 };
	sprintf_s(savePath, "%s\\ListOut.log", gRootDir);
	FILE* pf;
	fopen_s(&pf, savePath, "a+");
	if (pf != NULL) {
		SYSTEMTIME now;
		GetLocalTime(&now);
		char strLog[1048];
		sprintf_s(strLog, "%04d%02d%02d,%02d:%02d:%02d.%03d,%s\n",
			now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond, now.wMilliseconds, szMes);
		fwrite(strLog, strlen(strLog), 1, pf);
		fclose(pf);
	}
}
#include <memory>
#define SP_ARRAY(type, name, size) std::shared_ptr<type> name(new type[size], std::default_delete<type[]>())
// case 1:	//BGGR			//BGBG
//							//GRGR
//							//BGBG
//							//GRGR

// case 2:	//RGGB			//RGRG
// 							//GBGB
// 							//RGRG
// 							//GBGB

// case 3:	//GBRG			//GBGB
//							//RGRG
//							//GBGB
//							//RGRG

// case 4:	//GRBG			//GRGR
//							//BGBG
//							//GRGR
//							//BGBG
double CalcImageBrightnessAvg(DWORD width, DWORD height, DWORD roiStartX, DWORD roiStartY, DWORD roiWidth, DWORD roiHeight) {
	
#if 1
	auto raw10 = (uint16_t*)(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2));
	auto order = gClsCheetahBdCnt.GetOutMode();
	int isNotGChFirstPixel = 0;
	if (order == 1 || order == 2) {
		if ((roiStartX & 1) == 1 && (roiStartY & 1) == 1) {
			isNotGChFirstPixel = 1;
		}
		else if ((roiStartX & 1) == 0 && (roiStartY & 1) == 0) {
			isNotGChFirstPixel = 1;
		}
	}
	else {
		if ((roiStartX & 1) == 1 && (roiStartY & 1) == 0) {
			isNotGChFirstPixel = 1;
		}
		else if ((roiStartX & 1) == 0 && (roiStartY & 1) == 1) {
			isNotGChFirstPixel = 1;
		}
	}
	double sumValue = 0;
	double sumValueLine = 0;

	for (DWORD y = 0; y < roiHeight; y += 2) {
		sumValueLine = 0;
		auto pp = raw10 + ((((y + roiStartY) * width) + roiStartX)) + isNotGChFirstPixel;
		for (DWORD x = 0; x < roiWidth; x += 2) {
			sumValueLine += *pp;
			pp += 2;
		}

		pp = raw10 + ((((y + (roiStartY + 1)) * width) + roiStartX)) + (isNotGChFirstPixel ? 0 : 1);
		for (DWORD x = 0; x < roiWidth; x += 2) {
			sumValueLine += *pp;
			pp += 2;
		}
		sumValue += (sumValueLine / double(roiWidth));
	}
	return (sumValue / double(roiHeight / 2));


#else
	auto pp = gpBmpBuffer + 1;
	double sumValue = 0;
	double sumValueLine = 0;

	for (DWORD y = 0; y < roiHeight; y++) {
		sumValueLine = 0;
		pp = gpBmpBuffer + ((((y + roiStartY) * width) + roiStartX) * 3) + 1;
		for (DWORD x = 0; x < roiWidth; x++) {
			sumValueLine += *pp;
			pp += 3;
		}
		sumValue += (sumValueLine / double(roiWidth));
	}
	return (sumValue / double(roiHeight)) * 4;
#endif
}
double CalcImageBrightnessRank(DWORD width, DWORD height, DWORD roiStartX, DWORD roiStartY, DWORD roiWidth, DWORD roiHeight, DWORD rank) {
#if 1
	auto raw10 = (uint16_t*)(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2));
	auto order = gClsCheetahBdCnt.GetOutMode();
	int isNotGChFirstPixel = 0;
	if (order == 1 || order == 2) {
		if ((roiStartX & 1) == 1 && (roiStartY & 1) == 1) {
			isNotGChFirstPixel = 1;
		}
		else if ((roiStartX & 1) == 0 && (roiStartY & 1) == 0) {
			isNotGChFirstPixel = 1;
		}
	}
	else {
		if ((roiStartX & 1) == 1 && (roiStartY & 1) == 0) {
			isNotGChFirstPixel = 1;
		}
		else if ((roiStartX & 1) == 0 && (roiStartY & 1) == 1) {
			isNotGChFirstPixel = 1;
		}
	}
	SP_ARRAY(DWORD, histo, 1024);
	memset(histo.get(), 0, 1024 * 4);
	for (DWORD y = 0; y < roiHeight; y += 2) {
		auto pp = raw10 + ((((y + roiStartY) * width) + roiStartX)) + isNotGChFirstPixel;
		for (DWORD x = 0; x < roiWidth; x += 2) {
			histo.get()[(*pp)]++;
			pp += 2;
		}

		pp = raw10 + ((((y + (roiStartY + 1)) * width) + roiStartX)) + (isNotGChFirstPixel ? 0 : 1);
		for (DWORD x = 0; x < roiWidth; x += 2) {
			histo.get()[(*pp)]++;
			pp += 2;
		}
	}
	DWORD rnTotal = 0;
	double ret = 0;
	for (int i = 0; i < 1024; i++) {
		rnTotal += histo.get()[i];
		if (rnTotal > rank) {
			ret = i;
			break;
		}
	}

#else

	auto pp = gpBmpBuffer + 1;

	DWORD histogram[256];
	memset(histogram, 0, sizeof(histogram));

	for (DWORD y = 0; y < roiHeight; y++) {
		pp = gpBmpBuffer + ((((y + roiStartY) * width) + roiStartX) * 3) + 1;
		for (DWORD x = 0; x < roiWidth; x++) {
			histogram[*pp]++;
			pp += 3;
		}
	}

	DWORD rnTotal = 0;
	double ret = 0;
	for (int i = 0; i < 256; i++) {
		rnTotal += histogram[i];
		if (rnTotal > rank) {
			ret = i;
			break;
		}
	}
#endif
	return (ret);
}

DWORD	WINAPI	ThreadPlaySeq(LPVOID Temp)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	int	nSensorOn = 0;
	int iErrCnt = 0;
	int nRetValGetFrame;
	BOOL bRetVal = TRUE;
	DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
	DWORD dwCount = (ALIGNED_SIZE(dwWordCount, 32)) * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());

	gnPlayMode = PLAYMODE_INIT;
	memset(gpDataBuffer, 0, sizeof(gpDataBuffer));
	Parsing_ImageData(gpDataBuffer);

	// Board Initialize Sequence
	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
	nSensorOn = gClsCheetahBdCnt.SeqSensorOn(0, strGetHeaderTxt);
	if (nSensorOn != TRUE)
	{
		gClsCheetahBdCnt.SeqSensorOff(0, strGetHeaderTxt);
		return FALSE;
	}

	auto pxlcnt = gClsCheetahBdCnt.GetPxlCount();
	auto vercnt = gClsCheetahBdCnt.GetSizeY();
	auto horcnt = gClsCheetahBdCnt.GetSizeX();

	uint16_t validation[20];
	uint64_t cntAcqFrame[4] = { 0, 0, 0, 0, };
	BYTE* pRefBuffer = nullptr;
	
	SP_ARRAY(BYTE, pn9ref, pxlcnt);
	{
		DWORD nReadSize = pxlcnt;
		char strFilePath[1024];
		FILE* fpRawFile = nullptr;
		sprintf_s(strFilePath, "%s\\ref\\%s\\Pn9_pattern.raw", gRootDir, gSensorName.Sensor_Unit[gnCurrentSensorNo].szSensorName);
		fopen_s(&fpRawFile, strFilePath, "rb");
		if (fpRawFile != NULL)
		{
			fseek(fpRawFile, 0, SEEK_END);
			auto dwFileSize = ftell(fpRawFile);

			if (dwFileSize > pxlcnt) {
				pn9ref = std::shared_ptr<BYTE>(new BYTE[dwFileSize], std::default_delete<BYTE[]>());
				nReadSize = dwFileSize;
			}
			pRefBuffer = pn9ref.get();
			rewind(fpRawFile);
			fread(pRefBuffer, 1, nReadSize, fpRawFile);
			fclose(fpRawFile);
		}
	}
	DWORD errorInfos[ERROR_INFO_SIZE];
	DWORD bBERT_AcqErrorFrame = TRUE;

	SetTimer(ghDisplayDlg, 1, 500, NULL);

	if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_MULTI_FRAME, BM_GETCHECK, 0, 0))
		gnPlayMode = PLAYMODE_SKIP;
	else
		gnPlayMode = PLAYMODE_PLAY;

	// Image Play Loop Sequence
	while (TRUE)
	{
		if (gnPlayMode == PLAYMODE_PLAY)
		{
			if (gClsCheetahBdCnt.GetGLPOnOff() != 0)
			{
				KillTimer(ghDisplayDlg, 1);

				WORD* wGLPBuffer_L;
				WORD* wGLPBuffer_R;	

				memset(errorInfos, 0, sizeof(DWORD));
				nRetValGetFrame = CHT_LVDS_GetFrameEx(gnDeviceIndex, TRIGGER_NORMAL, dwCount, gpDataBuffer, errorInfos, bBERT_AcqErrorFrame, 1, 1, TRUE);
				ListOut("%d = Get DLP Data", nRetValGetFrame);

				int iSizeX = 384;
				int iBlockSize = iSizeX / 3;
				int nGLPCnt = (int)(errorInfos[20] >> 16);//GLP Line Count

				wGLPBuffer_L = new WORD[iBlockSize * nGLPCnt];
				wGLPBuffer_R = new WORD[iBlockSize * nGLPCnt];

				Parsing_GLPData(gpDataBuffer, iSizeX, nGLPCnt, wGLPBuffer_L, wGLPBuffer_R);

				delete[] wGLPBuffer_L;
				delete[] wGLPBuffer_R;
			}
			else
			{
				if (gClsCheetahBdCnt.GetStdDevMode() != 0)
				{
					nRetValGetFrame = gClsCheetahBdCnt.SeqGetStdDevImage(ghDisplayDlg, gClsCheetahBdCnt.GetStdDevMode() == 2 ? TRUE : FALSE);
					ListOut("%d = SeqGetStdDevImage", nRetValGetFrame);
					Sleep(10);
				}
				else
				{
					if (gClsCheetahBdCnt.GetVirtualChannel() == 0)
					{
						memset(errorInfos, 0, sizeof(DWORD));
						nRetValGetFrame = CHT_LVDS_GetFrameEx(gnDeviceIndex, TRIGGER_NORMAL, dwCount, gpDataBuffer, errorInfos, bBERT_AcqErrorFrame);
						cntAcqFrame[0]++;
						if (TRUE == nRetValGetFrame)
						{
							gnSetTimer1 = 0;
							sprintf_s(gClsImage.m_strDisplayMessage, "Frame No : %d", errorInfos[24]);
							Parsing_ImageData(gpDataBuffer);
						}
						else if (nRetValGetFrame == -13) {
							gnSetTimer1 = 0;
							cntAcqFrame[1]++;
							ListOut("[Error]%d %d %d %d %d", errorInfos[20], errorInfos[21], errorInfos[22], errorInfos[23], errorInfos[24]);
						}
						else {
							cntAcqFrame[2]++;
							ListOut("[Error]%d %d %d %d %d", errorInfos[20], errorInfos[21], errorInfos[22], errorInfos[23], errorInfos[24]);
							Sleep(1);
						}
					}
					else if (gClsCheetahBdCnt.GetVirtualChannel() == 1)
					{
						nRetValGetFrame = CHT_LVDS_GetFrameEx(gnDeviceIndex, TRIGGER_VCH1, dwCount, gpDataBuffer, errorInfos, TRUE);
						cntAcqFrame[0]++;
						if (TRUE == nRetValGetFrame)
						{
							gnSetTimer1 = 0;
							cntAcqFrame[1]++;
							gnSetTimer2 = 0;
							Parsing_ImageData(gpDataBuffer, 0);
						}
						else
						{
							ListOut("[Error]%d %d %d %d %d", errorInfos[20], errorInfos[21], errorInfos[22], errorInfos[23], errorInfos[24]);
							cntAcqFrame[2]++;
							Sleep(1);
						}
					}
				}
			}
		}
		else if (gnPlayMode == PLAYMODE_SKIP)
		{
			gnSetTimer1 = 0;
			gnSetTimer2 = 0;
			Sleep(1);
		}
		else		break;
	}
	memset(gClsImage.m_strDisplayMessage, 0, sizeof(gClsImage.m_strDisplayMessage));

	gnPlayMode = PLAYMODE_INIT;
	memset(gpDataBuffer, 0, sizeof(gpDataBuffer));
	Parsing_ImageData(gpDataBuffer, 0);

	ListOut("AcqTotalFrameCount: %lld", cntAcqFrame[0]);
	ListOut("AcqErrorFrameCount: %lld", cntAcqFrame[1]);
	ListOut("AcqFail_FrameCount: %lld", cntAcqFrame[2]);

	if (gClsCheetahBdCnt.GetVirtualChannel() == 1)
		Parsing_ImageData(gpDataBuffer, 1);

	return TRUE;
}

DWORD	WINAPI	ThreadStopSeq(LPVOID Temp)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);

	gnPlayMode = PLAYMODE_STOP;
	KillTimer(ghDisplayDlg, 1);
	SendMessage(ghDisplayDlg, WM_PAINT, 0, 0);

	SendMessage(GetDlgItem(ghMainDlg, IDC_CHK_MAIN_OIS_AF_INIT), BM_SETCHECK, BST_UNCHECKED, 0);
	SendMessage(GetDlgItem(ghMainDlg, IDC_CHK_MAIN_OIS_EX), BM_SETCHECK, BST_UNCHECKED, 0);
	SendMessage(GetDlgItem(ghMainDlg, IDC_CHK_MAIN_OIS_DUAL_ID), BM_SETCHECK, BST_UNCHECKED, 0);

	//if (gClsCheetahBdCnt.GetVirtualChannel() == 1)
	//{
	//	KillTimer(ghDisplayDlg_CH2, 1);
	//	SendMessage(ghDisplayDlg_CH2, WM_PAINT, 0, 0);
	//}

	if (gClsCheetahBdCnt.GetStdDevMode() != 0)	
		Sleep(1000);

	gClsCheetahBdCnt.SeqSensorOff(0, strGetHeaderTxt);

	return TRUE;
}

DWORD	WINAPI	ThreadFWSeq(LPVOID Temp)
{
	OPENFILENAME	OFN;
	TCHAR lpsfrFile[MAX_PATH] = { 0 };
	DWORD dwFileSize;
	BYTE* strFile;
	FILE* fpRawFile;

	int nResult;
	char strFW_TYPE[32] = { 0, };
	sprintf_s(strFW_TYPE, "%s", gnFwMode == FW_UPDATE_TX ? "Tx" : "Rx");

	memset(&OFN, 0, sizeof(OPENFILENAME));
	OFN.lStructSize = sizeof(OPENFILENAME);
	OFN.hwndOwner = ghMainDlg;
	OFN.lpstrFilter = "BIN FILE(*.*)\0*.bin\0";
	OFN.lpstrFile = lpsfrFile;
	OFN.nMaxFile = MAX_PATH;
	OFN.nMaxFileTitle = MAX_PATH;

	if (!GetOpenFileName(&OFN))
	{
		_chdir(gRootDir);
		return FALSE;
	}
	_chdir(gRootDir);

	fopen_s(&fpRawFile, lpsfrFile, "rb");
	if (fpRawFile == NULL)
	{
		ListOut("dat open fail");
		return FALSE;
	}

	fseek(fpRawFile, 0, SEEK_END);
	dwFileSize = ftell(fpRawFile);
	rewind(fpRawFile);

	strFile = new BYTE[dwFileSize];
	if (fread(strFile, 1, dwFileSize, fpRawFile) != dwFileSize)
	{
		ListOut("File read fail...");
		fclose(fpRawFile);
		free(strFile);
		return FALSE;
	}
	fclose(fpRawFile);

	if (gnFwMode == FW_UPDATE_TX)
	{
		nResult = gClsCheetahBdCnt.SeqPowerOnOff();
		ListOut("PWR OFF : %d", nResult);
		if (nResult != TRUE)	return FALSE;
	}

	ListOut("[%s] FW Init....", strFW_TYPE);
	nResult = CHT_Flash_SpiInit(gnDeviceIndex, gnFwMode);

	if (nResult != TRUE)
	{
		ListOut("[%s] FW Init FAIL", strFW_TYPE);
		return FALSE;
	}

	ListOut("[%s] FW Erase....", strFW_TYPE);
	nResult = CHT_Flash_SpiErase(gnDeviceIndex, gnFwMode);

	if (nResult != TRUE)
	{
		ListOut("[%s] FW Erase FAIL", strFW_TYPE);
		return FALSE;
	}

	ListOut("[%s] FW Update...", strFW_TYPE);
	nResult = CHT_Flash_SpiWriteAll(gnDeviceIndex, dwFileSize, strFile, gnFwMode);

	if (nResult != TRUE)
		MessageBox(NULL, "Update Fail....!!!", "FW Update", MB_OK | MB_SERVICE_NOTIFICATION);
	else
		MessageBox(NULL, "Update OK", "FW Update", MB_OK | MB_SERVICE_NOTIFICATION);

	ListOut("[%s] FW Close Start", strFW_TYPE);
	nResult = CHT_Flash_SpiClose(gnDeviceIndex);
	ListOut("[%s] FW Close %s", strFW_TYPE, nResult == TRUE ? "OK" : "FAIL");
	if (nResult != TRUE)	return FALSE;

	return TRUE;
}
void	funcSaveAutoEyescanLogData(float(*fWidth)[AUTO_EYESCAN_EQ_CNT], float(*fHeight)[AUTO_EYESCAN_EQ_CNT])
{
	int i, j;
	SYSTEMTIME sysTime;
	double	fEqVals[AUTO_EYESCAN_EQ_CNT] = { -0.8, 1.3, 5.7, 7.1, 8.4, 9.1, 9.8, 10.7, 11.3, 12.6, 13.6, 14.4, 15, 15.9, 16.5, 17.8 };

	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	char	strFileName[MAX_PATH] = { 0 };

	int nEqStart = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_START, FALSE, FALSE);
	int nEqEnd = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_END, FALSE, FALSE);
	int nEqStep = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_STEP, FALSE, FALSE);

	sprintf_s(strFilePath, "%s\\Log", gRootDir);
	CreateDirectory(strFilePath, NULL);

	sprintf_s(strFileName, "Log_AutoEyescan");
	GetLocalTime(&sysTime);

	sprintf_s(strFilePath, "%s\\Log\\%s_%04d%02d%02d_%02d%02d%02d.csv",
		gRootDir, strFileName, sysTime.wYear, sysTime.wMonth, sysTime.wDay,
		sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

	if (!fopen_s(&fpLogFile, strFilePath, "w+"))
	{
		// Width
		fprintf_s(fpLogFile, "Width,");
		for (i = nEqStart; i <= nEqEnd; i += nEqStep)
			fprintf_s(fpLogFile, "%.1f,", fEqVals[i]);
		fprintf_s(fpLogFile, "\n");

		for (j = nEqStart; j <= nEqEnd; j += nEqStep) {
			fprintf_s(fpLogFile, "%.1f,", fEqVals[j]);
			for (i = nEqStart; i <= nEqEnd; i += nEqStep) {
				fprintf_s(fpLogFile, "%.3f,", *(*(fWidth + j) + i));
			}
			fprintf_s(fpLogFile, "\n");
		}
		fprintf_s(fpLogFile, "\n");

		// Height
		fprintf_s(fpLogFile, "Height,");
		for (i = nEqStart; i <= nEqEnd; i += nEqStep)
			fprintf_s(fpLogFile, "%.1f,", fEqVals[i]);
		fprintf_s(fpLogFile, "\n");

		for (j = nEqStart; j <= nEqEnd; j += nEqStep) {
			fprintf_s(fpLogFile, "%.1f,", fEqVals[j]);
			for (i = nEqStart; i <= nEqEnd; i += nEqStep) {
				fprintf_s(fpLogFile, "%.1f,", *(*(fHeight + j) + i));
			}
			fprintf_s(fpLogFile, "\n");
		}
		fprintf_s(fpLogFile, "\n");

		fclose(fpLogFile);
	}
}

DWORD	WINAPI	ThreadAutoEyescanSeq(LPVOID Temp)
{
	float fEyeWidth[AUTO_EYESCAN_EQ_CNT][AUTO_EYESCAN_EQ_CNT] = { 0 };
	float fEyeHeight[AUTO_EYESCAN_EQ_CNT][AUTO_EYESCAN_EQ_CNT] = { 0 };

	int nLane = GetDlgItemInt(ghMainDlg, IDC_EDT_MAIN_EYESCAN_INIT, FALSE, FALSE);
	int nPrescale = GetDlgItemInt(ghMainDlg, IDC_EDT_MAIN_EYESCAN_PRESCALE, FALSE, FALSE);
	int nEqStart = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_START, FALSE, FALSE);
	int nEqEnd = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_END, FALSE, FALSE);
	int nEqStep = GetDlgItemInt(ghMainDlg, IDC_EYESCAN_EQ_STEP, FALSE, FALSE);

	ListOut("Auto Eyescanning..");

	if ((3 >= nLane && nLane >= 0) && (12 >= nPrescale && nPrescale >= 3))
	{
		CHT_Eyescan_AutoSeq(gnDeviceIndex, nLane, nPrescale, fEyeWidth, fEyeHeight, nEqStart, nEqEnd, nEqStep);
		funcSaveAutoEyescanLogData(fEyeWidth, fEyeHeight);
	}
	else
	{
		ListOut("FAIL : Input Parameter Error");
		ListOut(" * Lane : 0~3");
		ListOut(" * Prescale : 3~12");
	}

	ListOut("Finished");

	return TRUE;
}


void	funcSaveOisLogData(SYSTEMTIME sysTime, int nOisType, BYTE* pByDataBuf, BYTE* pByDataBuf2)
{
	FILE* fpLogFile;
	char	strFilePath[MAX_PATH] = { 0 };
	char	strFileName[MAX_PATH] = { 0 };
	int		i, nReadCnt = 0, nReadCnt2 = 0;

	sprintf_s(strFilePath, "%s\\Log", gRootDir);
	CreateDirectory(strFilePath, NULL);

	if (nOisType == 0)
	{
		sprintf_s(strFileName, "Log_OIS");
		nReadCnt = gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt();
		nReadCnt2 = 0;
	}
	else if (nOisType == 1)
	{
		sprintf_s(strFileName, "Log_OIS_Ex");
		nReadCnt = gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt();
		nReadCnt2 = 0;
	}
	else if (nOisType == 2)
	{
		sprintf_s(strFileName, "Log_OIS_Ex2");
		nReadCnt = gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt();
		nReadCnt2 = gClsCheetahBdCnt.GetOisReadByteCnt2() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt();
	}
	else
		return;

	sprintf_s(strFilePath, "%s\\Log\\%s_%04d%02d%02d_%02d%02d%02d.csv",
		gRootDir, strFileName, sysTime.wYear, sysTime.wMonth, sysTime.wDay,
		sysTime.wHour, sysTime.wMinute, sysTime.wSecond);
	if (!fopen_s(&fpLogFile, strFilePath, "w+"))
	{
		if (nReadCnt != FALSE)
		{
			fprintf_s(fpLogFile, "Hall Buffer1,\n");
			for (i = 0; i < nReadCnt; i++)
			{
				fprintf_s(fpLogFile, "%02X ", pByDataBuf[i]);
				if ((i % gClsCheetahBdCnt.GetOisReadByteCnt()) == (gClsCheetahBdCnt.GetOisReadByteCnt() - 1))
					fprintf_s(fpLogFile, "\n");
			}
		}

		if (nReadCnt2 != FALSE)
		{
			fprintf_s(fpLogFile, "Hall Buffer2,\n");
			for (i = 0; i < nReadCnt2; i++)
			{
				fprintf_s(fpLogFile, "%02X ", pByDataBuf2[i]);
				if ((i % gClsCheetahBdCnt.GetOisReadByteCnt2()) == (gClsCheetahBdCnt.GetOisReadByteCnt2() - 1))
					fprintf_s(fpLogFile, "\n");
			}
		}

		fclose(fpLogFile);
	}
}

DWORD	WINAPI	ThreadOisSeq(LPVOID Temp)
{
	int i;
	BYTE byWrTemp = 0x00;
	int nOisType = 0;
	SYSTEMTIME sysTime;
	BYTE byWriteBuf[MAX_OIS_READ] = { 0 }, byDataBuf[MAX_OIS_READ] = { 0 }, byDataBuf2[MAX_OIS_READ] = { 0 };

	for (i = 0; i < MAX_OIS_READ; i++)
	{
		if (byWrTemp >= 0xFF)
			byWrTemp = 0x00;
		byWriteBuf[i] = byWrTemp++;
	}

	// Read Current OIS Parameter
	gClsCheetahBdCnt.ReadIni();

	// OIS Parameter Check
	if (gClsCheetahBdCnt.GetOisDataReadCnt() <= 0 ||
		(gClsCheetahBdCnt.GetOisReadByteCnt() <= 0 && gClsCheetahBdCnt.GetOisReadByteCnt2() <= 0))
	{
		ListOut("Fail : OIS Parameter Error : Lower than 1");
		return FALSE;
	}

	// OIS Type Initialize
	if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_OIS_EX, BM_GETCHECK, 0, 0) &&
		BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_OIS_DUAL_ID, BM_GETCHECK, 0, 0))
		nOisType = 2;
	else if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_OIS_EX, BM_GETCHECK, 0, 0))
		nOisType = 1;

	if (nOisType == 0) {
		// OIS_GetData
		if (gClsCheetahBdCnt.GetOisWriteByteCnt() > sizeof(byWriteBuf) ||
			gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt() > sizeof(byDataBuf)) {
			ListOut(" Fail : OIS Buffer Size Over");
			return FALSE;
		}
	}
	else if (nOisType == 1) {
		// OIS_GetData_Ex
		if (gClsCheetahBdCnt.GetOisWriteByteCnt() > sizeof(byWriteBuf) ||
			gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt() > sizeof(byDataBuf)) {
			ListOut(" Fail : OIS Buffer Size Over");
			return FALSE;
		}
	}
	else if (nOisType == 2) {
		// OIS_GetData_Ex2
		if (gClsCheetahBdCnt.GetOisWriteByteCnt() > sizeof(byWriteBuf) ||
			gClsCheetahBdCnt.GetOisReadByteCnt() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt() > sizeof(byDataBuf) ||
			gClsCheetahBdCnt.GetOisReadByteCnt2() * gClsCheetahBdCnt.GetOisDataReadCnt() * gClsCheetahBdCnt.GetOisDataStepCnt() > sizeof(byDataBuf2)) {
			ListOut(" Fail : OIS Buffer Size Over");
			return FALSE;
		}
	}
	else {
		ListOut(" Fail : OIS Test Type Set Fail");
		return FALSE;
	}

	// Read OIS Data
	GetLocalTime(&sysTime);
	BOOL bResult = gClsCheetahBdCnt.SeqOisGetData(nOisType, byWriteBuf, byDataBuf, byDataBuf2);
	ListOut("SeqOisGetData(%d)", bResult);

	// Save Log
	funcSaveOisLogData(sysTime, nOisType, byDataBuf, byDataBuf2);

	return TRUE;
}

void Parsing_ImageData(BYTE* pDataBuffer, int iChannel)
{
	if (BST_CHECKED == SendDlgItemMessage(ghMainDlg, IDC_CHK_MAIN_DISPLAY_OFF, BM_GETCHECK, 0, 0))
		Display_fps(ghMainDlg);
	else
	{
		BYTE* pImgRaw8Buffer = new BYTE[gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY()];
		int nChtBdCntTotalSizeY = gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm();

		if (8 == gClsCheetahBdCnt.GetDataFormat()) {		//8Bit mode
			gClsImage.Make8BitFunction(pDataBuffer, gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop()), gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}
		else if (10 == gClsCheetahBdCnt.GetDataFormat())	//10Bit Mode
		{
			gClsImage.Make10BitFunction(pDataBuffer, gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
			gClsImage.bit10_To_bit8(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}
		else if (12 == gClsCheetahBdCnt.GetDataFormat())	//12Bit Mode
		{
			gClsImage.Make12BitFunction(pDataBuffer, gpRawBuffer, gClsCheetahBdCnt.GetSizeX(), nChtBdCntTotalSizeY);
			gClsImage.bit12_To_bit8(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}

		InvalidateRect(ghDisplayDlg, NULL, FALSE);
		UpdateWindow(ghDisplayDlg);

		delete[] pImgRaw8Buffer;
	}
}


void Parsing_GLPData(BYTE* pDataBuffer, int iSizeX, int iSizeY,WORD *pData_Left, WORD* pData_Right)
{
	int iBlockSize = iSizeX / 3;
	int iPixelSize = iBlockSize * 2;

	for (int j = 0; j < iSizeY; j++)
	{
		for (int i = 0; i < iBlockSize; i++) {
			BYTE btUpper_Pixel0 = gpDataBuffer[3 * i + (384 * j)];
			BYTE btUpper_Pixel1 = gpDataBuffer[3 * i + 1 + (384 * j)];
			BYTE btLower = gpDataBuffer[3 * i + 2 + (384 * j)];

			pData_Left[i + (iBlockSize * j)] = ((WORD)btUpper_Pixel0 << 4) | (btLower & 0x0F);
			pData_Right[i + (iBlockSize * j)] = ((WORD)btUpper_Pixel1 << 4) | (btLower >> 4);
		}
	}
}


void	funcSaveEyeScanData(float* fData)
{
	FILE* fpLogFile;
	char		strFilePath[MAX_PATH] = { 0 };
	char		strFileName[MAX_PATH] = { 0 };
	long		fileLength;
	int			i = 0, j = 0;
	int			iMin_Height = 9999, iMax_Height = 0, iMin_Width = 9999, iMax_Width = 0;
	SYSTEMTIME	sysTime;

	sprintf_s(strFilePath, "%s\\Log", gRootDir);
	CreateDirectory(strFilePath, NULL);

	sprintf_s(strFileName, "Log_EyeScan");

	GetLocalTime(&sysTime);

	sprintf_s(strFilePath, "%s\\Log\\%s_%04d%02d%02d_%02d%02d%02d.csv",
		gRootDir, strFileName, sysTime.wYear, sysTime.wMonth, sysTime.wDay,
		sysTime.wHour, sysTime.wMinute, sysTime.wSecond);

	if (!fopen_s(&fpLogFile, strFilePath, "w+"))
	{
		fseek(fpLogFile, 0, SEEK_END);
		fileLength = ftell(fpLogFile);
		if (fileLength < 2) {
			for (i = 0; i < 64; i++)
				fprintf_s(fpLogFile, "Data[%d],", i);

			fprintf_s(fpLogFile, "\n");
		}

		for (j = 0; j < 254; j++)
		{
			for (i = 0; i < 64; i++)
			{
				fprintf_s(fpLogFile, "%.15f,", fData[j * 64 + i]);

				if (fData[j * 64 + i] == 0.0f)
				{
					if (iMin_Height > j)
						iMin_Height = j;

					if (iMax_Height < j)
						iMax_Height = j;

					if (iMin_Width > i)
						iMin_Width = i;

					if (iMax_Width < i)
						iMax_Width = i;
				}
			}
			fprintf_s(fpLogFile, "\n");
		}
		ListOut("EyeScan Height : %.1fmV", (iMax_Height - iMin_Height) * 1.6 * 4);
		ListOut("EyeScan Width : %fUI", (float)(iMax_Width - iMin_Width) / 64);
		fclose(fpLogFile);
	}
}


void	funcSaveOSData(BOOL bPlusMinus, BOOL bSource_CC, BOOL bFlot_mode, float* fData)
{
	FILE* fpLogFile;
	char		strFilePath[MAX_PATH] = { 0 };
	char		strFileName[MAX_PATH] = { 0 };
	long		fileLength;
	int			i = 0;

	SYSTEMTIME	sysTime;

	sprintf_s(strFilePath, "%s\\Log", gRootDir);
	CreateDirectory(strFilePath, NULL);

	sprintf_s(strFileName, "Log_OS");

	GetLocalTime(&sysTime);

	sprintf_s(strFilePath, "%s\\Log\\%s_%04d%02d%02d.csv",
		gRootDir, strFileName, sysTime.wYear, sysTime.wMonth, sysTime.wDay);

	if (!fopen_s(&fpLogFile, strFilePath, "a+"))
	{
		fseek(fpLogFile, 0, SEEK_END);
		fileLength = ftell(fpLogFile);
		if (fileLength < 2) {
			fprintf_s(fpLogFile, "Plus-Minus,Source,Floating,[1]SP0,[2]SP1,[3]SP2,[4]SP3,[5]SP4,[6]SP5,[7]SP6,[8]SP7,[9]SCL,[10]SDA,[11]ENB,[12]RESET,[13]D_P0,[14]D_N0,[15]D_P1,[16]D_N1,[17]D_P2,[18]D_N2,[19]D_P3,[20]D_N3,[21]GPIO_0,[22]GPIO_1,[23]GPIO_2,[24]GPIO_3,[25]AUX,[26]MCLK,[27]RX_ENB  ");
			fprintf_s(fpLogFile, "\n");
		}

		if (bSource_CC == DCR_SOURCE_CC)
			fprintf_s(fpLogFile, "CC,");
		else
			fprintf_s(fpLogFile, "CV,");

		if (bPlusMinus == DCR_OSTEST_MINUS)
			fprintf_s(fpLogFile, "Minus,");
		else
			fprintf_s(fpLogFile, "PLUS,");

		if (bFlot_mode == FLOAT_MODE)
			fprintf_s(fpLogFile, "Float,");
		else
			fprintf_s(fpLogFile, "Non-Float,");

		for (i = 0; i < 27; i++)
			fprintf_s(fpLogFile, "%f,", fData[i]);

		fprintf_s(fpLogFile, "\n");
		fclose(fpLogFile);
	}
}