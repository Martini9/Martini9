#pragma once
#ifndef _CHTINTERFACE_H_
#define _CHTINTERFACE_H_
#include <stdint.h>
#define MAX_DEVICE 4

#define	DYNAMIC_MODE		0
#define	STANDBY_MODE		1
#define	STANDBY_EXT_MODE	2

//DCR Board functions
#define DCR_OSTEST_MINUS	0
#define DCR_OSTEST_PLUS		1
#define DCR_SOURCE_CC		0
#define DCR_SOURCE_CV		1

#define NON_FLOAT_MODE		0
#define FLOAT_MODE			1

#define	TX_UPDATE			0
#define	RX_UPDATE			1

#define	AUTO_EYESCAN_EQ_CNT					16

#define IMAGE_TYPE			0
#define GLP_TYPE			1
#define ERROR_INFO_SIZE		28

#define GIS_STEP_MAX		64
#define GIS_DATA_MAX		255
#define GIS_SFR_SCORE_CNT	8

struct GIS_I2C_Info
{
	int		nSkipCnt;
	int		nCaptureCnt;

	// Set EOF I2C Information
	int		nStep_EOF;
	BYTE	btSlaveAddr_EOF[GIS_STEP_MAX];
	int		nWriteCnt_EOF[GIS_STEP_MAX];
	BYTE	btWriteBuf_EOF[GIS_DATA_MAX];

	// Set SOF I2C Information
	int		nStep_SOF;
	int		nWriteCnt_SOF[GIS_STEP_MAX];
	BYTE	btSlaveAddr_Write_SOF[GIS_STEP_MAX];
	BYTE	btWriteBuf_SOF[GIS_DATA_MAX];
	int		nReadCnt_SOF[GIS_STEP_MAX];
	BYTE	btSlaveAddr_Read_SOF[GIS_STEP_MAX];

	// Get SOF I2C Infomation
	BYTE	btGetRdSfrScore[GIS_SFR_SCORE_CNT];
	BYTE	btGetRdI2CData[GIS_STEP_MAX * GIS_STEP_MAX];

	// Get GLP V-Size
	WORD	wGetGlpSizeV;
};


//**************************************************************************************
//  Channel Power
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_Program_PowerSetM(int nBoard, int ch_index, float fvolt);
extern "C" __declspec(dllexport) int CHT_Program_PowerOffAll(int nBoard);
extern "C" __declspec(dllexport) int CHT_IOlevel_Set(int nBoard, float fVolt);

//**************************************************************************************
//  M.Clock
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_CLK_Select(int nBoard, int nSelect);
extern "C" __declspec(dllexport) int CHT_CLK_Set(int nBoard, double fVal_MHz);

//**************************************************************************************
//  GPIO Control
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_GPIOWrite(int nBoard, int ionum, BOOL bHigh);
extern "C" __declspec(dllexport) int CHT_GPIORead(int nBoard, int ionum, LPBOOL pbHigh);

extern "C" __declspec(dllexport) int CHT_GPIOWrite_OS(int nBoard, int ionum, BOOL bHigh);
extern "C" __declspec(dllexport) int CHT_GPIORead_OS(int nBoard, int ionum, LPBOOL pbHigh);

extern "C" __declspec(dllexport) int CHT_GPIOWrite_Current(int nBoard, int ionum, BOOL bHigh);
extern "C" __declspec(dllexport) int CHT_GPIORead_Current(int nBoard, int ionum, LPBOOL pbHigh);

extern "C" __declspec(dllexport) int CHT_SEN_ResetPin(int nBoard, BOOL bReset);
extern "C" __declspec(dllexport) int CHT_SEN_EnablePin(int nBoard, BOOL bEnble);
extern "C" __declspec(dllexport) int CHT_SEN_ExtPower(int nBoard, BOOL bEnable);

//**************************************************************************************
//  Serial Number
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_GPIOWrite_SN(int nBoard, BOOL bHigh);
extern "C" __declspec(dllexport) int CHT_SerialNum_Write(int nBoard, BOOL bMode, int iWCnt, char* buf);
extern "C" __declspec(dllexport) int CHT_SerialNum_Read(int nBoard, BOOL bMode, int iRCnt, char* buf);

//**************************************************************************************
//  Current test
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_CurrentMeasure_Start(int nBoard, int nMode);
extern "C" __declspec(dllexport) int CHT_CurrentMeasure_End(int nBoard);

// nADCSPS : ADC Speed(0 ~ 7)
extern "C" __declspec(dllexport) int CHT_DynamicMeasure(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValue, int nADCSPS = 7, int nStartDelay = 0, int nStepDelay = 0);
extern "C" __declspec(dllexport) int CHT_StandbyMeasure(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValue, int nADCSPS = 7, int nStartDelay = 0, int nStepDelay = 0);
extern "C" __declspec(dllexport) int CHT_DynamicMeasure2(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValueBuffer, int ADCSPS = 7, int nStartDelay = 0, int nStepDelay = 0);
extern "C" __declspec(dllexport) int CHT_StandbyMeasure2(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValueBuffer, int ADCSPS = 7, int nStartDelay = 0, int nStepDelay = 0);

extern "C" __declspec(dllexport) int CHT_DynamicOffset(int nBoard, int* offsetvalues, float fCH0_volt, float fCH1_volt, float fCH2_volt, float fCH3_volt, float fCH4_volt, float fCH5_volt, float fCH6_volt, float fCH7_volt, float fIO_volt, BOOL bChPw_OnOff = TRUE, int nADCSPS = 7);
extern "C" __declspec(dllexport) int CHT_StandbyOffset(int nBoard, int* offsetvalues, float fCH0_volt, float fCH1_volt, float fCH2_volt, float fCH3_volt, float fCH4_volt, float fCH5_volt, float fCH6_volt, float fCH7_volt, float fIO_volt, BOOL bChPw_OnOff = TRUE, int nADCSPS = 7);

extern "C" __declspec(dllexport) int CHT_CurrentMeasure_Start_Ex(int nBoard, int* p_nMode);
extern "C" __declspec(dllexport) int CHT_DynamicOffset_Ex(int nBoard, int* offsetvalues, BOOL * p_bCH_OnOff, float* p_fCH_volt, float fIO_volt, BOOL bChPw_OnOff = TRUE, int nADCSPS = 7);
extern "C" __declspec(dllexport) int CHT_StandbyOffset_Ex(int nBoard, BOOL* p_bDynamic_Mode, int* offsetvalues, BOOL * p_bCH_OnOff, float* p_fCH_volt, float fIO_volt, BOOL bChPw_OnOff = TRUE, int nADCSPS = 7);

//Old Ver
extern "C" __declspec(dllexport) int CHT_CurrentMeasure_Start_Old(int nBoard, int nMode);
extern "C" __declspec(dllexport) int CHT_CurrentMeasure_Start_Ex_Old(int nBoard, int* p_nMode);
extern "C" __declspec(dllexport) int CHT_DynamicMeasure_Old(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValue);
extern "C" __declspec(dllexport) int CHT_StandbyMeasure_Old(int nBoard, int nPwrCh, int offset_value, int nMeasureConut, float* pfMeasureValue);

//**************************************************************************************
//  O/S test
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_OSTest_StartM(int nBoard, BOOL bOS_PlusMinus, BOOL bSourceType, BOOL bFloatMode, BOOL bNewLkgMoode = FALSE);
extern "C" __declspec(dllexport) int CHT_OSTest_UnitPinM(int nBoard, int  pinNo, float Iforcevalue, int count, float* measurevalue, int iSleep = 50);
extern "C" __declspec(dllexport) int CHT_OSTest_End(int nBoard);

//**************************************************************************************
//  About toolkit connection function
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_OpenDevice();
extern "C" __declspec(dllexport) int CHT_CloseDevice();
extern "C" __declspec(dllexport) int CHT_LVDS_Init(int nBoard);
extern "C" __declspec(dllexport) int CHT_LVDS_Close(int nBoard);
extern "C" __declspec(dllexport) int CHT_FW_GetDate(int nBoard, DWORD* nRxVer, DWORD* nTxVer);

//**************************************************************************************
//  Image control function
//**************************************************************************************

extern "C" __declspec(dllexport) int CHT_LVDS_Start(int nBoard);
extern "C" __declspec(dllexport) int CHT_LVDS_Stop(int nBoard);
extern "C" __declspec(dllexport) int CHT_LVDS_SetResolution(int nBoard, WORD xRes, WORD yRes);
extern "C" __declspec(dllexport) int CHT_LVDS_GetResolution(int nBoard, DWORD* xRes, DWORD* yRes);
extern "C" __declspec(dllexport) int CHT_LVDS_GetFrame(int nBoard, int nCaptureCnt, int nFrameCnt, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_LVDS_Trigger(int nBoard, int nVCh, DWORD nCnt, BYTE* buf, int* ErrCnt);
extern "C" __declspec(dllexport) int CHT_LVDS_Trigger_Signal(int nBoard);
extern "C" __declspec(dllexport) int CHT_LVDS_GetFrameEx(int nBoard, int nVCh, DWORD nCnt, BYTE* buf, DWORD* pErrCodes, BOOL bGetErrorFrame, int nCaptureCnt = 1, int nTargetCnt = 1, BOOL bPacketType = IMAGE_TYPE);
extern "C" __declspec(dllexport) int CHT_LVDS_GetMultiFrameEx(int nBoard, int nVCh, DWORD nCnt, int nFrameCnt, BYTE** buf, DWORD** pErrCodes, BOOL bGetErrorFrame, BOOL bPacketType = IMAGE_TYPE);
extern "C" __declspec(dllexport) int CHT_LVDS_GetFramesStdDeviation(int nBoard, int nVCh, DWORD nCnt, DWORD nCountUnpack, BYTE* pImageStdDev, BYTE* pImage0, BYTE* pImage1, BYTE* pImage2, BYTE* pImage3, BYTE* pImage4);

extern "C" __declspec(dllexport) int CHT_LVDS_GetFrame_I2CSync(int nBoard, DWORD nCnt, int iTotalStep, GIS_I2C_Info* stI2CparaArr, BYTE** pImgBuf, BOOL bGlpOn, BYTE** pGlpBuf);
extern "C" __declspec(dllexport) int CHT_LVDS_GetFrame_I2CSync_Check(int nBoard, int nCaptureCnt, int nCheckTime);
extern "C" __declspec(dllexport) DWORD CHT_LVDS_GIS_GetError(int nBoard);

typedef void(*CHT_HwTrg_GetFrameCB) (LPVOID caller, int nBoard, int nCount, BYTE* img, DWORD* error);
extern "C" __declspec(dllexport) int CHT_LVDS_HwTrigger_Start_Callback(int nBoard, int nVCh, DWORD nCnt, DWORD nBufCnt, LPVOID caller, CHT_HwTrg_GetFrameCB pfunc, BOOL bGetErrorFrame);
extern "C" __declspec(dllexport) int CHT_LVDS_HwTrigger_Start(int nBoard, int nVCh, DWORD nCnt, DWORD nBufCnt, BYTE** buf, DWORD** pErrCodes, BOOL bGetErrorFrame);
extern "C" __declspec(dllexport) int CHT_LVDS_HwTrigger_Stop(int nBoard);
extern "C" __declspec(dllexport) int CHT_LVDS_HwTrigger_Status(int nBoard, int* nFrameCnt);

extern "C" __declspec(dllexport) int CHT_DP_Init(int nBoard, float fSpeed, int nBPC, WORD wLaneFormat = 0x3210, int iPreFECMode = 0xFF);
extern "C" __declspec(dllexport) int CHT_DP_LinkDone(int nBoard, WORD wCheckLane = 0x1000, float fTimeOut_ms = 2000);
//**************************************************************************************
//  I2C function
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_I2C_ALL_Reset(int nBoard);

extern "C" __declspec(dllexport) int CHT_I2C_SYS_Reset(int nBoard);
extern "C" __declspec(dllexport) int CHT_I2C_SYS_Set_Clock(int nBoard, int nClock);
extern "C" __declspec(dllexport) int CHT_I2C_SYS_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_SYS_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_SYS_Read2(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

extern "C" __declspec(dllexport) int CHT_I2C_MCU_Reset(int nBoard);
extern "C" __declspec(dllexport) int CHT_I2C_MCU_Set_Clock(int nBoard, int nClock);
extern "C" __declspec(dllexport) int CHT_I2C_MCU_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_MCU_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_MCU_Read2(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

extern "C" __declspec(dllexport) int CHT_I2C_OS_Reset(int nBoard);
extern "C" __declspec(dllexport) int CHT_I2C_OS_Set_Clock(int nBoard, int nClock);
extern "C" __declspec(dllexport) int CHT_I2C_OS_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_OS_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

extern "C" __declspec(dllexport) int CHT_I2C_RPT_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_RPT_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

extern "C" __declspec(dllexport) int CHT_I2C_ExRPT_Reset(int nBoard);
extern "C" __declspec(dllexport) int CHT_I2C_ExRPT_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_ExRPT_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

extern "C" __declspec(dllexport) int CHT_I2C_RxE2P_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_RxE2P_Read(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);

//**************************************************************************************
//  Special I2C function
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_OIS_Reset(int nBoard);
extern "C" __declspec(dllexport) int CHT_OIS_SetClock(int nBoard, DWORD dwKHz);
extern "C" __declspec(dllexport) int CHT_OIS_SetDelay(int nBoard, DWORD dwWrDelay, DWORD dwRdDelay);
extern "C" __declspec(dllexport) int CHT_OIS_SetStepDelay(int nBoard, DWORD dwStepDelay);

extern "C" __declspec(dllexport) int CHT_OIS_GetData(int nBoard, BYTE byID, int nData, BYTE* dacBuf, int nRead, int nBytesPerRead, BYTE* hallBuf);
extern "C" __declspec(dllexport) int CHT_OIS_GetData_Ex(int nBoard, BYTE byID, int nData, BYTE* dacBuf, int nRead, int nBytesPerRead, BYTE* hallBuf, int nSteps);
extern "C" __declspec(dllexport) int CHT_OIS_GetData_Ex2(int nBoard, BYTE byID, int nData, BYTE* dacBuf, int nRead, int nBytesPerRead, BYTE* hallBuf, BYTE byID2, int nBytesPerRead2, BYTE* hallBuf2, int nSteps);

//**************************************************************************************
//  Etc. Function
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_DebugMode(BOOL bDebugMode);

extern "C" __declspec(dllexport) int CHT_Power_GetDllVersion(LPWORD pdwDllVersion1, LPWORD pdwDllVersion2, LPWORD pdwDllVersion3, LPWORD pdwDllVersion4);
extern "C" __declspec(dllexport) int CHT_Logic_GetDllVersion(LPWORD pdwDllVersion1, LPWORD pdwDllVersion2, LPWORD pdwDllVersion3, LPWORD pdwDllVersion4);
extern "C" __declspec(dllexport) int CHT_BoardReset(int nBoard);
extern "C" __declspec(dllexport) int CHT_SFP_Reset(int nBoard);

extern "C" __declspec(dllexport) int CHT_GetTemp(int nBoard, double* fFpga, double* fSFP);
extern "C" __declspec(dllexport) int CHT_Rx_GetTemp(int nBoard, double* fFpga, double* fSFP);
extern "C" __declspec(dllexport) int CHT_FAN_Enable(int nBoard, BOOL bEnable);
extern "C" __declspec(dllexport) int CHT_FAN_SetSpeed(int nBoard, DWORD dwCycle, DWORD dwFreq);

extern "C" __declspec(dllexport) int CHT_Flash_SpiInit(int nBoard, int nMode);
extern "C" __declspec(dllexport) int CHT_Flash_SpiClose(int nBoard);
extern "C" __declspec(dllexport) int CHT_Flash_SpiErase(int nBoard, int nMode);
extern "C" __declspec(dllexport) int CHT_Flash_SpiWriteAll(int nBoard, DWORD nCnt, BYTE* buf, int nMode);
extern "C" __declspec(dllexport) int CHT_Flash_SpiReadAll(int nBoard, DWORD nCnt, BYTE* buf, int nMode);

extern "C" __declspec(dllexport) int pSleep(double fMiliseconds);
//**************************************************************************************
//  Eye Scan
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_EyeScan_Init(int nBoard, int nLanaeSelect, int nPrescale);
extern "C" __declspec(dllexport) int CHT_EyeScan_GetData(int nBoard, int nLane, int nPrescale, float* fbuf, float* fWidth, float* fHeight);
extern "C" __declspec(dllexport) int CHT_Eyescan_AutoSeq(int nBoard, int nLane, int nPrescale, float(*fWidth)[AUTO_EYESCAN_EQ_CNT], float(*fHeight)[AUTO_EYESCAN_EQ_CNT], int nEqStart = 0, int nEqEnd = 15, int nEqStep = 1);

//**************************************************************************************
//  V-sync I2C(TBD)
//**************************************************************************************
extern "C" __declspec(dllexport) int CHT_I2C_VSync_Write(int nBoard, BYTE slAddr, DWORD nAddrLen, DWORD nAddr, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_SaveData(int nBoard, DWORD nCnt, BYTE* buf);
extern "C" __declspec(dllexport) int CHT_I2C_VSync_Start(int nBoarf);

extern "C" __declspec(dllexport) DWORD	CHT_CalcCRC32(int nCnt, WORD* wData);
extern "C" __declspec(dllexport) int CHT_Get_ErrorCnt(int nBoard, int* ErrCnt);
extern "C" __declspec(dllexport) int CHT_Set_ImgTimeout(int nBoard, int nTimeoutms);

extern "C" __declspec(dllexport) int CHT_CONFIG_REG(int nBoard, DWORD dwRegData);

//**************************************************************************************
//  Batch Functions
//**************************************************************************************

#include "RegisterSetFileInterface.hpp"
struct regCommandSetPack {
	std::string strSettingName;
	regCommandSet* pCommandList;
	int count;
};
extern "C" __declspec(dllexport) regCommandSet CHT_Batch_GetCommand_I2CWrite(BYTE slave8, DWORD addrLen, DWORD addrData, DWORD dataLen, BYTE* dataBuf);
extern "C" __declspec(dllexport) regCommandSet CHT_Batch_GetCommand_I2CRead(BYTE slave8, DWORD addrLen, DWORD addrData, DWORD dataLen);
extern "C" __declspec(dllexport) regCommandSet CHT_Batch_GetCommand_I2CReadCheck(BYTE slave8, DWORD addrLen, DWORD addrData, DWORD dataLen, BYTE* dataBuf, int retryCount);
extern "C" __declspec(dllexport) int CHT_Batch_Execute(int nBoard, int nCH, const std::vector<regCommandSet>& vCommnadList, DWORD sizeResultBuffer, BYTE* readBuf, int* runError);
extern "C" __declspec(dllexport) int CHT_Batch_Preload(int nBoard, int nCH, const std::vector<std::vector<regCommandSet>>& vvCommandList);
extern "C" __declspec(dllexport) int CHT_Batch_ExecutionIndex(int nBoard, int indexOfCommand, int* runError);
extern "C" __declspec(dllexport) int CHT_Batch_ExecutionName(int nBoard, char* nameOfRegisterSet, int* runError);
extern "C" __declspec(dllexport) int CHT_Batch_PreloadPtr(int nBoard, int nCH, const regCommandSetPack* pCommandList, const int countCommandList);
extern "C" __declspec(dllexport) int CHT_Batch_ExecutePtr(int nBoard, int nCH, const regCommandSetPack pCommandList, DWORD sizeResultBuffer, BYTE* readBuf, int* runError);
extern "C" __declspec(dllexport) int CHT_Batch_RunRegisterSet(int nBoard, int nCH, const char* strRegisterSetIniFile, const char* appName, BYTE uDefaultSlave, int nDefaultI2CMode, int useBurstMode, DWORD sizeResultBuffer, BYTE* readBuf, int* runError);
extern "C" __declspec(dllexport) int CHT_Batch_LoadRegisterSettings(int nBoard, int nCH, const char** strContents, int countOfRegisterSettings, const char** appNames, BYTE uDefaultSlave, int nDefaultI2CMode, int useBurstMode);
extern "C" __declspec(dllexport) int CHT_Batch_LoadSingleRegisterSettings(int nBoard, int nCH, const char* strContents, unsigned char uDefaultSlave, int nDefaultI2CMode, int useBurstMode);

//**************************************************************************************
//  Auto Exposure(AE), Auto Focus(AF) 
//**************************************************************************************

struct AutoExposureParameters {
	enum CHT_AE_Modes : DWORD {
		CHT_AE_Planar,
		CHT_AE_SFR,
		CHT_AE_Collimator
	};
	CHT_AE_Modes modeOfExposure;

	DWORD cfaOrder;
	DWORD pxlBitCount;
	DWORD roiSizeX;
	DWORD roiStartX;
	DWORD roiSizeY;
	DWORD roiStartY;
	DWORD imgSizeY;
	DWORD imgSizeX;

	DWORD BlankFrameCount;

	DWORD FineIntergrateTime;
	DWORD targetBrightness_Min;
	DWORD targetBrightness_Max;
	float targetBrightness_100Rank; //0 < value <100 

	float ExposureTimeStart;
	DWORD LineLength;
	DWORD pllVtMpy;
	DWORD pllVtPreDiv;
	DWORD pllVtpxckDiv;
	DWORD pllSynckDiv;
	DWORD pllMclk;
	DWORD DebugMode;
	DWORD opStatus;	//1 & 2 : Working, 3 : Done
	DWORD nDummySize;
	DWORD dwImgSize;	//This data use when DebugMode is TRUE
	int nDataFormat;
	int n12bitMode;		//0 : FULL bit use, 1 : [9:0]bit use, 2 : [10:1]bit use, 3 : [11:2]bit use
};

extern "C" __declspec(dllexport) int CHT_ISP_AutoExposure(int nBoard, AutoExposureParameters* param, float* resultCoarsINT);
extern "C" __declspec(dllexport) int CHT_LVDS_BERT(int nBoard, uint16_t* value, int bWithoutCallGetFrame);

struct AutoFocusParameters {
	enum CHT_AF_Modes : DWORD {
		CHT_AF_Tenengrad,
		CHT_AF_Laplacian
	};
	CHT_AF_Modes modeOfScore;

	DWORD cfaOrder;
	DWORD pxlBitCount;
	DWORD roiSizeX;
	DWORD roiStartX;
	DWORD roiSizeY;
	DWORD roiStartY;
	DWORD imgSizeY;
	DWORD imgSizeX;
	DWORD blankFrame;
	DWORD RGB_Gray_Coeff_R;
	DWORD RGB_Gray_Coeff_G;
	DWORD RGB_Gray_Coeff_B;
	DWORD DebugMode;
	DWORD opStatus;	//2 : Working, 3 : Done
	DWORD nDummySize;
	DWORD dwImgSize;	//This data use when DebugMode is TRUE	
	int nDataFormat;
	int n12bitMode;		//0 : FULL bit use, 1 : [9:0]bit use, 2 : [10:1]bit use, 3 : [11:2]bit use
};
//////////////////////////////////////////////////////////////
// 2024-11-27	yjwon	debug mode added
extern "C" __declspec(dllexport) int CHT_ISP_FocusScore_Set(int nBoard, AutoFocusParameters * param);
extern "C" __declspec(dllexport) int CHT_ISP_FocusScore_Read(int nBoard, AutoFocusParameters * param, int64_t * resultScore);
extern "C" __declspec(dllexport) int CHT_ISP_FocusScore_Search(AutoFocusParameters * param, int nMode, int* nDacCode, int64_t* nAfScore, int nCount, int nPSearchCnt);
#endif /* _CHTINTERFACE_H_ */