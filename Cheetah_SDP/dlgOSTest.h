#define MAX_OS_TEST_PIN	27
#define OS_RESULT_SHORT -1
#define OS_RESULT_OPEN	-2
#define OS_RESULT_PASS	1

extern HWND ghOsTestDlg;

class COSTestResult {
private:
	float	m_fOSSpec[2][MAX_OS_TEST_PIN];
	float	m_fOSSource[MAX_OS_TEST_PIN];
	BOOL	m_bOSChkbox[MAX_OS_TEST_PIN];
	float	m_fOSMeasured[MAX_OS_TEST_PIN];
	int		m_nPass[MAX_OS_TEST_PIN];
	int		m_nSleep[MAX_OS_TEST_PIN];
public:
	void	ReadIniOSTestChkbox(BOOL bP_M, BOOL bC_V, BOOL bC_F);
	void	ReadIniOSTestSpec(BOOL bP_M, BOOL bC_V, BOOL bC_F);
	void	ReadIniOSTestSource(BOOL bP_M, BOOL bC_V, BOOL bC_F);
	void	ReadIniOSTestSleep();

	void	InitMeasuredVals();

	// "Get" Functions should be called after "ReadIni" Functions
	float	GetOSTestSpecLower(int nPinNo);
	float	GetOSTestSpecUpper(int nPinNo);
	float	GetOSTestSource(int nPinNo);
	int		GetOSTestSleep(int nPinNo);
	BOOL	GetOSTestChkbox(int nPinNo);

	void	SetOSTestMeasured(int nPinNo, float fMeasured);
	void	SetOSTestResult(int nPinNo, int nResult);
	int		GetOSTestResult(int nPinNo);
	void	SaveLogTestResult(BOOL bP_M, BOOL bC_V, BOOL bC_F, char* pFilePath = NULL);
};
extern COSTestResult gClsOtResult;

BOOL CALLBACK OSTestDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam);
BOOL CALLBACK OSOptionDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam);
BOOL CALLBACK OSSpecDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam);

DWORD	WINAPI		ThreadOsTestSeq(LPVOID Temp);
BOOL	OnTestSequence_OS(HWND hDlg, BOOL bP_M, BOOL bC_V, BOOL bC_F, char* pFilePath = NULL);
BOOL	HVS_OS_Read_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR lpDefault, LPTSTR lpReturn, DWORD nSize);
BOOL	HVS_OS_Write_String(LPCTSTR lpAppName, LPCTSTR lpKey, LPCSTR str);