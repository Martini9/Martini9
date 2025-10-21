#include "Cheetah_SF_PWR_DLL.h"
#include "HVS_JPEGLib.h"
#include "CheetahBdCnt.h"
#include "Image.h"

#define SP_ARRAY(type, name, size) std::shared_ptr<type> name(new type[size], std::default_delete<type[]>())
#define COMPARE(text1, text2)	(strnicmp(text1, text2, strlen(text2)) == 0)
#define ALIGNED_SIZE(size, alignment) (((size) + (alignment - 1)) & ~((alignment) - 1))

#define MAX_HVS_HEADER	50
#define MAX_VALUE		20
#define MAX_ADDRESS		20
#define MAX_AGING		10

#define BIT8_BIT8			0
#define BIT8_BIT16			1
#define BIT16_BIT8			2
#define BIT16_BIT16			3

#define PLAYMODE_INIT			0
#define PLAYMODE_STOP			1
#define PLAYMODE_PLAY			2
#define PLAYMODE_SKIP			3
#define PLAYMODE_AGING_TEST		4
#define PLAYMODE_AGING_END		5

#define FW_UPDATE_TX			0
#define FW_UPDATE_RX			1

#define I2CSET_LEGACY			0
#define I2CSET_BATCH_INDEX		3
#define I2CSET_BATCH_NAME		4

#define	MAX_I2CSYNC_SIZE	64

extern	HINSTANCE		ghInstApp;
extern	HWND			ghMainDlg;
extern	char			gRootDir[MAX_PATH];			// SDP Program File Path
extern	int				gnDeviceIndex;				// Rx-B'd Switch Index Number
extern	int				gnCurrentSensorNo;			// Selected Main Test Sensor Setting Point
extern	int				gnAgingSensorNo[MAX_AGING];	// Selected Aging Test Sensor Setting Point
extern	int				gnPlayMode;					// Cheetah B'd Status Check
extern	SENSOR_TEST		gSensorName;				// Sensor Setting List

extern	std::string gstrCurrentHeader;
extern	std::string gstrAgingHeader[MAX_AGING];

extern	HBITMAP	g_hbit;
extern	BOOL	gbEngineerMode;
extern	int		gnFwMode;

extern	BYTE*	gpDataBuffer;
extern	BYTE*	gpRawBuffer;
extern	BYTE*	gpBmpBuffer;
extern	BYTE*	gpRefBuffer;
extern  BYTE*	gpI2CSyncBuffer[MAX_I2CSYNC_SIZE];
extern	BYTE*	gpGlpSyncBuffer[MAX_I2CSYNC_SIZE];

DWORD	WINAPI	ThreadPlaySeq(LPVOID Temp);
DWORD	WINAPI	ThreadStopSeq(LPVOID Temp);
DWORD 	WINAPI	ThreadOisSeq(LPVOID Temp);
DWORD	WINAPI	ThreadFWSeq(LPVOID Temp);
DWORD	WINAPI	ThreadAutoEyescanSeq(LPVOID Temp);

INT_PTR WINAPI	MainDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LONG	WINAPI	DIsplayDlgProc(HWND hwnd, UINT uiMessage, WPARAM wParam, LPARAM lParam);

void	Parsing_ImageData(BYTE* pDataBuffer, int iChannel = 0);
void	Parsing_GLPData(BYTE* pDataBuffer, int iSizeX, int iSizeY, WORD* pData_Left, WORD* pData_Right);
void	ListOut(LPCSTR format, ...);
void	funcSaveEyeScanData(float* fData);
void	funcSaveOSData(BOOL bPlusMinus, BOOL bSource_CC, BOOL bFlot_mode, float* fData);

void	funcBatchPreload(int nI2CSetMode = 0, int nSensorSetIndex = 0);

UINT	HVS_Option_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault);
BOOL	HVS_Option_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize);
BOOL	HVS_Option_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData);
BOOL	HVS_Option_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str);

UINT	HVS_Header_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault, int nAgingNo = 0);
BOOL	HVS_Header_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize, int nAgingNo = 0);
float	HVS_Header_Read_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fDefault, int nAgingNo = 0);

BOOL	HVS_Header_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData, int nAgingNo = 0);
BOOL	HVS_Header_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str, int nAgingNo = 0);
BOOL	HVS_Header_Write_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fData, int nAgingNo = 0);

UINT	HVS_GIS_Read_Int(LPCTSTR lpAppName, LPCTSTR lpKey, INT nDefault, int nAgingNo = 0);
BOOL	HVS_GIS_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize, int nAgingNo = 0);
float	HVS_GIS_Read_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fDefault, int nAgingNo = 0);

BOOL	HVS_GIS_Write_Int(LPCTSTR lpAppName, LPCTSTR lpKey, UINT nData, int nAgingNo = 0);
BOOL	HVS_GIS_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str, int nAgingNo = 0);
BOOL	HVS_GIS_Write_Float(LPCTSTR lpAppName, LPCTSTR lpKey, float fData, int nAgingNo = 0);

std::vector<std::string> funcGetFileList(const char strSetFolderPath[MAX_PATH], const std::vector<std::string>& v_strExcludeList);
void funcGetMultiSensorHeaderIni(HWND hDlg);
std::string funcGetSelectedComboText(HWND hCombo);