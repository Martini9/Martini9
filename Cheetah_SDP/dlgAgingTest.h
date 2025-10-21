#define MAX_AGING		10
#define MAX_FAIL_TYPE	12

class CAgingTestResult
{
private:
	int m_nAgingFailCnt[MAX_AGING][MAX_FAIL_TYPE];
	int m_nCurrentTestNo;
	int	m_nCurrentAgingNo;
	int	m_nCurrentImageNo;

public:
	void	CopySelectedComboText(HWND hDlg, int comboId, char* pGetCmbTxt);
	void	SetCurrentTestNo(int nTestNo);
	void	SetCurrentAgingNo(int nAgingNo);
	void	SetCurrentImageNo(int nImageNo);
	int		GetCurrentTestNo();
	int		GetCurrentAgingNo();
	int		GetCurrentImageNo();
	void	ClearAgingFailCnt();
	void	AddAgingFailCnt(int nAgingNo, int nSensorOn, BOOL bAgingCapture=TRUE, int nAgingBitError=0);
	int		GetAgingFailCnt(int nAgingNo, int nFailType);
};
extern CAgingTestResult gClsAtResult;

DWORD	WINAPI		ThreadAgingSeq(LPVOID Temp);
DWORD	WINAPI		ThreadAgingGisSeq(LPVOID Temp);
BOOL	CALLBACK	AgingTestDlgProc(HWND hDlg, UINT msg, UINT wParam, LONG lParam);
