#pragma once
#include <map>
#include <string>
#include <chrono>
#include <vector>
#include "RegisterSetFileInterface.hpp"

#define MAX_PWR_CHANNEL		8
#define MAX_DP_LANE			4
#define MAX_GPIO			16
#define SINGLE_COMMAND		100
#define MAX_NVM_PAGE		128 + 256
#define MAX_NVM_DATA		64
#if 0 //chrono version
#define GetTimeStart() std::chrono::system_clock::now()
#define GetTimeFinish(varName) (double(std::chrono::nanoseconds(std::chrono::system_clock::now() - varName).count()) / 1000000.0)
#else //performancecounter version
static double GetPerformanceFrequency() {
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	return (freq.QuadPart / 1000);
}
static double gfreq = GetPerformanceFrequency();
static LARGE_INTEGER GetTimeStart() {
	LARGE_INTEGER ret;
	QueryPerformanceCounter(&ret);
	return ret;
}
static double GetTimeFinish(LARGE_INTEGER& timeStart) {
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	return double(now.QuadPart - timeStart.QuadPart) / gfreq;
}
#endif

class CCheetahBdCnt
{
private:
	// Board Status
	BOOL	m_bRxBdConnect;
	BOOL	m_bTxBdConnect;

	// HVS_HW
	float	m_fVoltageVal[MAX_PWR_CHANNEL + 1];
	float	m_fMCLKVal;
	BOOL	m_bVoltageSet[MAX_PWR_CHANNEL + 1];
	BOOL	m_bExt5VSet;
	BOOL	m_bMCLKSet;

	// SENSOR_SET
	WORD	m_wSlaveAddr;
	BOOL	m_bENB;
	BOOL	m_bReset;
	int		m_nI2cMode;
	int		m_nI2cSpeed;
	int		m_nOutMode;
	int		m_nSizeX;
	int		m_nSizeY;
	int		m_nOffsetTop;
	int		m_nOffsetBtm;
	int		m_nDummySize;
	int		m_nDataFormat;
	float	m_fDpSpeed;
	int		m_nVirtualCH;
	WORD	m_wLaneSelect;
	WORD	m_wLaneFormat;
	int		m_nInitMode;
	BOOL	m_bPreCoding;
	BOOL	m_bFEC;
	BOOL	m_bGLP_OnOff;
	int		m_nPLDO_OnOff;	//1 : SYS_I2C, 2 : OS_I2C
	int		m_nImgTimeout;
	int		m_nTPS1ErrorMaskOFF;
	int		m_nStdDevMode;	//0 : OFF, 1 : ON(No image save), 1 : ON(Image save)

	// OIS_SET
	WORD	m_wOisSlvAddr;
	WORD	m_wOisSlvAddr2;
	int		m_nOisSpeed;
	int		m_nOisWriteDelay;
	int		m_nOisReadDelay;
	int		m_nOisStepDelay;
	int		m_nOisWriteByteCnt;
	int		m_nOisReadByteCnt;
	int		m_nOisReadByteCnt2;
	int		m_nOisDataReadCnt;
	int		m_nOisDataStepCnt;

	// NVM Read Golden Data
	BOOL	m_bNVM_OnOff;
	int		m_nGoldenNVM[MAX_NVM_PAGE][MAX_NVM_DATA];

	//Tact time
	LARGE_INTEGER	m_iStart, m_iEnd, m_iFreq;

	//CRC32 Setting
	BOOL	m_bREG_CRC32_OnOff;
	int		m_nCRC32_Cnt;
	int		m_nCRC32_Value;
	WORD	m_wCRC32_Buf[65535];

	//HW Trigger Mode
	BOOL	m_bHwTrigModeON;
	int		m_nHwTrigModeCnt;
	
	//Init Register Sequence
	int		m_nInitSeqCnt;
	int		m_nInitSeqCntChgMode;
public:
	CCheetahBdCnt(void);
	~CCheetahBdCnt(void);
	int m_enbBatchMode;
	int m_aeLastMode;
	int m_bertOnStream;

	// Load ini.file & Save All Parameters in private:
	void	ReadIni(int nAging = 0);

	// Read Parameters
	BOOL	GetRxBdConnectStatus();
	BOOL	GetTxBdConnectStatus();
	float	GetVoltageVal(int nChannel = 0);
	float	GetMCLKVal();
	WORD	GetSlaveAddr();
	BOOL	GetENB();
	BOOL	GetReset();
	BOOL	GetNvmOnOff();
	int		GetI2cMode();
	int		GetI2cSpeed();
	int		GetOutMode();
	int		GetSizeX();
	int		GetSizeY();
	int		GetSizeOffsetTop();
	int		GetSizeOffsetBtm();
	int		GetDataFormat();
	int		GetDummySize();
	int		GetVirtualChannel();
	float	GetDpSpeed();
	DWORD	GetPxlCount();
	DWORD	GetDataXSize();
	BOOL	GetRegCRC32();
	int		GetPLDOMode();
	int		GetStdDevMode();
	int		CalDummySize();
	int		GetImgTimeout();
	int		GetTPS1ErrorMaskOFF();
	int		GetHwTrigModeOn();
	int		GetHwTrigModeCnt();
	BOOL	GetGLPOnOff();

	int		GetOisWriteByteCnt();
	int		GetOisReadByteCnt();
	int		GetOisReadByteCnt2();
	int		GetOisDataReadCnt();
	int		GetOisDataStepCnt();

	int		GetInitSeqCnt();
	int		GetInitSeqCntChgMd();

	// Write Parameters
	void	SetSlaveAddr(WORD wSet);
	void	SetI2cMode(int nSet);
	void	SetI2cSpeed(int nSpeed);
	void	SetVirtualChannel(int nSet = 0);
	void	SetENB(BOOL bSet = FALSE);
	void	SetReset(BOOL bSet = FALSE);
	void	SetOutMode(int nSet = 0);
	void	SetExt5V(BOOL bSet = FALSE);
	void	SetNvmOnOff(BOOL bSet = FALSE);
	void	SetRegCRC32(BOOL bSet = FALSE);
	void	SetPLDOMode(int nSet = FALSE);
	void	SetHwTrigModeOn(BOOL bSet = FALSE);
	void	SetHwTrigModeCnt(int nSet = FALSE);
	void	SetStdDevMode(int nSet = FALSE);
	void	SetGLPOnOff(BOOL bSet);

	// Cheetah Board Control I2C
	int		I2cWrite(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData);
	int		I2cRead(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr);

	// Cheetah Board Control Repeater I2C
	int		I2cWriteRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData);
	int		I2cReadRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr);

	// Cheetah Board Control External Repeater I2C
	int		I2cWriteExRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData);
	int		I2cReadExRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr);

	// Cheetah Board Control MCU I2C
	int		I2cWriteMcu(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData);
	int		I2cReadMcu(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr);

	// Cheetah Board Control O/S I2C
	int 	I2cWriteOs(int nDataMode, WORD wRegSlvAddr, WORD wRegData);
	int		I2cReadOs(int nDataMode, WORD wRegSlvAddr);

	// Cheetah Board Control Sequence : Individual
	BOOL	SeqRxBdConnect();
	int		SeqPowerOnOff(BOOL bOn = FALSE);
	int		SeqMCLKSet(float fMCLK, BOOL bPGMOSC = TRUE);
	int		SeqDpInitializeSet();
	int		SeqEnbResetSet();
	int		SeqI2CSpeedSet();
	int		SeqRegisterSet(LPSTR strRegSection, BOOL bIsHVSHeader = FALSE, int nAgingNo = 0, char* pGetCmbHeaderTxt = nullptr);
	int		SeqRegisterSetVector(std::vector<regCommandSet> vList);
	int		SeqRegisterSetBatch(LPSTR strRegSection, BOOL bIsHVSHeader = FALSE, int nAgingNo = 0);
	int		SeqRegisterSetBatch_Preloaded(int nindex);
	int		SeqCheckLinkTraining();
	int		SeqOisGetData(int nOisType, BYTE* pByWriteBuf, BYTE* pByDataBuf, BYTE* pByDataBuf2);		//nOisType: 0=GetData, 1=GetDataEx, 2=GetDataEx2
	int		SeqGetDataGIS(LPSTR strRegSection, BYTE* btDatabuf);

	//batch
	std::map<std::string, int> m_mDepthRegisterIndex;
	int		SeqRegisterSetBatch_Preloading_Depth(int nAgingNo = 0);

	// Cheetah Board Control Sequence : Set
	int		SeqSensorOn(int nAging = 0, char* pGetCmbHeaderTxt = nullptr);
	int		SeqSensorOn_ChangeMode(int nAging = 0, char* pGetCmbHeaderTxt = nullptr);
	int		SeqSensorOn_EyeScan(char* pGetCmbHeaderTxt = nullptr);
	int		SeqSensorOff(int nAging = 0, char* pGetCmbHeaderTxt = nullptr);
	BOOL	SeqGetSingleImage(BYTE* pBuffer, int nCaptureCnt, int nFrameCnt, int nRetryCnt);
	BOOL	SeqGetSingleImage_Trigger(BYTE* pBuffer, int nRetryCn);
	BOOL	SeqGetSingleImage_Trigger_Ex(BYTE* pBuffer, int nRetryCn);
	BOOL	SeqGetStdDevImage(HWND hDisplayDlg, BOOL bImageSave = FALSE);
	BOOL	seqCheckRealImgae_CRC();

	// ON(Toronto Sensor) NVM Read Test Sequence
	void	SeqReadNVM_ON(int nAging = 0);

	//Etc Function
	double	GetTactTime(BOOL bIsStart);

	//VCM(TEST) - JSY(20230516)
	UINT	Standby_Configuration(UINT nUsbID, UINT nSite);
	BYTE*	getBooleanArray(BYTE b, UINT bits);
	void	convertBuffer(BYTE* dest, DWORD* src, int size);
	UINT	Patch(UINT nUsbID, UINT nSite);
	UINT	Standby_to_Active_Transition(UINT nUsbID, UINT nSite, int nPatch);
	UINT	VCM_Init(UINT nUsbID, UINT nSite, int nPatch);
	UINT	VCM_Move(UINT nUsbID, UINT nSite, UINT nSlave, UINT nDAC);
	UINT	VCM_Max(UINT nUsbID, UINT nSite, UINT nSlave);
	UINT	VCM_Min(UINT nUsbID, UINT nSite, UINT nSlave);

	//AE
	int		AutoExposure(int nMode, BOOL bDebugMode, int nAgingNo = 0);
};
extern CCheetahBdCnt gClsCheetahBdCnt;