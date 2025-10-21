#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <TCHAR.h>
#include "dlgAgingTest.h"
#include "CheetahBdCnt.h"
#include "main.h"
#include "RegisterSetFileInterface.hpp"
#include "resource.h"
#include <memory>
#include <vector>
#include <string>


CCheetahBdCnt::CCheetahBdCnt(void)
{
	m_bRxBdConnect = FALSE;
	memset(m_fVoltageVal, 0, sizeof(m_fVoltageVal));
	m_fMCLKVal = 0;
	memset(m_bVoltageSet, 0, sizeof(m_bVoltageSet));
	m_bMCLKSet = FALSE;
	m_wSlaveAddr = 0x00;
	m_bENB = FALSE;
	m_bReset = FALSE;
	m_nI2cMode = 0;
	m_nI2cSpeed = 0;
	m_nOutMode = 0;
	m_nSizeX = 0;
	m_nSizeY = 0;
	m_nOffsetTop = 0;
	m_nOffsetBtm = 0;
	m_nDummySize = 32;
	m_nDataFormat = 0;
	m_fDpSpeed = 0.0f;
	m_bNVM_OnOff = FALSE;
	m_nVirtualCH = FALSE;
	m_wLaneSelect = 0x0011;
	m_wLaneFormat = 0x0123;
	m_nInitMode = FALSE;
	m_nPLDO_OnOff = FALSE;
	m_nStdDevMode = 0;

	m_bREG_CRC32_OnOff = FALSE;
	m_nCRC32_Cnt = 0;
	m_nCRC32_Value = 0;
	memset(m_wCRC32_Buf, 0, sizeof(m_wCRC32_Buf));

	m_enbBatchMode = 0;
	m_aeLastMode = 0;
	m_bertOnStream = 0;
}

CCheetahBdCnt::~CCheetahBdCnt(void)
{
}

void CCheetahBdCnt::ReadIni(int nAging)
{
	int i;
	char strRead[MAX_ADDRESS] = { 0 };

	// HVS_HW
	m_bVoltageSet[0] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin1_On", 0, nAging);
	m_bVoltageSet[1] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin2_On", 0, nAging);
	m_bVoltageSet[2] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin3_On", 0, nAging);
	m_bVoltageSet[3] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin4_On", 0, nAging);
	m_bVoltageSet[4] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin5_On", 0, nAging);
	m_bVoltageSet[5] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin6_On", 0, nAging);
	m_bVoltageSet[6] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin7_On", 0, nAging);
	m_bVoltageSet[7] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin8_On", 0, nAging);
	m_bVoltageSet[8] = HVS_Header_Read_Int("HVS_HW", "HW_PowerPinIO_On", 0, nAging);
	m_bExt5VSet = HVS_Header_Read_Int("HVS_HW", "HW_PowerPin_Ext5V_On", 0, nAging);

	for (i = 0; i <= MAX_PWR_CHANNEL; i++)
	{
		if (i == 0)		HVS_Header_Read_String("HVS_HW", "HW_PowerPin1_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 1)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin2_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 2)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin3_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 3)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin4_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 4)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin5_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 5)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin6_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 6)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin7_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 7)	HVS_Header_Read_String("HVS_HW", "HW_PowerPin8_Volt", "4.0", strRead, MAX_ADDRESS, nAging);
		else if (i == 8)	HVS_Header_Read_String("HVS_HW", "HW_PowerPinIO_Volt", "1.8", strRead, MAX_ADDRESS, nAging);

		m_fVoltageVal[i] = (float)atof(strRead);
	}
	m_bMCLKSet = HVS_Header_Read_Int("HVS_HW", "HW_OSC_TYPE", 1, nAging);
	HVS_Header_Read_String("HVS_HW", "HW_PGMFREQ", "24", strRead, MAX_ADDRESS, nAging);
	m_fMCLKVal = (float)atof(strRead);

	// SENSOR_SET
	HVS_Header_Read_String("SENSOR_SET", "HVS_SENSOR_SLAVEADDR", "0x10", strRead, MAX_ADDRESS, nAging);
	m_wSlaveAddr = (WORD)strtol(strRead, NULL, 16);
	m_bENB = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_ENB", 1, nAging);
	m_bReset = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_RESET", 1, nAging);
	m_nI2cMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_I2CMODE", 2, nAging);
	m_nI2cSpeed = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_I2CSPEED", 4, nAging);
	m_nOutMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_OUT_MODE", 2, nAging);
	m_nSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_SIZE_X", 4224, nAging);
	m_nSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_SIZE_Y", 3024, nAging);
	m_nOffsetTop = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_SIZE_OFFSET_TOP", 0, nAging);
	m_nOffsetBtm = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_SIZE_OFFSET_BTM", 0, nAging);
	m_nDataFormat = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_DATA_BIT", 10, nAging);
	m_nInitMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_INIT_MODE", 0);
	m_bPreCoding = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_PRECODING", 0);
	m_bFEC = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_FEC", 0);
	m_nCRC32_Value = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_CRC32", 0);
	m_nImgTimeout = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_TIMEOUT", 0);
	m_nTPS1ErrorMaskOFF = HVS_Header_Read_Int("SENSOR_SET", "TPS1_ERROR_MASK_OFF", 0);

	HVS_Header_Read_String("SENSOR_SET", "HVS_SENSOR_DPSPEED", "9.0", strRead, MAX_ADDRESS, nAging);
	m_fDpSpeed = (float)atof(strRead);

	// OIS_SET
	HVS_Header_Read_String("OIS_SET", "OIS_SLAVEADDR", "0x10", strRead, MAX_ADDRESS, nAging);
	m_wOisSlvAddr = (WORD)strtol(strRead, NULL, 16);
	HVS_Header_Read_String("OIS_SET", "OIS_SLAVEADDR2", "0x10", strRead, MAX_ADDRESS, nAging);
	m_wOisSlvAddr2 = (WORD)strtol(strRead, NULL, 16);
	m_nOisSpeed = HVS_Header_Read_Int("OIS_SET", "OIS_SPEED", 0, nAging);
	m_nOisWriteDelay = HVS_Header_Read_Int("OIS_SET", "OIS_WR_DELAY", 0, nAging);
	m_nOisReadDelay = HVS_Header_Read_Int("OIS_SET", "OIS_RD_DELAY", 0, nAging);
	m_nOisStepDelay = HVS_Header_Read_Int("OIS_SET", "OIS_STEP_DELAY", 0, nAging);
	m_nOisWriteByteCnt = HVS_Header_Read_Int("OIS_SET", "OIS_WR_BYTE", 0, nAging);
	m_nOisReadByteCnt = HVS_Header_Read_Int("OIS_SET", "OIS_RD_BYTE", 0, nAging);
	m_nOisReadByteCnt2 = HVS_Header_Read_Int("OIS_SET", "OIS_RD_BYTE2", 0, nAging);
	m_nOisDataReadCnt = HVS_Header_Read_Int("OIS_SET", "OIS_RD_COUNT", 0, nAging);
	m_nOisDataStepCnt = HVS_Header_Read_Int("OIS_SET", "OIS_STEP_COUNT", 0, nAging);

	HVS_Header_Read_String("SENSOR_SET", "HVS_SENSOR_LANE_SELECT", "0011", strRead, MAX_ADDRESS, nAging);
	m_wLaneSelect = (WORD)strtol(strRead, NULL, 16);

	HVS_Header_Read_String("SENSOR_SET", "HVS_SENSOR_LANE_FORMAT", "0123", strRead, MAX_ADDRESS, nAging);
	m_wLaneFormat = (WORD)strtol(strRead, NULL, 16);

	m_nInitSeqCnt = HVS_Header_Read_Int("SENSOR_INIT_REGISTER_SEQUENCE", "COUNT", 0, nAging);
	m_nInitSeqCntChgMode = HVS_Header_Read_Int("SENSOR_INIT_REGISTER_SEQUENCE_CHANGE_MODE", "COUNT", 0, nAging);
}

// Read Parameters
BOOL	CCheetahBdCnt::GetRxBdConnectStatus()
{
	return m_bRxBdConnect;
}
BOOL	CCheetahBdCnt::GetTxBdConnectStatus()
{
	return m_bTxBdConnect;
}
float	CCheetahBdCnt::GetVoltageVal(int nChannel)
{
	if (nChannel >= 0 && nChannel <= MAX_PWR_CHANNEL + 1)
		return m_fVoltageVal[nChannel];
	else
		return 0;
}
float	CCheetahBdCnt::GetMCLKVal()
{
	return m_fMCLKVal;
}
WORD	CCheetahBdCnt::GetSlaveAddr()
{
	return m_wSlaveAddr;
}
BOOL	CCheetahBdCnt::GetENB()
{
	return m_bENB;
}
BOOL	CCheetahBdCnt::GetReset()
{
	return m_bReset;
}
int		CCheetahBdCnt::GetI2cMode()
{
	return m_nI2cMode;
}
int		CCheetahBdCnt::GetI2cSpeed()
{
	return m_nI2cSpeed;
}
int		CCheetahBdCnt::GetOutMode()
{
	return m_nOutMode;
}
int		CCheetahBdCnt::GetSizeX()
{
	return m_nSizeX;
}
int		CCheetahBdCnt::GetSizeY()
{
	return m_nSizeY;
}
int		CCheetahBdCnt::GetSizeOffsetTop()
{
	return m_nOffsetTop;
}
int		CCheetahBdCnt::GetSizeOffsetBtm()
{
	return m_nOffsetBtm;
}
int		CCheetahBdCnt::GetImgTimeout()
{
	return m_nImgTimeout;
}
int		CCheetahBdCnt::GetTPS1ErrorMaskOFF()
{
	return m_nTPS1ErrorMaskOFF;
}

int		CCheetahBdCnt::GetDataFormat()
{
	return m_nDataFormat;
}

float	CCheetahBdCnt::GetDpSpeed()
{
	return m_fDpSpeed;
}

DWORD	CCheetahBdCnt::GetPxlCount()
{
	DWORD dwXsize;
	int nMultiplyX = 2;

	if (m_nDataFormat == 8)								nMultiplyX = 1;		// YUV
	else if (m_nDataFormat == 10)						nMultiplyX = 2;		// 8bit
	else if (m_nDataFormat == 12)						nMultiplyX = 2;		// 10-12bit

	dwXsize = nMultiplyX * m_nSizeX;

	return (DWORD)dwXsize * m_nSizeY;
}

DWORD	CCheetahBdCnt::GetDataXSize()
{
	DWORD dwXsize;
	int nMultiplyX = 2;

	if (m_nDataFormat == 8)								nMultiplyX = 1;		// YUV
	else if (m_nDataFormat == 10)						nMultiplyX = 2;		// 8bit
	else if (m_nDataFormat == 12)							nMultiplyX = 2;		// 10-12bit

	dwXsize = nMultiplyX * m_nSizeX;

	return dwXsize;
}

int	CCheetahBdCnt::CalDummySize()
{
	m_nDummySize = (int)(((~(m_nSizeX * m_nDataFormat) + 1) & 0xFF) / 8);
	return m_nDummySize;
}

int		CCheetahBdCnt::GetOisWriteByteCnt()
{
	return m_nOisWriteByteCnt;
}
int		CCheetahBdCnt::GetOisReadByteCnt()
{
	return m_nOisReadByteCnt;
}
int		CCheetahBdCnt::GetOisReadByteCnt2()
{
	return m_nOisReadByteCnt2;
}
int		CCheetahBdCnt::GetOisDataReadCnt()
{
	return m_nOisDataReadCnt;
}
int		CCheetahBdCnt::GetOisDataStepCnt()
{
	return m_nOisDataStepCnt;
}
int		CCheetahBdCnt::GetInitSeqCnt()
{
	return m_nInitSeqCnt;
}
int		CCheetahBdCnt::GetInitSeqCntChgMd()
{
	return m_nInitSeqCntChgMode;
}
BOOL	CCheetahBdCnt::GetNvmOnOff()
{
	return m_bNVM_OnOff;
}
int	CCheetahBdCnt::GetVirtualChannel()
{
	return m_nVirtualCH;
}
BOOL	CCheetahBdCnt::GetRegCRC32()
{
	return m_bREG_CRC32_OnOff;
}
int		CCheetahBdCnt::GetPLDOMode()
{
	return m_nPLDO_OnOff;
}
int		CCheetahBdCnt::GetStdDevMode()
{
	return m_nStdDevMode;
}
int		CCheetahBdCnt::GetDummySize()
{
	return m_nDummySize;
}
int		CCheetahBdCnt::GetHwTrigModeOn()
{
	return m_bHwTrigModeON;
}
int		CCheetahBdCnt::GetHwTrigModeCnt()
{
	return m_nHwTrigModeCnt;
}

BOOL	CCheetahBdCnt::GetGLPOnOff()
{
	return m_bGLP_OnOff;
}

// Write Parameters
void	CCheetahBdCnt::SetSlaveAddr(WORD wSet)
{
	m_wSlaveAddr = wSet;
}
void	CCheetahBdCnt::SetI2cMode(int nSet)
{
	m_nI2cMode = nSet;
}
void	CCheetahBdCnt::SetI2cSpeed(int nSpeed)
{
	m_nI2cSpeed = nSpeed;
}
void	CCheetahBdCnt::SetENB(BOOL bSet)
{
	m_bENB = bSet;
}
void	CCheetahBdCnt::SetReset(BOOL bSet)
{
	m_bReset = bSet;
}
void	CCheetahBdCnt::SetOutMode(int nSet)
{
	m_nOutMode = nSet;
}
void	CCheetahBdCnt::SetExt5V(BOOL bSet)
{
	m_bExt5VSet = bSet;
}
void	CCheetahBdCnt::SetNvmOnOff(BOOL bSet)
{
	m_bNVM_OnOff = bSet;
}
void	CCheetahBdCnt::SetVirtualChannel(int nSet)
{
	m_nVirtualCH = nSet;
}
void	CCheetahBdCnt::SetRegCRC32(BOOL bSet)
{
	m_bREG_CRC32_OnOff = bSet;
}
void	CCheetahBdCnt::SetPLDOMode(int nSet)
{
	m_nPLDO_OnOff = nSet;
}
void	CCheetahBdCnt::SetStdDevMode(int nSet)
{
	m_nStdDevMode = nSet;
}
void	CCheetahBdCnt::SetHwTrigModeOn(BOOL bSet)
{
	m_bHwTrigModeON = bSet;
}
void	CCheetahBdCnt::SetHwTrigModeCnt(int nSet)
{
	m_nHwTrigModeCnt = nSet;
}
void	CCheetahBdCnt::SetGLPOnOff(BOOL bSet)
{
	m_bGLP_OnOff = bSet;
}


// Cheetah Board Control I2C
int		CCheetahBdCnt::I2cWrite(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData)
{
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;
	}

	return CHT_I2C_SYS_Write(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData);
}

int		CCheetahBdCnt::I2cRead(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr)
{
	int		nRegData = 0;
	int		nAddrLength, nDataLength;
	BYTE	btData[2];
	int		iResult;

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		break;
	}

	iResult = CHT_I2C_SYS_Read(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData);

	if (iResult == TRUE)
	{
		if (nDataLength == 1)
			nRegData = btData[0];
		else if (nDataLength == 2)
		{
			nRegData = btData[0];
			nRegData <<= 8;
			nRegData += btData[1];
		}

		return nRegData;
	}
	else
		return -1;
}

int		CCheetahBdCnt::I2cWriteRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData)
{
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;
	}

	return CHT_I2C_RPT_Write(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData);
}

int		CCheetahBdCnt::I2cReadRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr)
{
	int		nRegData = 0;
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		break;
	}

	if (CHT_I2C_RPT_Read(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData))
	{
		if (nDataLength == 1)
			nRegData = btData[0];
		else if (nDataLength == 2)
		{
			nRegData = btData[0];
			nRegData <<= 8;
			nRegData += btData[1];
		}

		return nRegData;
	}
	else
		return -1;
}

int		CCheetahBdCnt::I2cWriteExRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData)
{
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;
	}

	return CHT_I2C_ExRPT_Write(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData);
}

int		CCheetahBdCnt::I2cReadExRpt(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr)
{
	int		nRegData = 0;
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		break;
	}

	if (CHT_I2C_ExRPT_Read(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData))
	{
		if (nDataLength == 1)
			nRegData = btData[0];
		else if (nDataLength == 2)
		{
			nRegData = btData[0];
			nRegData <<= 8;
			nRegData += btData[1];
		}

		return nRegData;
	}
	else
		return -1;
}

int	CCheetahBdCnt::I2cWriteMcu(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr, WORD wRegData)
{
	int		nAddrLength, nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;
	}

	return CHT_I2C_MCU_Write(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData);
}

int		CCheetahBdCnt::I2cReadMcu(int nI2cMode, WORD wRegSlvAddr, WORD wRegAddr)
{
	int		nRegData = 0;
	int		nAddrLength = 2, nDataLength = 1;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nAddrLength = 1;
		nDataLength = 1;
		break;

	case BIT8_BIT16:
		nAddrLength = 1;
		nDataLength = 2;
		break;

	case BIT16_BIT8:
		nAddrLength = 2;
		nDataLength = 1;
		break;

	case BIT16_BIT16:
		nAddrLength = 2;
		nDataLength = 2;
		break;
	}

	if (CHT_I2C_MCU_Read(gnDeviceIndex, wRegSlvAddr << 1, nAddrLength, wRegAddr, nDataLength, btData) == TRUE)
	{
		if (nDataLength == 1)
			nRegData = btData[0];
		else if (nDataLength == 2)
		{
			nRegData = btData[0];
			nRegData <<= 8;
			nRegData += btData[1];
		}

		return nRegData;
	}
	else
		return -1;
}

int		CCheetahBdCnt::I2cWriteOs(int nI2cMode, WORD wRegSlvAddr, WORD wRegData)
{
	int		nDataLength;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nDataLength = 1;
		btData[0] = LOBYTE(wRegData);
		break;

	case BIT8_BIT16:
		nDataLength = 2;
		btData[0] = HIBYTE(wRegData);
		btData[1] = LOBYTE(wRegData);
		break;
	}

	return CHT_I2C_OS_Write(gnDeviceIndex, wRegSlvAddr << 1, 0, 0, nDataLength, btData);
}

int		CCheetahBdCnt::I2cReadOs(int nI2cMode, WORD wRegSlvAddr)
{
	int		nRegData = 0;
	int		nDataLength = 1;
	BYTE	btData[2];

	switch (nI2cMode)
	{
	case BIT8_BIT8:
		nDataLength = 1;
		break;

	case BIT8_BIT16:
		nDataLength = 2;
		break;
	}

	if (CHT_I2C_OS_Read(gnDeviceIndex, wRegSlvAddr << 1, 0, 0, nDataLength, btData))
	{
		if (nDataLength == 1)
			nRegData = btData[0];
		else if (nDataLength == 2)
		{
			nRegData = btData[0];
			nRegData <<= 8;
			nRegData += btData[1];
		}

		return nRegData;
	}
	else
		return -1;
}



BOOL	CCheetahBdCnt::SeqRxBdConnect()
{
	BOOL bRetVal = TRUE;
	int nConnectBdCnt, iResult;
	WORD wV0, wV1, wV2, wV3;
	DWORD wRx_version, wTx_Version;

	// Cheetah Board Connect
	nConnectBdCnt = CHT_OpenDevice();
	if (nConnectBdCnt > 0)
	{
		ListOut("Set-up Rx-B'd Count : %d", nConnectBdCnt);

		if (CHT_LVDS_Init(gnDeviceIndex))
		{
			ListOut("Rx-B'd[%d] Connect Pass", gnDeviceIndex);

			CHT_Logic_GetDllVersion(&wV0, &wV1, &wV2, &wV3);
			ListOut("PCIe Dll Ver:%04d.%02d.%02d.%02d", wV0, wV1, wV2, wV3);
			CHT_Power_GetDllVersion(&wV0, &wV1, &wV2, &wV3);
			ListOut("Power Dll Ver:%04d.%02d.%02d.%02d", wV0, wV1, wV2, wV3);

			iResult = CHT_FW_GetDate(gnDeviceIndex, &wRx_version, &wTx_Version);
			if (iResult == TRUE)
			{
				m_bTxBdConnect = TRUE;
				m_bRxBdConnect = TRUE;

				ListOut("Rx LogicDate : %X.%X.%X.%X", ((wRx_version & 0x0F000000) >> 24) + 0x20, (wRx_version & 0xFF0000) >> 16, (wRx_version & 0xFF00) >> 8, (wRx_version & 0xFF));
				ListOut("Tx LogicDate : %X.%X.%X.%X", ((wTx_Version & 0x0F000000) >> 24) + 0x20, (wTx_Version & 0xFF0000) >> 16, (wTx_Version & 0xFF00) >> 8, (wTx_Version & 0xFF));

				if (((wTx_Version & 0xF0000000) >> 28) == 0x01)
					ListOut("Tx : LPDP FW");
				else if (((wTx_Version & 0xF0000000) >> 28) == 0x03)
					ListOut("Tx : ACI FW");
				else {
					ListOut("Tx : Unknown");
					bRetVal = FALSE;
				}

				if (((wRx_version & 0xF0000000) >> 28) == 0x02)
					ListOut("Rx : LPDP/ACI FW");
				else {
					ListOut("Rx : Unknown");
					bRetVal = FALSE;
				}
			}
			else if (iResult == FALSE)
			{
				bRetVal = FALSE;
				m_bTxBdConnect = FALSE;
				m_bRxBdConnect = TRUE;
				ListOut("Rx LogicDate : %X.%X.%X.%X", ((wRx_version & 0x0F000000) >> 24) + 0x20, (wRx_version & 0xFF0000) >> 16, (wRx_version & 0xFF00) >> 8, (wRx_version & 0xFF));
				ListOut("Tx LogicDate : Disconnected..");

				if (((wRx_version & 0xF0000000) >> 28) == 0x02)
					ListOut("Rx : LPDP/ACI FW");
				else
					ListOut("Rx : Unknown");
			}
		}
		else
		{
			ListOut("Rx-B'd[%d] Connect Fail", gnDeviceIndex);
			m_bRxBdConnect = FALSE;
			bRetVal = FALSE;
		}
	}
	else
	{
		ListOut("Set-up Rx-B'd Count : None");
		m_bRxBdConnect = FALSE;
		bRetVal = FALSE;
	}

	return bRetVal;
}

// Cheetah Board Control Sequence
int		CCheetahBdCnt::SeqPowerOnOff(BOOL bOn)
{
	int i;
	float fVoltageApply;

	ListOut(" - SeqPowerOnOff");

	for (i = 0; i <= MAX_PWR_CHANNEL; i++)
	{
		if (bOn && m_bVoltageSet[i])
			fVoltageApply = m_fVoltageVal[i];
		else
			fVoltageApply = 0.0f;

		if (i == MAX_PWR_CHANNEL)
		{
			if (!CHT_IOlevel_Set(gnDeviceIndex, fVoltageApply))
			{
				ListOut("Fail : I/O Power Apply");
				return -1;
			}
		}
		else
		{
			if (!CHT_Program_PowerSetM(gnDeviceIndex, i, fVoltageApply))
			{
				ListOut("Fail : Channel[%d] Power Apply", i + 1);
				return -2;
			}
		}
	}

	return TRUE;
}

int		CCheetahBdCnt::SeqMCLKSet(float fMCLK, BOOL bPGMOSC)
{
	int bResult = TRUE;

	ListOut(" - SeqMCLKSet");

	if (fMCLK > 0)
	{
		if (bPGMOSC)
			bResult &= CHT_CLK_Set(gnDeviceIndex, fMCLK);

		bResult &= CHT_CLK_Select(gnDeviceIndex, bPGMOSC);
	}
	else
		bResult &= CHT_CLK_Set(gnDeviceIndex, 0.0f);

	return bResult;
}

int		CCheetahBdCnt::SeqDpInitializeSet()
{
	int		nResult = TRUE;
	int		iPreCoding = 0;

	ListOut(" - SeqDpInitializeSet");

	iPreCoding = ((gClsCheetahBdCnt.m_bPreCoding * 0x0F) << 4) | gClsCheetahBdCnt.m_bFEC;
	if (TRUE != CHT_DP_Init(gnDeviceIndex, m_fDpSpeed, m_nDataFormat, m_wLaneFormat, iPreCoding))
	{
		ListOut("DP Init Fail : %f / %d / %04X / %02X", m_fDpSpeed, m_nDataFormat, m_wLaneFormat, iPreCoding);
		return -1;
	}
	else
		ListOut("DP Init : %f / %d / %04X / %02X", m_fDpSpeed, m_nDataFormat, m_wLaneFormat, iPreCoding);

	//	if (m_nInitMode)
	if (m_bHwTrigModeON == TRUE)
	{
		nResult = CHT_LVDS_SetResolution(gnDeviceIndex, m_nSizeX, m_nSizeY + m_nOffsetTop + m_nOffsetBtm);
		ListOut("Set X : %d / %d(%d)", m_nSizeX, m_nSizeY + m_nOffsetTop + m_nOffsetBtm, nResult);
	}
	else
	{
		nResult = CHT_LVDS_SetResolution(gnDeviceIndex, 0, 0);
		ListOut("Normal Init Mode");
	}

	return nResult;
}

int		CCheetahBdCnt::SeqEnbResetSet()
{
	BOOL	bResult = TRUE;

	ListOut(" - SeqEnbResetSet");


	bResult &= CHT_SEN_EnablePin(gnDeviceIndex, m_bENB ? TRUE : FALSE);
	//pSleep(3);

	if (!bResult)
	{
		ListOut("Fail : ENB Control");
		return -1;
	}

	bResult &= CHT_SEN_ResetPin(gnDeviceIndex, m_bReset ? TRUE : FALSE);
	//pSleep(3);

	if (!bResult)
	{
		ListOut("Fail : Reset Control");
		return -2;
	}

	return bResult;
}

int	CCheetahBdCnt::SeqI2CSpeedSet()
{
	BOOL bResult = TRUE;

	bResult &= CHT_I2C_SYS_Reset(gnDeviceIndex);
	if (!bResult)
	{
		ListOut("Fail : SYS I2C Reset");
		return -1;
	}
	bResult &= CHT_I2C_SYS_Set_Clock(gnDeviceIndex, m_nI2cSpeed);
	if (!bResult)
	{
		ListOut("Fail : SYS I2C SetClock");
		return -2;
	}

	return bResult;
}


int	CCheetahBdCnt::SeqRegisterSetBatch(LPSTR strRegSection, BOOL bIsHVSHeader, int nAgingNo) 
{
	int nSensorType = (nAgingNo == 0) ? gnCurrentSensorNo : gnAgingSensorNo[nAgingNo - 1];
	char strFilePath[2048];
	wsprintf(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, bIsHVSHeader ? "HVS_Header" : gSensorName.Sensor_Unit[nSensorType].szSensorName);

	FILE* pf = nullptr;
	fopen_s(&pf, strFilePath, "r+");
	if (pf == nullptr)	return 0;
	fseek(pf, 0, SEEK_END);
	auto fileLength = ftell(pf);
	rewind(pf);
	std::shared_ptr<char> buf(new char[fileLength + 16], std::default_delete<char[]>());
	fread(buf.get(), fileLength, 1, pf);
	fclose(pf);

	int bFull = strcmp(strRegSection, "[SENSOR_ORIGINAL]");

	auto reg = ReadRegisterSetFile(buf.get(), bFull ? strRegSection : "", GetSlaveAddr(), GetI2cMode(), m_enbBatchMode == 2 ? TRUE : FALSE);
	DWORD readDataSize = 0;
	for (auto& e : reg) {
		if (e.nMode == RSC_I2C_ReadToLog) {
			readDataSize += e.d.iicRead.dataLength;
		}
	}
	std::shared_ptr<BYTE> readDataBuf(new BYTE[readDataSize], std::default_delete<BYTE[]>());

	auto startTime = GetTimeStart();
	int nRunError = 0;

	regCommandSetPack pkg;
	pkg.pCommandList = reg.data();
	pkg.count = reg.size();
	auto ret = CHT_Batch_ExecutePtr(gnDeviceIndex, 0, pkg, readDataSize, readDataBuf.get(), &nRunError);

	auto finishTime = GetTimeFinish(startTime);
	ListOut("%d = RegisterSet(%d) - %.3fms, %d-count -- batch", ret, nRunError, finishTime, reg.size());
	return ret;
}

int CCheetahBdCnt::SeqRegisterSetBatch_Preloading_Depth(int nAgingNo) 
{
	int nSensorType = (nAgingNo == 0) ? gnCurrentSensorNo : gnAgingSensorNo[nAgingNo - 1];
	char strFilePath[2048];
	wsprintf(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, gSensorName.Sensor_Unit[nSensorType].szSensorName);
	FILE* pf = nullptr;
	fopen_s(&pf, strFilePath, "r+");
	if (pf == nullptr)	return 0;
	fseek(pf, 0, SEEK_END);
	auto fileLength = ftell(pf);
	rewind(pf);
	std::shared_ptr<char> buf(new char[fileLength + 16], std::default_delete<char[]>());
	fread(buf.get(), fileLength, 1, pf);
	fclose(pf);
	ReadIni(nAgingNo);

	auto AppNames = GetAppNameList(buf.get());
	std::vector<std::vector<regCommandSet>> vvCommandList;
	m_mDepthRegisterIndex.clear();
	int i = 0;
	for (auto& app : AppNames) 
	{
		auto& reg = ReadRegisterSetFile(buf.get(), app.c_str(), m_wSlaveAddr, m_nI2cMode, TRUE);
		vvCommandList.push_back(reg);
		m_mDepthRegisterIndex[app] = i++;
		//ListOut("PRELOADING:%s - %d", app.c_str(), reg.size());
	}
	if (vvCommandList.empty())	return 0;
	auto startTime = GetTimeStart();
#if 1
	auto ret = CHT_Batch_Preload(gnDeviceIndex, 0, vvCommandList);
#else
	std::shared_ptr<regCommandSetPack[]> lists(new regCommandSetPack[vvCommandList.size()], std::default_delete<regCommandSetPack[]>());
	auto plists = lists.get();
	i = 0;

	for (auto& e : vvCommandList)
	{
		auto pNewCommandList = new regCommandSet[e.size()];
		std::memcpy(pNewCommandList, e.data(), e.size() * sizeof(regCommandSet));

		plists[i].pCommandList = pNewCommandList;
		plists[i].count = e.size();
		++i;
	}

	auto ret = CHT_Batch_PreloadPtr(gnDeviceIndex, 0, plists, vvCommandList.size());
	for (int i = 0; i < vvCommandList.size(); ++i)
	{
		if (plists[i].pCommandList != nullptr)
		{
			delete[] plists[i].pCommandList;
			plists[i].pCommandList = nullptr;
		}
	}
#endif 
	ListOut("%s %.3fms", __FUNCTION__, GetTimeFinish(startTime));

	return ret;
}

int	CCheetahBdCnt::SeqRegisterSetBatch_Preloaded(int nAging) 
{
	int nRunError = 0;
	int nSensorSetIndex = (nAging == 0) ? gnCurrentSensorNo : gnAgingSensorNo[nAging - 1];

	auto startTime = GetTimeStart();
	auto ret = CHT_Batch_ExecutionIndex(gnDeviceIndex, nSensorSetIndex, &nRunError);
	auto finishTime = GetTimeFinish(startTime);
	ListOut("%d = RegisterSet(%d) - %.3fms -- preload", ret, nRunError, finishTime);
	return ret;
}

int	CCheetahBdCnt::SeqRegisterSet(LPSTR strRegSection, BOOL bIsHVSHeader, int nAgingNo, char* pGetCmbHeaderTxt)
{
	auto starttime = GetTimeStart();
	FILE* fp;
	int		i, nSensorType, nTemp, nI2cReadChk = 0;
	char	strFilePath[MAX_PATH * 10] = { 0 };
	char	strIniFile[MAX_PATH * 10] = { 0 };
	char	strRegCommand[3072] = { 0 };
	char	strRegSectionCmp[SINGLE_COMMAND * 10] = { 0 };
	char	strTempCmd[SINGLE_COMMAND * 10] = { 0 };
	char	strTempData[SINGLE_COMMAND * 10] = { 0 };
	uint32_t	wRegAddr = 0, wRegData = 0;
	BOOL	bCmdWriteStart = FALSE;
	BOOL	bRdCheck = FALSE;
	uint32_t	wEqSlave = 0x18;
	DWORD	dwTmp = 0, dwTmp2 = 0, dwTmp3 = 0;
	BYTE	byEqSet[MAX_DP_LANE * 2] = { 0x03, 0x01, 0x04, 0x16, 0x80, 0x80, 0xC0, 0x40 };
	BYTE	byEqAddr[MAX_DP_LANE * 2] = { 0xff, 0xfc, 0x00, 0x04, 0x03, 0x03, 0x06, 0x0D };

	int nPldoSet = 0;
	if (0 == strcmp(strRegSection, "[PLDO_PWR_ON]") || 0 == strcmp(strRegSection, "[PLDO_PWR_OFF]"))
		nPldoSet = 1;
	else if (0 == strcmp(strRegSection, "[PLDO_PWR_ON_EX]") || 0 == strcmp(strRegSection, "[PLDO_PWR_OFF_EX]"))
		nPldoSet = 2;

	if (nAgingNo == 0)	
		nSensorType = gnCurrentSensorNo;
	else				
		nSensorType = gnAgingSensorNo[nAgingNo - 1];

	if (bIsHVSHeader)
	{
		if(pGetCmbHeaderTxt == nullptr)
			strcpy_s(strIniFile, "HVS_Header");
		else if(_stricmp(pGetCmbHeaderTxt, "None") == 0)
			strcpy_s(strIniFile, "HVS_Header");
		else
			strcpy_s(strIniFile, pGetCmbHeaderTxt);
	}
	else
		strcpy_s(strIniFile, gSensorName.Sensor_Unit[nSensorType].szSensorName);

	sprintf_s(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strIniFile);

	if (fopen_s(&fp, strFilePath, "r"))
	{
		ListOut("Fail : No ini.File in Folder");
		return -1;
	}

	memset(strRegCommand, 0, sizeof(strRegCommand));
	while (fgets(strRegCommand, 3072, fp))
	{
		memset(strRegSectionCmp, 0, sizeof(strRegSectionCmp));

//		if(bCmdWriteStart != TRUE)
		sscanf_s(strRegCommand, "%[^\n]", strRegSectionCmp, sizeof(strRegSectionCmp));
//		else
//			sscanf_s(strRegCommand, "%s", strRegSectionCmp, sizeof(strRegSectionCmp));

		if (0 == strcmp(strRegSection, strRegSectionCmp))
		{
			if (bCmdWriteStart == FALSE)
			{
				ListOut(" - SeqRegisterSet : %s", strRegSectionCmp);
				bCmdWriteStart = TRUE;
			}
		}
		else if (bCmdWriteStart && 0 == strcmp("[END]", strRegSectionCmp))
		{
			// End Register Set
			ListOut(" - SeqRegisterSet : [END] of %s %.3fms", strRegSection, GetTimeFinish(starttime));
			fclose(fp);
			bCmdWriteStart = FALSE;
			break;
		}
		else if (0 == strcmp(strRegSection, "[SENSOR_ORIGINAL]"))
		{
			if (bCmdWriteStart == FALSE)
			{
				ListOut(" - SeqRegisterSet : %s", strRegSectionCmp);
				bCmdWriteStart = TRUE;
			}
		}

		if (bCmdWriteStart)
		{
			for (i = 0; i < 4; i++)
				strRegCommand[i] = toupper(strRegCommand[i]);	// Make Upper Spelling

			// Set Slave Address
			if (strRegCommand[0] == 'S' && strRegCommand[1] == 'L' && strRegCommand[2] == 'A' && strRegCommand[3] == 'V')
			{
				sscanf_s(strRegCommand, "%s%x", strTempCmd, sizeof(strTempCmd), &wRegAddr);
				SetSlaveAddr(wRegAddr);
			}

			// Set I2C Mode
			if (strRegCommand[0] == 'I' && strRegCommand[1] == '2' && strRegCommand[2] == 'C' && strRegCommand[3] == 'M')
			{
				sscanf_s(strRegCommand, "%s%d", strTempCmd, sizeof(strTempCmd), &nTemp);
				SetI2cMode(nTemp);
			}

			// SLEEP
			if (strRegCommand[0] == 'S' && strRegCommand[1] == 'L' && strRegCommand[2] == 'E' && strRegCommand[3] == 'E')
			{
				sscanf_s(strRegCommand, "%s%d", strTempCmd, sizeof(strTempCmd), &nTemp);
				pSleep(nTemp);
			}

			// Command Write to Sensor by I2C Write Function
			if (strRegCommand[0] == '0' && strRegCommand[1] == 'X')
			{
				sscanf_s(strRegCommand, "%x%x", &wRegAddr, &wRegData);

				if (nPldoSet == 2) {
					if (!I2cWriteExRpt(m_nI2cMode, m_wSlaveAddr, wRegAddr, wRegData))
					{
						fclose(fp);
						ListOut("Fail : EX_I2C Write(0x%04X // 0x%04X)", wRegAddr, wRegData);
						return -2;
					}
				}
				else {
					if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, wRegAddr, wRegData))
					{
						fclose(fp);
						ListOut("Fail : I2C Write(0x%04X // 0x%04X)", wRegAddr, wRegData);
						return -2;
					}
				}

				if (m_bREG_CRC32_OnOff)
				{
					if ((m_nI2cMode == BIT16_BIT8) || (m_nI2cMode == BIT16_BIT16))
					{
						m_wCRC32_Buf[m_nCRC32_Cnt++] = (wRegAddr >> 8) & 0xff;
						m_wCRC32_Buf[m_nCRC32_Cnt++] = wRegAddr & 0xff;
					}
					else
					{
						m_wCRC32_Buf[m_nCRC32_Cnt++] = wRegAddr & 0xff;
					}

					if ((m_nI2cMode == BIT8_BIT16) || (m_nI2cMode == BIT16_BIT16))
					{
						m_wCRC32_Buf[m_nCRC32_Cnt++] = (wRegData >> 8) & 0xff;
						m_wCRC32_Buf[m_nCRC32_Cnt++] = wRegData & 0xff;
					}
					else
					{
						m_wCRC32_Buf[m_nCRC32_Cnt++] = wRegData & 0xff;
					}
				}
			}

			// Data Read from Sensor by I2C Read Function
			if (strRegCommand[0] == 'R' && strRegCommand[1] == 'D' && strRegCommand[2] == 'C' && strRegCommand[3] == 'H')
			{
				sscanf_s(strRegCommand, "%s%s%d%d", strTempCmd, sizeof(strTempCmd), strTempData, sizeof(strTempData), &nTemp, dwTmp);
				sscanf_s(strTempData, "%x=%x", &wRegAddr, &wRegData);
				ListOut("Check Addr:%x", wRegAddr);

				bRdCheck = FALSE;
				for (i = 0; i < nTemp; i++)
				{
					nI2cReadChk = I2cRead(m_nI2cMode, m_wSlaveAddr, wRegAddr);
					if ((WORD)nI2cReadChk == wRegData) {
						ListOut("Check done:%x", wRegData);
						bRdCheck = TRUE;
						break;
					}
					else if (nI2cReadChk == -1)
					{
						ListOut("I2C Fail : %x", wRegAddr);
						//						bRdCheck = FALSE;
						//						break;
					}
					pSleep(max(dwTmp, 1));
				}

				if (!bRdCheck)
				{
					ListOut("RD Check Fail : %02X/%02X", nI2cReadChk, wRegData);
					fclose(fp);
					return -3;
				}
			}

			// Command Write to Repeater by I2C Write Function
			if (strRegCommand[0] == 'I' && strRegCommand[1] == 'N' && strRegCommand[2] == 'D' && strRegCommand[3] == 'P')
			{
				sscanf_s(strRegCommand, "%s%x%x%x", strTempCmd, sizeof(strTempCmd), &dwTmp, &dwTmp2, &dwTmp3);
				byEqSet[3] = dwTmp & 0xff;	//0x16
				byEqSet[4] = dwTmp2 & 0xff;	//0xC2
				byEqSet[5] = dwTmp3 & 0xff;	//0xD2

				//PCI_I2C_RPT_Write
				//wEqSlave : 0x18
				//byEqAddr : 0xff, 0xfc, 0x00, 0x04, 0x03, 0x03, 0x06, 0x0D
				//byEqSet : 0x03, 0x01, 0x04, 0x16, 0xC2, 0xD2, 0xC0, 0x40
				for (i = 0; i < MAX_DP_LANE * 2; i++)
				{
					if (!I2cWriteRpt(0, wEqSlave, byEqAddr[i], byEqSet[i]))
					{
						fclose(fp);
						ListOut("Fail : I2C RPT Write");
						return -4;
					}
				}
			}

			if (strRegCommand[0] == 'E' && strRegCommand[1] == 'X' && strRegCommand[2] == 'D' && strRegCommand[3] == 'P')
			{
				sscanf_s(strRegCommand, "%s%x%x%x", strTempCmd, sizeof(strTempCmd), &dwTmp, &dwTmp2, &dwTmp3);
				byEqSet[3] = dwTmp & 0xff;
				byEqSet[4] = dwTmp2 & 0xff;
				byEqSet[5] = dwTmp3 & 0xff;

				//PCI_I2C_OS_Write
				//wEqSlave : 0x18
				//byEqAddr : 0xff, 0xfc, 0x00, 0x04, 0x03, 0x03, 0x06, 0x0D
				//byEqSet : 0x03, 0x01, 0x04, 0x17, 0xC2, 0xD2, 0xC0, 0x40
				for (i = 0; i < MAX_DP_LANE * 2; i++)
				{
					if (!I2cWriteExRpt(0, wEqSlave, byEqAddr[i], byEqSet[i]))
					{
						fclose(fp);
						ListOut("Fail : I2C Ext RPT Write");
						return -4;
					}
				}
			}

			if (strRegCommand[0] == 'M' && strRegCommand[1] == 'I' && strRegCommand[2] == 'D' && strRegCommand[3] == 'P')
			{
				sscanf_s(strRegCommand, "%s%x%x%x", strTempCmd, sizeof(strTempCmd), &dwTmp, &dwTmp2, &dwTmp3);
				byEqSet[3] = dwTmp & 0xff;
				byEqSet[4] = dwTmp2 & 0xff;
				byEqSet[5] = dwTmp3 & 0xff;

				//PCI_I2C_OS_Write
				//wEqSlave : 0x18
				//byEqAddr : 0xff, 0xfc, 0x00, 0x04, 0x03, 0x03, 0x06, 0x0D
				//byEqSet : 0x03, 0x01, 0x04, 0x17, 0xC2, 0xD2, 0xC0, 0x40
				for (i = 0; i < MAX_DP_LANE * 2; i++)
				{
					if (!I2cWriteMcu(0, wEqSlave, byEqAddr[i], byEqSet[i]))
					{
						fclose(fp);
						ListOut("Fail : I2C MCU Write");
						return -4;
					}
				}
			}

			// SEN_POWER
			if (strRegCommand[0] == 'E' && strRegCommand[1] == 'X' && strRegCommand[2] == 'T' && strRegCommand[3] == '_' && strRegCommand[4] == '5' && strRegCommand[5] == 'V')
			{
				BOOL bRetVal = TRUE;
				sscanf_s(strRegCommand, "%s%x", strTempCmd, sizeof(strTempCmd), &dwTmp);
				bRetVal = CHT_SEN_ExtPower(gnDeviceIndex, dwTmp == 1 ? TRUE : FALSE);
				ListOut("%s : SEN_Power [%s]", bRetVal == TRUE ? "PASS" : "Fail", dwTmp == 1 ? "ON" : "OFF");
			}

			// RESET
			if (strRegCommand[0] == 'R' && strRegCommand[1] == 'E' && strRegCommand[2] == 'S' && strRegCommand[3] == 'E' && strRegCommand[4] == 'T')
			{
				BOOL bRetVal = TRUE;
				sscanf_s(strRegCommand, "%s%x", strTempCmd, sizeof(strTempCmd), &dwTmp);
				bRetVal = CHT_SEN_ResetPin(gnDeviceIndex, dwTmp == 1 ? TRUE : FALSE);
				ListOut("%s : RESET [%s]", bRetVal == TRUE ? "PASS" : "Fail", dwTmp == 1 ? "ON" : "OFF");
			}

			// ENB
			if (strRegCommand[0] == 'E' && strRegCommand[1] == 'N' && strRegCommand[2] == 'B')
			{
				BOOL bRetVal = TRUE;
				sscanf_s(strRegCommand, "%s%x", strTempCmd, sizeof(strTempCmd), &dwTmp);
				bRetVal = CHT_SEN_EnablePin(gnDeviceIndex, dwTmp == 1 ? TRUE : FALSE);
				ListOut("%s : ENB [%s]", bRetVal == TRUE ? "PASS" : "Fail", dwTmp == 1 ? "ON" : "OFF");
			}

			// GPIO
			if (strRegCommand[0] == 'G' && strRegCommand[1] == 'P' && strRegCommand[2] == 'I' && strRegCommand[3] == 'O')
			{
				int	GPIO_index, GPIO_value;

				sscanf_s(strRegCommand, "%s%d", strTempCmd, sizeof(strTempCmd), &GPIO_value);
				sscanf_s(&strRegCommand[4], "%d", &GPIO_index);

				if (GPIO_index < 0 || GPIO_index > 3) {  //OHSK_M
					ListOut("GPIO must be 0 ~ 3, [%d]", GPIO_index);
				}
				else {
					if (GPIO_value == 0)	CHT_GPIOWrite(gnDeviceIndex, GPIO_index, FALSE);		//0: Low
					else					CHT_GPIOWrite(gnDeviceIndex, GPIO_index, TRUE);		//1: High
					ListOut("GPIO%d - %d", GPIO_index, GPIO_value);
				}
			}

			// GPIO_OS
			if (strRegCommand[0] == 'O' && strRegCommand[1] == 'S' && strRegCommand[2] == 'G' && strRegCommand[3] == 'P' && strRegCommand[4] == 'I' && strRegCommand[5] == 'O')
			{
				int	GPIO_index, GPIO_value;

				sscanf_s(strRegCommand, "%s%d", strTempCmd, sizeof(strTempCmd), &GPIO_value);
				sscanf_s(&strRegCommand[6], "%d", &GPIO_index);

				if (GPIO_index < 0 || GPIO_index > 3) {  //OHSK_M
					ListOut("GPIO_OS must be 0 ~ 3, [%d]", GPIO_index);
				}
				else {
					if (GPIO_value == 0)	CHT_GPIOWrite_OS(gnDeviceIndex, GPIO_index, FALSE);		//0: Low
					else					CHT_GPIOWrite_OS(gnDeviceIndex, GPIO_index, TRUE);		//1: High
					ListOut("GPIO_OS%d - %d", GPIO_index, GPIO_value);
				}
			}

			// ENB
			if (strRegCommand[0] == 'M' && strRegCommand[1] == 'C' && strRegCommand[2] == 'L' && strRegCommand[3] == 'K')
			{
				BOOL bRetVal = TRUE;
				float fTmp = 0;
				sscanf_s(strRegCommand, "%s%f", strTempCmd, sizeof(strTempCmd), &fTmp);
				bRetVal = SeqMCLKSet(fTmp);
				ListOut("%s : MCLK [%dMHz]", bRetVal == TRUE ? "PASS" : "Fail", dwTmp);
			}

			memset(strRegCommand, 0, sizeof(strRegCommand));
		}
	}

	fclose(fp);

	if (m_bREG_CRC32_OnOff)
	{
		DWORD ulCRC32 = CHT_CalcCRC32(m_nCRC32_Cnt, m_wCRC32_Buf);
		m_bREG_CRC32_OnOff = FALSE;
		m_nCRC32_Cnt = 0;

		if (m_nCRC32_Value == ulCRC32)
			ListOut("CRC32 [0x%08lX] OK", ulCRC32);
		else {
			ListOut("CRC32 [0x%08lX] : [0x%08lX] Fail", m_nCRC32_Value, ulCRC32);
			return -4;
		}
	}
	return TRUE;
}

int		CCheetahBdCnt::SeqCheckLinkTraining()
{
	int nResult = 0;
	DWORD dwResX = 0, dwResY = 0;

	ListOut(" - SeqLinkDone");
	nResult = CHT_DP_LinkDone(gnDeviceIndex, m_wLaneSelect);
	if (nResult != TRUE)
	{
		ListOut("Fail : LinkDone Fail(%d)", nResult);
		return -1;
	}

	if (m_bHwTrigModeON != TRUE) {
		ListOut(" - SeqGetResolution");
		ListOut("INI [%d : %d]", m_nSizeX, m_nSizeY);
		ListOut("OffsetTop [%d], OffsetBtm [%d]", m_nOffsetTop, m_nOffsetBtm);
		nResult = CHT_LVDS_GetResolution(gnDeviceIndex, &dwResX, &dwResY);
		ListOut("Sensor [%d : %d]", (int)dwResX, (int)dwResY);

		if (nResult != TRUE || dwResX != (DWORD)m_nSizeX || dwResY != (DWORD)(m_nSizeY + m_nOffsetTop + m_nOffsetBtm))
		{
			ListOut("Fail : 1st Resolution Mismatch, %d*%d", dwResX, dwResY);

			nResult = CHT_LVDS_GetResolution(gnDeviceIndex, &dwResX, &dwResY);
			ListOut("Sensor [%d : %d]", (int)dwResX, (int)dwResY);
			if (nResult != TRUE || dwResX != (DWORD)m_nSizeX || dwResY != (DWORD)(m_nSizeY + m_nOffsetTop + m_nOffsetBtm))
			{
				ListOut("Fail : 2nd Resolution Mismatch, %d*%d", dwResX, dwResY);

				nResult = CHT_LVDS_GetResolution(gnDeviceIndex, &dwResX, &dwResY);
				ListOut("Sensor [%d : %d]", (int)dwResX, (int)dwResY);
				if (nResult != TRUE || dwResX != (DWORD)m_nSizeX || dwResY != (DWORD)(m_nSizeY + m_nOffsetTop + m_nOffsetBtm))
				{
					ListOut("Fail : 3rd Resolution Mismatch, %d*%d", dwResX, dwResY);
					return -2;
				}
			}
		}
	}
	return TRUE;
}

int		CCheetahBdCnt::SeqOisGetData(int nOisType, BYTE* pByWriteBuf, BYTE* pByDataBuf, BYTE* pByDataBuf2)
{
	char strGetHeaderTxt[MAX_PATH] = { 0 };
	BOOL bResult = TRUE;

	// OIS Initialize Sequence Status Check
	bResult &= CHT_OIS_SetClock(gnDeviceIndex, m_nOisSpeed);
	bResult &= CHT_OIS_SetDelay(gnDeviceIndex, m_nOisWriteDelay, m_nOisReadDelay);
	bResult &= CHT_OIS_SetStepDelay(gnDeviceIndex, m_nOisStepDelay);
	if (!bResult)
		return -2;

	// OIS Initialize I2C Commands
	gClsAtResult.CopySelectedComboText(ghMainDlg, IDC_CMB_MAIN_MULTI_SENSOR_SET, strGetHeaderTxt);
	SeqRegisterSet("[OIS_INIT]", TRUE, 0, strGetHeaderTxt);

	// OIS Read Data
	if (nOisType == 0)
		bResult = CHT_OIS_GetData(gnDeviceIndex, m_wOisSlvAddr << 1, m_nOisWriteByteCnt, pByWriteBuf,
			m_nOisDataReadCnt, m_nOisReadByteCnt, pByDataBuf);
	else if (nOisType == 1)
		bResult = CHT_OIS_GetData_Ex(gnDeviceIndex, m_wOisSlvAddr << 1, m_nOisWriteByteCnt, pByWriteBuf,
			m_nOisDataReadCnt, m_nOisReadByteCnt, pByDataBuf, m_nOisDataStepCnt);
	else
		bResult = CHT_OIS_GetData_Ex2(gnDeviceIndex, m_wOisSlvAddr << 1, m_nOisWriteByteCnt, pByWriteBuf,
			m_nOisDataReadCnt, m_nOisReadByteCnt, pByDataBuf, m_wOisSlvAddr2 << 1, m_nOisReadByteCnt2, pByDataBuf2, m_nOisDataStepCnt);

	if (bResult == TRUE)
		return TRUE;
	else
	{
		ListOut("OIS GetData Fail(%d)", bResult);
		return -3;
	}
}

int		CCheetahBdCnt::SeqSensorOn(int nAging, char* pGetCmbHeaderTxt)
{
	int nResult = TRUE;
	int nErrorMask = 0x00;
	int nInitSeqCnt = 0;
	DWORD dwConfig_Reg = 0x00;

	ListOut("[SensorOn Seq]");

	nErrorMask = gClsCheetahBdCnt.GetTPS1ErrorMaskOFF();
	dwConfig_Reg = (nErrorMask << 16);
	CHT_CONFIG_REG(gnDeviceIndex, dwConfig_Reg);
	ListOut("TPS1_Error_Mask : %s", nErrorMask == 0 ? "OFF" : "ON");

	if (m_bExt5VSet == TRUE)
	{
		nResult &= CHT_SEN_ExtPower(gnDeviceIndex, TRUE);
		pSleep(100);
	}

	nResult = SeqPowerOnOff(TRUE);
	if (nResult != TRUE)
	{
		ListOut("Fail : Power Set");
		return -2;
	}

	nResult = SeqDpInitializeSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : DP Initialize");
		return -1;
	}

	if (m_nPLDO_OnOff != FALSE)
	{
		int nResult = TRUE;

		if(m_nPLDO_OnOff == 1)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, nAging, pGetCmbHeaderTxt);
		else if(m_nPLDO_OnOff == 2)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON_EX]", TRUE, nAging, pGetCmbHeaderTxt);

		if (nResult != TRUE)
		{
			ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
			return FALSE;
		}
	}

	nResult = SeqMCLKSet(m_fMCLKVal);
	if (nResult != TRUE)
	{
		ListOut("Fail : MCLK Set");
		return -3;
	}

	nResult = SeqEnbResetSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : ENB/Reset Set");
		return -4;
	}

	nResult = SeqI2CSpeedSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : I2C Set");
		return -9;
	}

	// ON(Toronto Sensor) NVM Read Sequence
	if (m_bNVM_OnOff)
		gClsCheetahBdCnt.SeqReadNVM_ON();

	nResult = SeqRegisterSet("[INTERNAL_DP]", TRUE, nAging, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [INTERNAL_DP]");
		return -5;
	}

	nResult = SeqRegisterSet("[EXTERNAL_DP]", TRUE, nAging, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [EXTERNAL_DP]");
		return -5;
	}

	// Register Set
	if (m_enbBatchMode == 1 || m_enbBatchMode == 2) 
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0) {
			nResult = SeqRegisterSetBatch("[SENSOR_ORIGINAL]", FALSE, nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch [Sensor Command]");
				return -5;
			}
		}
		else {
			for (UINT i = 0; i < nInitSeqCnt; i++) {
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSetBatch(strAppName, FALSE, nAging);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSetBatch - %s", strAppName);
					return -5;
				}
			}
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_INDEX) 
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0) 
		{
			nResult = SeqRegisterSetBatch_Preloaded(nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch_Preloaded [Sensor Command]");
				return -5;
			}
		}
		else 
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be 0 when applying Batch Index Function");
			return -5;
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_NAME)
	{
		int nRunError = 0;
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt > 0)
		{
			for (UINT i = 0; i < nInitSeqCnt; i++)
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);

				if (strcmp(strAppName, "") == 0) 
					continue;

				nResult = CHT_Batch_ExecutionName(gnDeviceIndex, strAppName, &nRunError);
				if (nResult != TRUE)
				{
					ListOut("Fail : SeqRegisterSetBatch_Preloaded - %s", strAppName);
					return -5;
				}
			}
		}
		else
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be bigger than 0 when applying Batch Name Function");
			return -5;
		}
	}
	else	// I2CSET_LEGACY
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0) 
		{
			nResult = SeqRegisterSet("[SENSOR_ORIGINAL]", FALSE, nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSet [Sensor Command]");
				return -5;
			}
		}
		else 
		{
			for (UINT i = 0; i < nInitSeqCnt; i++) 
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSet(strAppName, FALSE, nAging);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSet - %s", strAppName);
					return -5;
				}
			}
		}
	}

	nResult = SeqRegisterSet("[STREAM_ON]", TRUE, nAging, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [STREAM_ON]");
		return -5;
	}

	if (GetImgTimeout() != 0)
	{
		CHT_Set_ImgTimeout(gnDeviceIndex, GetImgTimeout());
		ListOut("IMG Timeout : %d[ms]", GetImgTimeout());
	}

	nResult = SeqCheckLinkTraining();
	if (nResult == -1)
	{
		ListOut("Fail : LinkTraining");
		return -6;
	}
	else if (nResult == -2)
	{
		ListOut("Fail : Resolution");
		return -7;
	}
	auto timeStart = GetTimeStart();
	nResult = CHT_LVDS_Start(gnDeviceIndex);
	if (nResult != TRUE)
	{
		ListOut("Fail : LVDS_Start");
		return -8;
	}
	ListOut("LVDS_Start, %.3fms", GetTimeFinish(timeStart));
	return TRUE;
}

int		CCheetahBdCnt::SeqSensorOn_ChangeMode(int nAging, char* pGetCmbHeaderTxt)
{
	int nInitSeqCnt = 0;
	int nResult = TRUE;

	ListOut("[Change Mode]");

	nResult = CHT_LVDS_Stop(gnDeviceIndex);
	ListOut("LVDS Stop %s", nResult == TRUE ? "PASS" : "FAIL");

	nResult = SeqRegisterSet("[STREAM_OFF]", TRUE, nAging, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [STREAM_OFF]");
		return -5;
	}

	nResult = CHT_I2C_ALL_Reset(gnDeviceIndex);
	ListOut("I2C ALL %s", nResult == TRUE ? "PASS" : "FAIL");

	nResult = SeqDpInitializeSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : DP Initialize");
		return -1;
	}

	// Register Set
	if (m_enbBatchMode == 1 || m_enbBatchMode == 2)
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0) {
			nResult = SeqRegisterSetBatch("[SENSOR_ORIGINAL]", FALSE, nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch [Sensor Command]");
				return -5;
			}
		}
		else {
			for (UINT i = 0; i < nInitSeqCnt; i++) {
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSetBatch(strAppName, FALSE, nAging);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSetBatch - %s", strAppName);
					return -5;
				}
			}
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_INDEX)
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0)
		{
			nResult = SeqRegisterSetBatch_Preloaded(nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch_Preloaded [Sensor Command]");
				return -5;
			}
		}
		else
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be 0 when applying Batch Index Function");
			return -5;
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_NAME)
	{
		int nRunError = 0;
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt > 0)
		{
			for (UINT i = 0; i < nInitSeqCnt; i++)
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);

				if (strcmp(strAppName, "") == 0)
					continue;

				nResult = CHT_Batch_ExecutionName(gnDeviceIndex, strAppName, &nRunError);
				if (nResult != TRUE)
				{
					ListOut("Fail : SeqRegisterSetBatch_Preloaded - %s", strAppName);
					return -5;
				}
			}
		}
		else
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be bigger than 0 when applying Batch Name Function");
			return -5;
		}
	}
	else	// I2CSET_LEGACY
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0)
		{
			nResult = SeqRegisterSet("[SENSOR_ORIGINAL]", FALSE, nAging);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSet [Sensor Command]");
				return -5;
			}
		}
		else
		{
			for (UINT i = 0; i < nInitSeqCnt; i++)
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), nAging);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSet(strAppName, FALSE, nAging);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSet - %s", strAppName);
					return -5;
				}
			}
		}
	}

	nResult = SeqRegisterSet("[STREAM_ON]", TRUE, nAging, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [STREAM_ON]");
		return -5;
	}

	nResult = SeqCheckLinkTraining();
	if (nResult == -1)
	{
		ListOut("Fail : LinkTraining");
		return -6;
	}
	else if (nResult == -2)
	{
		ListOut("Fail : Resolution");
		return -7;
	}

	nResult = CHT_LVDS_Start(gnDeviceIndex);
	if (nResult != TRUE)
	{
		ListOut("Fail : LVDS_Start");
		return -8;
	}
	return TRUE;
}

int		CCheetahBdCnt::SeqSensorOn_EyeScan(char* pGetCmbHeaderTxt)
{
	int nResult = TRUE;
	int nErrorMask = 0x00;
	int nInitSeqCnt = 0;
	DWORD dwConfig_Reg = 0x00;

	ListOut("[SensorOn Seq]");

	nErrorMask = gClsCheetahBdCnt.GetTPS1ErrorMaskOFF();
	dwConfig_Reg = (nErrorMask << 16);
	CHT_CONFIG_REG(gnDeviceIndex, dwConfig_Reg);
	ListOut("TPS1_Error_Mask : %s", nErrorMask == 0 ? "OFF" : "ON");

	if (m_bExt5VSet == TRUE)
	{
		nResult &= CHT_SEN_ExtPower(gnDeviceIndex, TRUE);
		pSleep(100);
	}

	nResult = SeqPowerOnOff(TRUE);
	if (nResult != TRUE)
	{
		ListOut("Fail : Power Set");
		return -2;
	}

	nResult = SeqDpInitializeSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : DP Initialize");
		return -1;
	}

	if (m_nPLDO_OnOff != FALSE)
	{
		int nResult = TRUE;

		if (m_nPLDO_OnOff == 1)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON]", TRUE, 0, pGetCmbHeaderTxt);
		else if (m_nPLDO_OnOff == 2)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_ON_EX]", TRUE, 0, pGetCmbHeaderTxt);

		if (nResult != TRUE)
		{
			ListOut("Fail : RegisterSet [PLDO_PWR_ON]");
			return FALSE;
		}
	}

	nResult = SeqMCLKSet(m_fMCLKVal);
	if (nResult != TRUE)
	{
		ListOut("Fail : MCLK Set");
		return -3;
	}

	nResult = SeqEnbResetSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : ENB/Reset Set");
		return -4;
	}

	nResult = SeqI2CSpeedSet();
	if (nResult != TRUE)
	{
		ListOut("Fail : I2C Set");
		return -9;
	}

	// ON(Toronto Sensor) NVM Read Sequence
	if (m_bNVM_OnOff)
		gClsCheetahBdCnt.SeqReadNVM_ON();

	nResult = SeqRegisterSet("[INTERNAL_DP]", TRUE, 0, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [INTERNAL_DP]");
		return -5;
	}

	nResult = SeqRegisterSet("[EXTERNAL_DP]", TRUE, 0, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [EXTERNAL_DP]");
		return -5;
	}

	// Register Set
	if (m_enbBatchMode == 1 || m_enbBatchMode == 2)
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0) {
			nResult = SeqRegisterSetBatch("[SENSOR_ORIGINAL]", FALSE, 0);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch [Sensor Command]");
				return -5;
			}
		}
		else {
			for (UINT i = 0; i < nInitSeqCnt; i++) {
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), 0);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSetBatch(strAppName, FALSE, 0);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSetBatch - %s", strAppName);
					return -5;
				}
			}
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_INDEX)
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0)
		{
			nResult = SeqRegisterSetBatch_Preloaded(0);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSetBatch_Preloaded [Sensor Command]");
				return -5;
			}
		}
		else
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be 0 when applying Batch Index Function");
			return -5;
		}
	}
	else if (m_enbBatchMode == I2CSET_BATCH_NAME)
	{
		int nRunError = 0;
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt > 0)
		{
			for (UINT i = 0; i < nInitSeqCnt; i++)
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), 0);

				if (strcmp(strAppName, "") == 0)
					continue;

				nResult = CHT_Batch_ExecutionName(gnDeviceIndex, strAppName, &nRunError);
				if (nResult != TRUE)
				{
					ListOut("Fail : SeqRegisterSetBatch_Preloaded - %s", strAppName);
					return -5;
				}
			}
		}
		else
		{
			ListOut("Fail : [SENSOR_INIT_REGISTER_SEQUENCE]:COUNT needs to be bigger than 0 when applying Batch Name Function");
			return -5;
		}
	}
	else	// I2CSET_LEGACY
	{
		nInitSeqCnt = gClsCheetahBdCnt.GetInitSeqCnt();
		if (nInitSeqCnt == 0)
		{
			nResult = SeqRegisterSet("[SENSOR_ORIGINAL]", FALSE, 0);
			if (nResult != TRUE)
			{
				ListOut("Fail : RegisterSet [Sensor Command]");
				return -5;
			}
		}
		else
		{
			for (UINT i = 0; i < nInitSeqCnt; i++)
			{
				char strAppIndex[32] = { 0, };
				char strAppName[MAX_PATH] = { 0, };

				sprintf_s(strAppIndex, "APP%02d", i + 1);
				HVS_Header_Read_String("SENSOR_INIT_REGISTER_SEQUENCE", strAppIndex, "", strAppName, sizeof(strAppName), 0);
				if (strcmp(strAppName, "") == 0) continue;

				nResult = SeqRegisterSet(strAppName, FALSE, 0);
				if (nResult != TRUE)
				{
					ListOut("Fail : RegisterSet - %s", strAppName);
					return -5;
				}
			}
		}
	}

	nResult = SeqRegisterSet("[STREAM_ON]", TRUE, 0, pGetCmbHeaderTxt);
	if (nResult != TRUE)
	{
		ListOut("Fail : RegisterSet [STREAM_ON]");
		return -5;
	}

	if (GetImgTimeout() != 0)
	{
		CHT_Set_ImgTimeout(gnDeviceIndex, GetImgTimeout());
		ListOut("IMG Timeout : %d[ms]", GetImgTimeout());
	}

	nResult = SeqCheckLinkTraining();
	if (nResult == -1)
	{
		ListOut("Fail : LinkTraining");
		return -6;
	}
	else if (nResult == -2)
	{
		ListOut("Fail : Resolution");
		return -7;
	}

	return TRUE;
}

int		CCheetahBdCnt::SeqSensorOff(int nAging, char* pGetCmbHeaderTxt)
{
	int	nResult;
	ListOut("[SensorOff Seq]");

	nResult = CHT_LVDS_Stop(gnDeviceIndex);
	if (nResult != TRUE)
		ListOut("LVDS STOP Fail");

	if (m_nPLDO_OnOff != FALSE)
	{
		if (m_nPLDO_OnOff == 1)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_OFF]", TRUE, nAging, pGetCmbHeaderTxt);
		else if (m_nPLDO_OnOff == 2)
			nResult = gClsCheetahBdCnt.SeqRegisterSet("[PLDO_PWR_OFF_EX]", TRUE, nAging, pGetCmbHeaderTxt);

		if (nResult == -1 || nResult == -4)
		{
			ListOut("Fail : RegisterSet [PLDO_PWR_OFF]");
			return -2;
		}
	}

	nResult = SeqPowerOnOff(FALSE);
	if (nResult != TRUE)
		ListOut("POWER Fail");

	nResult = SeqMCLKSet(0);
	if (nResult != TRUE)
		ListOut("MCLK Fail");

	nResult = CHT_SEN_EnablePin(gnDeviceIndex, FALSE);
	if (nResult != TRUE)
		ListOut("ENABLE Fail");

	nResult = CHT_SEN_ResetPin(gnDeviceIndex, FALSE);
	if (nResult != TRUE)
		ListOut("RESET Fail");

	CHT_SEN_ExtPower(gnDeviceIndex, FALSE);
	return TRUE;
}

BOOL	CCheetahBdCnt::SeqGetSingleImage(BYTE* pBuffer, int nCaptureCnt, int nFrameCnt, int nRetryCnt)
{
	DWORD dwCount, dwXsize;
	int i, nMultiplyX = 2;

	if (m_nDataFormat == 8)								nMultiplyX = 1;		// YUV
	else if (m_nDataFormat == 10)						nMultiplyX = 2;		// 8bit
	else if (m_nDataFormat == 12)						nMultiplyX = 2;		// 10-12bit

	dwXsize = nMultiplyX * (m_nSizeX + m_nDummySize);
	dwCount = dwXsize * (m_nSizeY + m_nOffsetTop + m_nOffsetBtm);

	for (i = 0; i < nRetryCnt; i++)
	{
		if (CHT_LVDS_GetFrame(gnDeviceIndex, nCaptureCnt, nFrameCnt, dwCount, pBuffer))
			return TRUE;
		else
			pSleep(10);
	}

	return FALSE;
}


BOOL	CCheetahBdCnt::SeqGetSingleImage_Trigger(BYTE* pBuffer, int nRetryCnt)
{
	DWORD dwCount, dwXsize;
	int i, iErrCnt, iReuslt, nMultiplyX = 2;

	if (m_nDataFormat == 8)								nMultiplyX = 1;		// YUV
	else if (m_nDataFormat == 10)						nMultiplyX = 2;		// 8bit
	else if (m_nDataFormat == 12)						nMultiplyX = 2;		// 10-12bit

	gClsCheetahBdCnt.CalDummySize();
	dwXsize = nMultiplyX * (m_nSizeX + gClsCheetahBdCnt.GetDummySize());
	dwCount = dwXsize * (m_nSizeY + m_nOffsetTop + m_nOffsetBtm);

	for (i = 0; i < nRetryCnt; i++)
	{
		iReuslt = CHT_LVDS_Trigger(gnDeviceIndex, 0, dwCount, pBuffer, &iErrCnt);
		if (iReuslt == TRUE)
			return TRUE;
		else
			pSleep(10);
	}

	if (iReuslt != TRUE)
		ListOut("ErrMSG : %d(%d)", iReuslt, iErrCnt);

	return FALSE;
}

BOOL	CCheetahBdCnt::SeqGetSingleImage_Trigger_Ex(BYTE* pBuffer, int nRetryCnt)
{
	DWORD dwCount, dwXsize;
	int i, iReuslt, nMultiplyX = 2;
	DWORD errorInfos[ERROR_INFO_SIZE];
	DWORD bBERT_AcqErrorFrame = TRUE;


	if (m_nDataFormat == 8)								nMultiplyX = 1;		// YUV
	else if (m_nDataFormat == 10)						nMultiplyX = 2;		// 8bit
	else if (m_nDataFormat == 12)						nMultiplyX = 2;		// 10-12bit

	gClsCheetahBdCnt.CalDummySize();
	dwXsize = nMultiplyX * (m_nSizeX + gClsCheetahBdCnt.GetDummySize());
	dwCount = dwXsize * (m_nSizeY + m_nOffsetTop + m_nOffsetBtm);
	memset(errorInfos, 0, sizeof(DWORD));

	for (i = 0; i < nRetryCnt; i++)
	{
		iReuslt = CHT_LVDS_GetFrameEx(gnDeviceIndex, 0, dwCount, pBuffer, errorInfos, bBERT_AcqErrorFrame);
		if (iReuslt == TRUE)
			return TRUE;
		else
			pSleep(10);
	}

	ListOut("GetFrameEx FAIL : %d", iReuslt);
	return FALSE;
}

BOOL	CCheetahBdCnt::SeqGetStdDevImage(HWND hDisplayDlg, BOOL bImageSave) {
	BOOL bRetVal = TRUE;

	DWORD dwWordCount = (gClsCheetahBdCnt.GetDataFormat() * (gClsCheetahBdCnt.GetSizeX() + gClsCheetahBdCnt.CalDummySize()) / 8);
	DWORD dwCount = ALIGNED_SIZE(dwWordCount, 32) * (m_nSizeY + m_nOffsetTop + m_nOffsetBtm);
	DWORD dwImageSize = ALIGNED_SIZE(m_nSizeX * (m_nDataFormat > 8 ? 2 : 1), 32) * (m_nSizeY + m_nOffsetTop + m_nOffsetBtm);

	std::shared_ptr<BYTE> imgRaw[] = { std::shared_ptr<BYTE>(new BYTE[dwCount], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwCount], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwCount], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwCount], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwCount], std::default_delete<BYTE>()), };
	std::shared_ptr<BYTE> imgUnpack[] = { std::shared_ptr<BYTE>(new BYTE[dwImageSize], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwImageSize], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwImageSize], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwImageSize], std::default_delete<BYTE>()), std::shared_ptr<BYTE>(new BYTE[dwImageSize], std::default_delete<BYTE>()), };
	std::shared_ptr<BYTE> imgStdDev(new BYTE[dwImageSize], std::default_delete<BYTE>());

	int nChtBdCntGetSizeTotalY = gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm();

	bRetVal = CHT_LVDS_GetFramesStdDeviation(gnDeviceIndex, 0, dwCount, dwImageSize, imgStdDev.get(), imgRaw[0].get(), imgRaw[1].get(), imgRaw[2].get(), imgRaw[3].get(), imgRaw[4].get());
	if (bRetVal == TRUE && bImageSave == TRUE) {
		FILE* pf = nullptr;
		SYSTEMTIME st;
		char stFilename[MAX_PATH];
		char strFolderPath[MAX_PATH];

		GetLocalTime(&st);
		sprintf_s(strFolderPath, "%s\\Log", gRootDir);
		CreateDirectory(strFolderPath, NULL);
		sprintf_s(strFolderPath, "%s\\STD_DEV", strFolderPath);
		CreateDirectory(strFolderPath, NULL);

		//Save STD_DEV Image
		sprintf_s(stFilename, "%s\\%04d%02d%02d_%02d%02d%02d_HW.raw", strFolderPath, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
		fopen_s(&pf, stFilename, "wb");
		if (pf) {
			fwrite(imgStdDev.get(), dwImageSize, 1, pf);
			fclose(pf);
		}

		//Save Origial Image(5 times)

		for (int i = 0; i < 5; i++) 
		{
			auto pRawUnpack = imgUnpack[i].get();
			auto pDataBuffer = imgRaw[i].get();
			if (8 == gClsCheetahBdCnt.GetDataFormat()) {		//8Bit mode
				gClsImage.Make8BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
				gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop()), gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			}
			else if (10 == gClsCheetahBdCnt.GetDataFormat())//10Bit Mode
			{
				std::shared_ptr<BYTE> img8bit(new BYTE[dwCount], std::default_delete<BYTE>());
				auto pImgRaw8Buffer = img8bit.get();
				gClsImage.Make10BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
				gClsImage.bit10_To_bit8(pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
				gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			}
			else if (12 == gClsCheetahBdCnt.GetDataFormat())//12Bit Mode
			{
				std::shared_ptr<BYTE> img8bit(new BYTE[dwCount], std::default_delete<BYTE>());
				auto pImgRaw8Buffer = img8bit.get();
				gClsImage.Make12BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
				gClsImage.bit12_To_bit8(pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
				gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			}

			sprintf_s(stFilename, "%s\\%04d%02d%02d_%02d%02d%02d_RAW%d.raw", strFolderPath, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, i);
			fopen_s(&pf, stFilename, "wb");
			if (pf) {
				fwrite(pRawUnpack, dwImageSize, 1, pf);
				fclose(pf);
			}
		}

		//Save SW STD_DEV Image
		auto w = m_nSizeX;
		auto h = m_nSizeY + m_nOffsetTop + m_nOffsetBtm;
		std::shared_ptr<WORD> imgStdDevSW(new WORD[dwImageSize / 2], std::default_delete<WORD>());
		WORD* pDev = imgStdDevSW.get();
		WORD* pImg[] = { (WORD*)imgUnpack[0].get(),(WORD*)imgUnpack[1].get(),(WORD*)imgUnpack[2].get(),(WORD*)imgUnpack[3].get(),(WORD*)imgUnpack[4].get(), };

		for (int y = 0; y < h; y++) {
			for (int x = 0; x < w; x++) {
				auto avg = double(*pImg[0] + *pImg[1] + *pImg[2] + *pImg[3] + *pImg[4]) / 5.0;
				double stddev = 0;
				for (int i = 0; i < 5; i++)		stddev += pow(double(*pImg[i]) - avg, 2);
				*pDev = sqrt(stddev / 4) + 0.5;
				pDev++;
				pImg[0]++;
				pImg[1]++;
				pImg[2]++;
				pImg[3]++;
				pImg[4]++;
			}
		}

		sprintf_s(stFilename, "%s\\%04d%02d%02d_%02d%02d%02d_SW.raw", strFolderPath, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
		pf = nullptr;
		fopen_s(&pf, stFilename, "wb");
		if (pf) {
			fwrite(imgStdDevSW.get(), dwImageSize, 1, pf);
			fclose(pf);
		}
	}
	else {
		auto pRawUnpack = imgUnpack[0].get();
		auto pDataBuffer = imgRaw[0].get();
		if (8 == gClsCheetahBdCnt.GetDataFormat()) {		//8Bit mode
			gClsImage.Make8BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop()), gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}
		else if (10 == gClsCheetahBdCnt.GetDataFormat())//10Bit Mode
		{
			std::shared_ptr<BYTE> img8bit(new BYTE[dwCount], std::default_delete<BYTE>());
			auto pImgRaw8Buffer = img8bit.get();
			gClsImage.Make10BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
			gClsImage.bit10_To_bit8(pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}
		else if (12 == gClsCheetahBdCnt.GetDataFormat())//12Bit Mode
		{
			std::shared_ptr<BYTE> img8bit(new BYTE[dwCount], std::default_delete<BYTE>());
			auto pImgRaw8Buffer = img8bit.get();
			gClsImage.Make12BitFunction(pDataBuffer, pRawUnpack, gClsCheetahBdCnt.GetSizeX(), nChtBdCntGetSizeTotalY);
			gClsImage.bit12_To_bit8(pRawUnpack + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), pImgRaw8Buffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
			gClsImage.RawToBmp(gClsCheetahBdCnt.GetOutMode(), pImgRaw8Buffer, gpBmpBuffer, gClsCheetahBdCnt.GetSizeX(), gClsCheetahBdCnt.GetSizeY());
		}
	}
	
	InvalidateRect(hDisplayDlg, NULL, FALSE);
	UpdateWindow(hDisplayDlg);

	return bRetVal;
}

BOOL	CCheetahBdCnt::seqCheckRealImgae_CRC()
{
	BOOL bRetVal = TRUE;
	int nErrCnt[4];

	bRetVal = CHT_Get_ErrorCnt(gnDeviceIndex, nErrCnt);
	if (bRetVal == TRUE && nErrCnt[0] == 0 && nErrCnt[1] == 0 && nErrCnt[2] == 0 && nErrCnt[3] == 0)
		return TRUE;
	else
	{
		ListOut("CRC : %d %d %d %d", nErrCnt[0], nErrCnt[1], nErrCnt[2], nErrCnt[3]);
		return FALSE;
	}
}

void	CCheetahBdCnt::SeqReadNVM_ON(int nAging)
{
	int			i, j, nPage;
	BOOL		bCompareData;
	WORD		wrNVMAddress;
	BYTE		buf[MAX_NVM_DATA];
	int			nNVMData[MAX_NVM_PAGE][MAX_NVM_DATA] = { 0 };
	SYSTEMTIME	time;
	FILE* fp;
	char		savePath[260] = { 0 };
	long		fileLength;

	//ListOut("Put Sensor in Stand-by Mode");
	//if(!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x0100, 0x00))
	//{
	//	ListOut("Fail : I2C 0x0100 0x00");
	//	return;
	//}
	//if(!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x0510, 0x00))
	//{
	//	ListOut("Fail : I2C 0x0510 0x00");
	//	return;
	//}
	//if(!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x0500, 0x00))
	//{
	//	ListOut("Fail : I2C 0x0500 0x00");
	//	return;
	//}
	//pSleep(100);

	ListOut("Set ECC");
	if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x3300, 0x08))
	{
		ListOut("Fail : I2C 0x3300 0x08");
		return;
	}

	nPage = 0;
	for (i = 0; i < MAX_NVM_PAGE; i++)
	{
		ListOut("Set Read Operation");
		if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x3200, 0x04))
		{
			ListOut("Fail : I2C 0x3200 0x04");
			return;
		}

		ListOut("Select Page : %d", nPage);
		if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x3202, i & 0xff))
		{
			ListOut("Fail : I2C 0x3202 0x%x", i & 0xff);
			return;
		}

		if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x3203, (i >> 8) & 0xff))
		{
			ListOut("Fail : I2C 0x3203 0x%x", (i >> 8) & 0xff);
			return;
		}

		if (!I2cWrite(m_nI2cMode, m_wSlaveAddr, 0x3200, 0x01))
		{
			ListOut("Fail : I2C 0x3203 0x01");
			return;
		}

		//Wait Until 0x3201 = 1 or Use Fixed Delay of 20ms
		pSleep(80);

		//Read NVM Data
		ListOut("Read NVM Data");
		wrNVMAddress = 0x3204;
		CHT_I2C_SYS_Read(gnDeviceIndex, m_wSlaveAddr << 1, 2, wrNVMAddress, MAX_NVM_DATA, buf);
		for (j = 0; j < MAX_NVM_DATA; j++)
			nNVMData[nPage][j] = buf[j];

		nPage++;
	}

	if (nAging <= 0)
	{
		for (i = 0; i < MAX_NVM_PAGE; i++)
			for (j = 0; j < MAX_NVM_DATA; j++)
				m_nGoldenNVM[i][j] = nNVMData[i][j];
	}
	else
	{
		bCompareData = TRUE;
		for (i = 0; i < MAX_NVM_PAGE; i++)
		{
			for (j = 0; j < MAX_NVM_DATA; j++)
			{
				if (m_nGoldenNVM[i][j] != nNVMData[i][j])
				{
					bCompareData = FALSE;
					break;
				}
			}
		}

		if (bCompareData)
			ListOut("NVM Read Pass");
		else
			ListOut("NVM Read Fail");
	}

	sprintf_s(savePath, "%s\\bin\\NVM_Data.csv", gRootDir);
	fopen_s(&fp, savePath, "a+");
	if (fp != NULL)
	{
		fseek(fp, 0, SEEK_END);
		fileLength = ftell(fp);
		if (fileLength < 2) {
			fprintf(fp, "No.,");
			for (i = 0; i < MAX_NVM_DATA; i++)
				fprintf(fp, "p%02d,", i + 1);
			fprintf(fp, "\n");
		}

		for (j = 0; j < MAX_NVM_DATA; j++)
		{
			for (i = 0; i < MAX_NVM_PAGE; i++)
				fprintf(fp, "%d,", nNVMData[i][j]);
			fprintf(fp, "\n");
		}

		GetLocalTime(&time);
		fprintf(fp, "%d,[%02d-%02d-%02d %02d:%02d:%02d]\n,", nAging, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
		if (nAging <= 1)
			fprintf(fp, "\n");
		else
		{
			if (bCompareData)
				fprintf(fp, "PASS,\n");
			else
				fprintf(fp, "FAIL,\n");
		}
		fclose(fp);
	}
}

double	CCheetahBdCnt::GetTactTime(BOOL bIsStart)
{
	double		gap;

	if (bIsStart) {
		QueryPerformanceCounter(&m_iStart);
		return TRUE;
	}
	else {
		QueryPerformanceCounter(&m_iEnd);
		QueryPerformanceFrequency(&m_iFreq);
		gap = (((double)(m_iEnd.QuadPart - m_iStart.QuadPart)) / ((double)m_iFreq.QuadPart)) * 1000;

		m_iStart = m_iEnd;
		return gap;
	}
}

UINT	CCheetahBdCnt::Standby_Configuration(UINT nUsbID, UINT nSite)
{
	WORD wRegData[5];
	DWORD wRegAddr;
	DWORD dwData;

	int nSlave[2] = { 0x70, 0x74 };
	int nSlaveAddress = 0x00;

	for (int i = 0; i < 2; i++)
	{
		nSlaveAddress = nSlave[i];
		//ListOut("[%d] VCM Init - Set Slave Address (%02X)", i, nSlaveAddress);
		//Standby Configuration
		ListOut("[%d] VCM Init - Standby Configuration (%02X)", i, nSlaveAddress);
		wRegAddr = 0x0000;

		Sleep(10);
		dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
		if (dwData == -1)
		{
			Sleep(10);
			//			ListOut("0x0000 Read - FAIL");
			dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
			if (dwData == -1)
			{
				ListOut("0x0000 Read - FAIL");
				return FALSE;
			}
		}
		ListOut("I2C Read (%04X / %04X)", wRegAddr, dwData);

		wRegAddr = 0x000E;	wRegData[0] = 0x00F0;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		Sleep(10);
		dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
		if (dwData == -1)
		{
			Sleep(10);
			//			ListOut("0x000E Read - FAIL");
			dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
			if (dwData == -1)
			{
				ListOut("0x%04X Read - FAIL", wRegAddr);
				return FALSE;
			}
		}
		ListOut("I2C Write-Read (%04X / %04X / %04X)", wRegAddr, wRegData[0], dwData);

		Sleep(10);
		wRegAddr = 0x0000;
		dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
		if (dwData == -1)
		{
			ListOut("0x%04X Read - FAIL", wRegAddr);
			return FALSE;
		}
		ListOut("I2C Read (%04X / %04X)", wRegAddr, dwData);

		Sleep(10);
		wRegAddr = 0x0269;	wRegData[0] = 0x0000;
		if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE)
		{
			if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE)
			{
				ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]);
				return FALSE;
			}
		}

		Sleep(10);
		dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
		if (dwData == -1)
		{
			ListOut("0x0000 Read - FAIL");
			return FALSE;
		}
		ListOut("I2C Write-Read (%04X / %04X / %04X)", wRegAddr, wRegData[0], dwData);

		wRegAddr = 0x016B;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		if (nSlaveAddress == 0x70) //0x70
		{
			wRegAddr = 0x0005;	wRegData[0] = 0x0002;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}
		else if (nSlaveAddress == 0x74) //0x74
		{
			wRegAddr = 0x0005;	wRegData[0] = 0x0003;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
			wRegAddr = 0x0028;	wRegData[0] = 0x0800;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
			wRegAddr = 0x002B;	wRegData[0] = 0x0800;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}

		wRegAddr = 0x0039;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x003A;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x003B;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x003C;	wRegData[0] = 0x0023;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x003D;	wRegData[0] = 0x0023;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x003E;	wRegData[0] = 0x0031;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x003F;	wRegData[0] = 0x0031;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0040;	wRegData[0] = 0x0063;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x0041;	wRegData[0] = 0x0003;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0042;	wRegData[0] = 0x4321;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0043;	wRegData[0] = 0x0005;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0044;	wRegData[0] = 0x524C;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0045;	wRegData[0] = 0x3DCD;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0046;	wRegData[0] = 0x0460;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0047;	wRegData[0] = 0x0002;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0048;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x0049;	wRegData[0] = 0x0026;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x004A;	wRegData[0] = 0x2F2F;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x004B;	wRegData[0] = 0x2727;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x004C;	wRegData[0] = 0x0166;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x004D;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x004E;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x004F;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0050;	wRegData[0] = 0x80FF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0051;	wRegData[0] = 0x0020;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0052;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0053;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0054;	wRegData[0] = 0x0223;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0055;	wRegData[0] = 0x80FF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0056;	wRegData[0] = 0x0020;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0057;	wRegData[0] = 0x002B;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		if (nSlaveAddress == 0x70) //0x70
		{
			wRegAddr = 0x0058;	wRegData[0] = 0x3C38;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
			wRegAddr = 0x0059;	wRegData[0] = 0x3C38;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}
		else if (nSlaveAddress == 0x74) //0x74
		{
			wRegAddr = 0x0058;	wRegData[0] = 0x3C43;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
			wRegAddr = 0x0059;	wRegData[0] = 0x3C43;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}

		wRegAddr = 0x005A;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x005B;	wRegData[0] = 0x0E38;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x005C;	wRegData[0] = 0x0191;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x005D;	wRegData[0] = 0x0100;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x005E;	wRegData[0] = 0x1000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x0033;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0034;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0035;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x0036;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0037;	wRegData[0] = 0x0005;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0038;	wRegData[0] = 0x0005;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x0106;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0107;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x000B;	wRegData[0] = 0x0003;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0008;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0011;	wRegData[0] = 0x0030;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0012;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0013;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		wRegAddr = 0x000C;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x000D;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x000C;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x000D;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
	}

	return TRUE;
}

BYTE* CCheetahBdCnt::getBooleanArray(BYTE b, UINT bits)  //Array LSB to MSB
{
	BYTE* array = new BYTE[bits];
	for (int i = 0; i < bits; i++) {
		array[i] = (BYTE)(b & 1);
		b = (BYTE)(b >> 1);
	}
	return array;
}

void	CCheetahBdCnt::convertBuffer(BYTE* dest, DWORD* src, int size)
{
	const int numValues = size / sizeof(DWORD);
	for (int i = 0; i < numValues; i++) {
		const int value = src[i];
		dest[i * sizeof(DWORD) + 0] = static_cast<BYTE>((value >> 24) & 0xFF);
		dest[i * sizeof(DWORD) + 1] = static_cast<BYTE>((value >> 16) & 0xFF);
		dest[i * sizeof(DWORD) + 2] = static_cast<BYTE>((value >> 8) & 0xFF);
		dest[i * sizeof(DWORD) + 3] = static_cast<BYTE>((value >> 0) & 0xFF);
	}
}
UINT	CCheetahBdCnt::Patch(UINT nUsbID, UINT nSite)
{
	DWORD wRegData[5];
	DWORD wRegAddr;
	//DWORD dwData;

	int nSlaveAddress = 0x00;

	//Patch Section 
	nSlaveAddress = 0x70;
	wRegAddr = 0x000E;	wRegData[0] = 0x0072;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
	wRegAddr = 0x005F;	wRegData[0] = 0x04A0;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

	const int nLine = 28;
	const int nData = 32;

	DWORD dwAddr_Array[nLine] = { 0x000100A0, 0x00010120, 0x000101A0, 0x00010220, 0x000102A0, 0x00010320, 0x000103A0, 0x00010420, 0x000104A0, 0x00010520, 0x000105A0, 0x00010620, 0x000106A0, 0x00010720, 0x000107A0, 0x00010820, 0x000108A0, 0x00010920, 0x000109A0, 0x00010A20, 0x00010AA0, 0x00010B20, 0x00010BA0, 0x00010C20, 0x00010CA0, 0x00010D20, 0x00010DA0, 0x00010E20 };

	DWORD dwPatch[nLine][nData] = { {0x03850001, 0x000100ED, 0xB3E26A8A, 0xAED90820, 0x00020057, 0x00A002E5, 0x000100A0, 0x4770BA40, 0x4770BA40, 0x4770BA40, 0x4770BAC0, 0x4770BAC0, 0x4770BAC0, 0x0030EA4F, 0x00004770, 0x0030EA4F, 0x00004770, 0x0030EA4F, 0x00004770, 0x4831B5F0, 0x4E344A32, 0x4C356800, 0xF8904D36, 0x4B3812A0, 0x010FF021, 0xF0211DC9, 0x315001F0, 0xF8A0B2C9, 0x482912A0, 0xC0D0F8DF, 0x68016800, 0x4A286011},
	{0x60116841, 0x4A286831, 0x601169C9, 0x4A286821, 0x60116809, 0x4A286829, 0x60116849, 0x68114A27, 0x60196909, 0x68194B27, 0xF8CC698F, 0xF8DF7000, 0x688FC09C, 0x7000F8CC, 0x6B094F25, 0x49256039, 0x49256001, 0x68306041, 0x60814924, 0x61C14924, 0x60C14924, 0x48246821, 0x68286008, 0x62014923, 0x492361C1, 0x49236001, 0x49236041, 0x48236181, 0x4A276811, 0x68186108, 0x60814921, 0x63014921},
	{0x61814921, 0x68004821, 0x60116801, 0x60014921, 0x0000BDF0, 0x00016D1C, 0x00015604, 0x00010EC8, 0x00010ECC, 0x00015608, 0x00010ED0, 0x00015564, 0x00010ED4, 0x00015568, 0x00010ED8, 0x0001572C, 0x00010EB8, 0x00015740, 0x00010EC4, 0x00010EBC, 0x00010EC0, 0x00010509, 0x0001057D, 0x00010593, 0x000106B3, 0x0001079F, 0x000108F1, 0x0001091B, 0x000109C5, 0x00010B91, 0x00010C21, 0x00010239},
	{0x000102C5, 0x00010321, 0x0001040B, 0x00015024, 0x00011178, 0x00010E5D, 0x41F0E92D, 0x68524AFE, 0x4DFD4790, 0x35284CFD, 0xED9F2000, 0x68230AFD, 0x439AF203, 0x1010F833, 0xEE00B2CA, 0xEB052A90, 0x0A0902C0, 0x0AE0EEF8, 0xF0101C40, 0xEE6000FF, 0xEDC20A80, 0xEE000A00, 0xEEF81A90, 0xEE600AE0, 0xEDC20A80, 0xD0E50A01, 0x68254EEB, 0x4FED3634, 0xF5052400, 0x2110759C, 0x0014F835, 0xFDCBF000},
	{0x0A10EE00, 0x0A0DEDD7, 0x0084EB06, 0x0AC0EEB8, 0xB2E41C64, 0xEE202C0A, 0xED800A80, 0xD3EA0A00, 0x81F0E8BD, 0x48DCB570, 0x47806880, 0xF64F4CDB, 0x220271FF, 0x03136820, 0xF8A00215, 0x2100149A, 0x1FF0F820, 0x820381C2, 0x84818445, 0x86852520, 0x108AF8A0, 0x2098F8A0, 0x309AF8A0, 0x30482114, 0xF9B9F07A, 0x212C6820, 0x409CF200, 0xF9B3F07A, 0xE8BD6820, 0x21144070, 0x6099F500, 0xB9ABF07A},
	{0xB51048C5, 0x478068C0, 0xEEF748C7, 0xED900A00, 0x48C10A04, 0x1A80EE80, 0xED803028, 0xBD101A02, 0x47F0E92D, 0x4681460D, 0x980849BE, 0x4690461F, 0xEB012400, 0xE0170680, 0x0014F838, 0x010FF005, 0x4001EA40, 0xF0002114, 0xEE00FD66, 0xEDD60A10, 0xEB090A00, 0xEEB80084, 0x092D0AC0, 0xB2E41C64, 0x0A80EE20, 0x0A00ED80, 0xD3E542BC, 0x87F0E8BD, 0x2200B510, 0xE00B4CAB, 0x0382EB00, 0x0A04EDD4},
	{0x0A00ED93, 0xB2D21C52, 0x0A20EE20, 0x0A00ED83, 0xD3F1428A, 0xB530BD10, 0x4DA22300, 0xF831E00F, 0xEDD54013, 0xEE000A08, 0xEB004A10, 0x1C5B0483, 0x0A40EEB8, 0xEE20B2DB, 0xED840A20, 0x42930A00, 0xBD30D3ED, 0x2300B510, 0xF001E00C, 0xEE000401, 0xEB004A10, 0x08490483, 0x0A40EEB8, 0xB2DB1C5B, 0x0A00ED84, 0xD3F04293, 0xB5F8BD10, 0x4604498A, 0x47886909, 0x4D892611, 0xD0292C05, 0xD0272C06},
	{0xD0252C07, 0xD0232C08, 0xD0012C03, 0xD16A2C04, 0x4886211C, 0xFFACF7FF, 0x6829487F, 0x307C2204, 0x6199F501, 0xFFB7F7FF, 0x682A9600, 0x2304487A, 0x14D8F8B2, 0xF502308C, 0xF7FF629A, 0x6828FF71, 0xF8B02208, 0x487414DA, 0xE8BD305C, 0xE7B940F8, 0x210E4876, 0xF7FF309C, 0x9600FF8B, 0x486E682A, 0xF8B22304, 0x30B014B0, 0x6295F502, 0xFF58F7FF, 0x682A9600, 0x23044868, 0x14BAF8B2, 0xF20230C0},
	{0xF7FF42B2, 0x2008FF4D, 0x682A9000, 0x23044862, 0x14C4F8B2, 0xF20230D0, 0xF7FF42BC, 0x9600FF41, 0x485D682A, 0xF8B22302, 0x309C14A0, 0x429CF202, 0xFF36F7FF, 0x68294858, 0x30A42203, 0x41A2F201, 0xFF69F7FF, 0x22066828, 0x04C6F8B0, 0xEE00B2C1, 0x49511A10, 0x0A40EEB8, 0xED813128, 0x0A010A2E, 0x30E4484D, 0xBDF8E7B1, 0xB510484B, 0x47806940, 0xEDD0484D, 0xED900A2C, 0xEE200A0B, 0xEDD02A80},
	{0xEE600A33, 0xEDD01A80, 0xED900A2B, 0xEE200A08, 0xEDD01A80, 0xEE600A32, 0xEE622A80, 0xEE410A22, 0xEEF50AC1, 0xEEF10AC0, 0xD101FA10, 0x0A40EDDF, 0x3A00EEB7, 0xEE83483F, 0xEE620A20, 0xEDC00A80, 0xEE610A00, 0xEDC00AC0, 0xEE610A02, 0xEE220A40, 0xEDC00A00, 0xED800A01, 0xBD100A03, 0xB510482E, 0x47806980, 0x21C4482C, 0x4010E8BD, 0xF07A30FC, 0xB510B872, 0x4C304B2C, 0xED934827, 0xED940A00},
	{0x30FC1A0C, 0xEE304A2D, 0xEDD00A41, 0xEDD00A03, 0xF1A01A00, 0xEE3001D4, 0xEE200A60, 0xED820A21, 0xEDD00A12, 0xED910A0A, 0xEE422A0D, 0xEDC00A00, 0xED900A09, 0xED910A0C, 0xEE022A0E, 0xED800A20, 0xEDD00A0B, 0xED910A14, 0xEE422A0F, 0xEDC00A01, 0xED900A13, 0xED911A16, 0xEE022A10, 0xED801A20, 0xEDD11A15, 0xEE200A15, 0xEDD10A20, 0xEE010A16, 0xED820A60, 0xED930A08, 0xED940A01, 0xEDD01A0D},
	{0xEE300A06, 0xEE300A41, 0xEE200A60, 0xED820A21, 0xEDD00A13, 0xE0130A1E, 0x00010EB4, 0x00016D1C, 0x3B800000, 0x0008A8AC, 0x00016D30, 0x00016EE0, 0x358637BD, 0x00011168, 0x000167B8, 0x000166B0, 0x1A11EDD1, 0x0A80EE41, 0x0A1DEDC0, 0x0A20ED90, 0x1A12EDD1, 0x0AA0EE01, 0x0A1FED80, 0x0A28EDD0, 0x1A13EDD1, 0x0A81EE41, 0x0A27EDC0, 0x1A2AED90, 0x1A14EDD1, 0x1AA0EE01, 0x1A29ED80, 0x0A17EDD1},
	{0x0A20EE20, 0x0A18EDD1, 0x0A60EE01, 0x0A09ED82, 0x48FEBD10, 0x69C0B510, 0x48FD4780, 0xED9049FB, 0x31FC0AB1, 0x0A07ED81, 0x0AB2EDD0, 0x0A08EDC1, 0x1A00ED91, 0x0A01EE20, 0x0AB1ED80, 0x0A81EE20, 0x0AB2ED80, 0xEDD1BD10, 0xEDC11A05, 0xED901A04, 0xED812A00, 0xED912A05, 0xED810A07, 0xEDD10A06, 0xEDC10A00, 0xEDD10A07, 0xEDC12A09, 0xED912A08, 0xED811A02, 0xED921A09, 0xEE223A00, 0xED922A03},
	{0xEE013A01, 0xEDD22A83, 0xEE001A02, 0xEDD22AE1, 0xEE001A03, 0xED812A61, 0xEDD22A01, 0xEE601A04, 0xEDD20AA1, 0xEE401A05, 0xED920A21, 0xEE410A06, 0xED930A40, 0xEE420A00, 0xEDC10AC0, 0x47700A03, 0x0A00ED90, 0x1A03ED92, 0x0A00EDD1, 0x1A04EDD2, 0x2A00ED92, 0x0A60EE01, 0x1A01ED91, 0x0AC1EE01, 0x1A01EDD2, 0x1AA0EE61, 0x1A00EE42, 0x2A02ED92, 0x1A01EE42, 0x1A02EDC1, 0x0A02EC81, 0xB53C4770},
	{0xF04F49C2, 0x31FC527E, 0x0A00ED91, 0x0A10EE10, 0xDA0F4290, 0x00D4F1A1, 0x0A00EDD0, 0x0A20EE30, 0x0A10EE10, 0x0A00ED81, 0xDB034290, 0x0A00EEB7, 0x0A00ED81, 0xF8B048B6, 0x05932220, 0xD5334AB5, 0x0A2CED90, 0x48B44BB2, 0x0AC0EEB0, 0x4A10EE10, 0x1A54EDD3, 0x0A55ED93, 0x3A0CEDD0, 0x1A56ED93, 0x3A0DED90, 0x1A23EE40, 0x0A57ED93, 0x2A10ED90, 0x2A13EDD0, 0x1A03EE00, 0x0A11EDD0, 0x0A12ED90},
	{0x5F7CF1B4, 0xEE03DD04, 0xEE432AA1, 0xE0032A01, 0x0AA1EE43, 0x0A01EE03, 0x2A00ED82, 0x0A02EDC2, 0x0A01ED82, 0x2A03EDC2, 0x0A00EDD2, 0x0A07ED91, 0x1A02EDD2, 0xEE204B99, 0xEDD11A80, 0x46680A08, 0xEE011D09, 0xEDD21AA0, 0xEE611A01, 0xED922A80, 0x4A8E0A03, 0x2A20EE40, 0x0A0AED93, 0x46143234, 0x0A41EE30, 0x0A00ED8D, 0xFF6AF7FF, 0x0A13ED93, 0x498B4622, 0x0A62EE30, 0xED8DA801, 0xF7FF0A01},
	{0x4B87FF5F, 0x3B804A87, 0xF103461C, 0x48860194, 0xFF19F7FF, 0x4A834B82, 0x487F3B7C, 0x321C461D, 0x01B8F103, 0xF7FF3030, 0x4A7EFF0E, 0x487E497C, 0x32384623, 0x1D003164, 0xFF05F7FF, 0x49784A79, 0x462B4875, 0x318C3254, 0xF7FF3034, 0xBD3CFEFC, 0x4C6EB510, 0x47806A20, 0xF50421F4, 0xF07970E0, 0xF104FEBA, 0xED900028, 0xEEBC0A2E, 0xEE100AC0, 0x80600A10, 0x80202000, 0x4965BD10, 0x30B44868},
	{0x0A02EDD1, 0x0A95ED91, 0x1A0AED90, 0x1A09EDD0, 0x72CCF5A0, 0x0A41EE40, 0x0A96ED91, 0x2A2FED92, 0x0A61EE40, 0x0A93ED91, 0x0A01EE20, 0x0A82EE00, 0x2A94ED91, 0x0A21EE02, 0x0A05ED80, 0x2A99ED91, 0x1A0EEDD0, 0x2A0DEDD0, 0x3A30ED92, 0x0A61EE02, 0x2A1DED92, 0x0A62EE02, 0x2A97ED91, 0x2A21EE22, 0x2A03EE00, 0x3A98ED91, 0x2A22EE03, 0x2A07ED80, 0x1A09ED80, 0x0A0AEDC0, 0x1A0DEDC0, 0x0A0EED80},
	{0x0A1FED92, 0xEE224849, 0xED800A00, 0xEDD00A0A, 0xEDC00A0C, 0xEDD00A0D, 0xEDC00A0B, 0xED800A0C, 0x47700A0B, 0x41F0E92D, 0x68054841, 0x47806928, 0x78004840, 0x4C3A4E36, 0x34B44B3F, 0x0A02ED96, 0xD0622803, 0x0A03EDD4, 0x72CCF5A4, 0x0A60EE30, 0x0A34ED84, 0x02C0F8B6, 0x483805C1, 0xEDD4D571, 0xED920A1D, 0x4F291A33, 0x0A00EE41, 0x0A1CEDC4, 0x0A1FED94, 0x1A34ED92, 0x0A20EE01, 0x0A1EED84},
	{0x0A21EDD2, 0x0A20EE20, 0x0A26ED84, 0x0A28EDD4, 0x1A2AED92, 0x0A01EE40, 0x0A27EDC4, 0xEB048879, 0xED810181, 0x88390A35, 0x0181EB04, 0x0A35EDD1, 0x0A19EDC4, 0x0A2DED94, 0x1A2FED94, 0x1A0EEDD6, 0x0AC0EE30, 0x1A80EE11, 0x1A2EED84, 0x1A31EDD4, 0x2A10ED96, 0x1A00EE52, 0x1A30EDC4, 0x2A33ED94, 0x2A89EDD6, 0x2A80EE12, 0x2A32ED84, 0x0A27ED94, 0x0A01EE30, 0x0A21EE30, 0x0A02EE30, 0x0A1AED84},
	{0x0A00ED90, 0x0A60EE30, 0xE05FE023, 0x00010EB4, 0x00016D30, 0x00011168, 0x000167B8, 0x00016700, 0x00010FC0, 0x00016EE0, 0x000166F8, 0x00016548, 0x00015568, 0x0001630C, 0x00016540, 0x00016538, 0xEDDFE7FF, 0xEDC40AD8, 0xED840A1A, 0xED900A19, 0xED840A00, 0xED940A1B, 0xEDD00A19, 0x48D20A00, 0x0A60EE30, 0x0A00EDD4, 0x0A20EE20, 0x0A00ED80, 0x0A06EDD4, 0x1A2FED92, 0x0A00EE41, 0x0A05EDC4},
	{0x0A08ED94, 0x1A30ED92, 0x0A20EE01, 0x0A07ED84, 0x0A10EDD4, 0x1A31ED92, 0x1A1BEDD4, 0x0A21EE41, 0x0A0FEDC4, 0x1A12ED94, 0x1A32EDD2, 0x1AA0EE01, 0x1A11ED84, 0x0A1FEDD2, 0x0A20EE20, 0x0A20EDD2, 0x0A60EE01, 0x0A1AEDD4, 0x0A20EE30, 0x0A00ED83, 0x47806A68, 0x47806AE8, 0x0AB3ED96, 0x0A04ED84, 0x0A00EDD4, 0x0A20EE20, 0x0AB3ED86, 0x81F0E8BD, 0x48AE49AF, 0x537EF04F, 0x0A20EDD1, 0xED9049AD},
	{0xED910A04, 0xF5A01A04, 0xEE1071CC, 0xEDD10A81, 0xED910A02, 0xEDD11A0B, 0xED911A0C, 0xEE202A08, 0xEDD00A20, 0xEE010A01, 0xED900A60, 0xEE011A02, 0xEDD10AC1, 0xEE611A09, 0xEE421AA0, 0xED911A00, 0xEE422A0A, 0xEDC01A01, 0xEDC01A03, 0xED800A02, 0xED900A01, 0xEE100A00, 0x429A2A10, 0xEDD1DA0D, 0xEE300A01, 0xEE100A20, 0xED801A10, 0x42990A00, 0xEEB7DB03, 0xED800A00, 0x488F0A00, 0x47006A40},
	{0x498CB570, 0x02C0F8B1, 0x488805C3, 0x72CCF5A0, 0xED90D57E, 0x4D882A21, 0x2A20ED80, 0x2A34EDD0, 0x2A21EDC0, 0x0A23EDD0, 0x0A22EDC0, 0x0A1CED90, 0x0A23ED80, 0x1A25ED90, 0x1A24ED80, 0x1A1EEDD0, 0x1A25EDC0, 0x3A22ED92, 0x2A83EE62, 0x3A23ED92, 0x2A03EE42, 0x2A24ED92, 0x2A42EE40, 0x2A25ED92, 0x2AC2EE40, 0x2A1DEDC0, 0x2A26ED92, 0x0A02EE20, 0x2A27ED92, 0x0A82EE00, 0x0A28EDD2, 0x0AE0EE01},
	{0x0A29EDD2, 0x0A60EE01, 0x0A1FED80, 0x0A2AED90, 0x0A29ED80, 0x0A26EDD0, 0x0A2AEDC0, 0x1A2CED90, 0x1A2BED80, 0x1A27EDD0, 0x1A2CEDC0, 0x1A2BEDD2, 0x0AA1EE60, 0x1A2CEDD2, 0x0A21EE40, 0x0A2DED92, 0x0A40EE41, 0x0A28EDC0, 0x0A19ED90, 0x0A2DED80, 0x0A0FED91, 0x0A2EEDD0, 0x0A20EE20, 0x0A2FED80, 0x0A11ED91, 0x0A30EDD0, 0x0A20EE20, 0x0A31ED80, 0x0A8AED91, 0x0A32EDD0, 0x0A20EE20, 0x0A33ED80},
	{0x1C5B882B, 0x802CB29C, 0x1C5B886B, 0xE000B29B, 0x2600E007, 0x2C08806B, 0x802ED100, 0xD1002B08, 0xEDD0806E, 0x4B402A0A, 0x2A09EDC0, 0x1A00ED93, 0x1A0AED80, 0x0A0CED90, 0x0A0BED80, 0x0A05EDD0, 0x0A0CEDC0, 0x2A0EED90, 0x2A0DED80, 0x1A07EDD0, 0x1A0EEDC0, 0x3A93ED91, 0x1A03EE21, 0x3A94ED91, 0x1A83EE02, 0x2A95EDD1, 0x1AE2EE00, 0x2A96EDD1, 0x1A62EE00, 0x1A06ED80, 0x1A97ED91, 0x0A81EE60},
	{0x1A98ED91, 0x0A01EE40, 0x0A99ED91, 0x0AC0EE41, 0x0A1DED92, 0x0A40EE42, 0x0A08EDC0, 0x2A14EDD0, 0x2A13EDC0, 0x1A1BEDD0, 0x1A14EDC0, 0x0A16EDD0, 0x0A15EDC0, 0x0A0FED90, 0x0A16ED80, 0x2A18ED90, 0x2A17ED80, 0x1A11ED90, 0x1A18ED80, 0x3A9AED91, 0x1A83EE61, 0x3A9BED91, 0x1A83EE42, 0x2A9CEDD1, 0x1A62EE40, 0x2A9DEDD1, 0x1AE2EE40, 0x1A10EDC0, 0x1A9EEDD1, 0x0A21EE20, 0x1A9FEDD1, 0x0AA1EE00},
	{0x0AA0EDD1, 0x0A60EE01, 0x0A1EEDD2, 0x0A60EE02, 0x0A12ED80, 0x2920BD70, 0xF1C1D803, 0x40880120, 0x47704108, 0x00000000, 0x0001653C, 0x00011074, 0x00016548, 0x00016D30, 0x00010EB4, 0x4812B570, 0x47806800, 0x6A414811, 0xF2424A11, 0x0E894468, 0xF2476014, 0x60135331, 0x3280F8D0, 0x234AF361, 0x3280F8C0, 0x3290F8D0, 0xF365088D, 0xF8C0234A, 0x090B3290, 0x1270F8D0, 0x214AF363, 0x1270F8C0} };

	nSlaveAddress = 0x73;
	const int	naddrLen = 4;	// 4Byte
	const int	ndataLen = 128;	// 4Byte X 32 Data = 128 Byte
	BYTE		dataBuf[ndataLen];
	int i;
	for (i = 0; i < nLine; i++)
	{
		convertBuffer(dataBuf, dwPatch[i], ndataLen);

		if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array[i], ndataLen, dataBuf) != TRUE)
		{
			if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array[i], ndataLen, dataBuf) != TRUE)
			{
				return FALSE;
			}
		}
	}

	DWORD dwAddress = 0x00010EA0;
	DWORD dwPatch2[5] = { 0x20006014, 0xBD706010, 0x00011178, 0x40021000, 0x40021400 };
	// 4Byte X 5 Data = 20 Byte
	int nConvertDataLen = 20;
	convertBuffer(dataBuf, dwPatch2, nConvertDataLen);
	if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddress, nConvertDataLen, dataBuf) != TRUE)
	{
		if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddress, nConvertDataLen, dataBuf) != TRUE)
		{
			return FALSE;
		}
	}

	nSlaveAddress = 0x70;
	wRegAddr = 0x000E;	wRegData[0] = 0x0076;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

	nSlaveAddress = 0x74;
	wRegAddr = 0x000E;	wRegData[0] = 0x0072;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
	wRegAddr = 0x005F;	wRegData[0] = 0x04A0;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

	DWORD dwAddr_Array2[2] = { 0x000100A0, 0x00010120 };
	DWORD dwPatch3[2][32] = { { 0x00340001, 0x000100DD, 0x9CB05C2A, 0xAED90820, 0x00030057, 0x00A001B9, 0x000100A0, 0x4770BA40, 0x4770BA40, 0x4770BAC0, 0x4770BAC0, 0x0030EA4F, 0x00004770, 0x0030EA4F, 0x00004770, 0x4A0C480A, 0xF8906800, 0xF02112A0, 0x1DC9010F, 0x01F0F021, 0xB2C93150, 0x12A0F8A0, 0x68004804, 0x60116801, 0x60014904, 0x00004770, 0x00016D1C, 0x00015024, 0x00010170, 0x00010119, 0x4812B570, 0x47806800},
	{ 0x6A414811, 0xF2424A11, 0x0E894468, 0xF2476014, 0x60135331, 0x3280F8D0, 0x234AF361, 0x3280F8C0, 0x3290F8D0, 0xF365088D, 0xF8C0234A, 0x090B3290, 0x1270F8D0, 0x214AF363, 0x1270F8C0, 0x20006014, 0xBD706010, 0x00010170, 0x40021000, 0x40021400} };

	// 4Byte X 32 Data = 128 Byte
	nConvertDataLen = 128;
	convertBuffer(dataBuf, dwPatch3[0], nConvertDataLen);
	if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array2[0], nConvertDataLen, dataBuf) != TRUE)
	{
		if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array2[0], nConvertDataLen, dataBuf) != TRUE)
		{
			return FALSE;
		}
	}

	// 4Byte X 20 Data = 80 Byte
	nConvertDataLen = 80;
	convertBuffer(dataBuf, dwPatch3[1], nConvertDataLen);
	if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array2[1], nConvertDataLen, dataBuf) != TRUE)
	{
		if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlaveAddress << 1, naddrLen, dwAddr_Array2[1], nConvertDataLen, dataBuf) != TRUE)
		{
			return FALSE;
		}
	}

	nSlaveAddress = 0x74;
	wRegAddr = 0x000E;	wRegData[0] = 0x0076;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

	return TRUE;
}
UINT	CCheetahBdCnt::Standby_to_Active_Transition(UINT nUsbID, UINT nSite, int nPatch)
{
	DWORD wRegData[5];
	DWORD wRegAddr;
	DWORD dwData;

	int nSlave[2] = { 0x70, 0x74 };
	int nSlaveAddress = 0x00;

	//Standby to Active Transition
	for (int i = 0; i < 2; i++)
	{
		nSlaveAddress = nSlave[i];
		ListOut("[%d] VCM Init - Standby to Active Transition-1 (%02X)", i, nSlaveAddress);

		if (nSlaveAddress == 0x70)	//0x70
		{
			wRegAddr = 0x0006;	wRegData[0] = 0x0FFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}
		else if (nSlaveAddress == 0x74) //0x74
		{
			wRegAddr = 0x0006;	wRegData[0] = 0x0C00;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		}
		wRegAddr = 0x0007;	wRegData[0] = 0xFFFF;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }

		Sleep(100);	//Sleep 5ms

		// Wait until R0x0009 == 0x0147
		// 
		// Without Patch
		// 0bit = 1, 1bit = 1, 2bit = 1, 6bit = 1, 8bit = 0
		// >> 0000 0000 0100 0111 => 0x0047
		//	     12	  8    4    0
		// 
		// With Patch
		// 0bit = 1, 1bit = 1, 2bit = 1, 6bit = 1, 8bit = 1
		// >> 0000 0001 0100 0111 => 0x0147
		//	     12	  8    4    0

		int nMatch = 0x0047;
		if (nPatch == TRUE) nMatch = 0x0147;
		ListOut("Patch : %d / Match = 0x%04X", nPatch, nMatch);

		int nTry_count = 10;
		for (int cnt = 0; cnt <= nTry_count; cnt++)
		{
			//			if (cnt == nTry_count) { ListOut("0x0009 Read Check - FAIL (Over Count)");	break; }
			if (cnt == nTry_count) break;
			wRegAddr = 0x0009;

			dwData = I2cRead(BIT16_BIT16, nSlaveAddress, wRegAddr);
			if (dwData == -1) { ListOut("0x0009 Read - FAIL");	return FALSE; }
			ListOut("I2C Read (%04X / %04X)", wRegAddr, dwData);
			dwData = dwData & 0x00FF;
			if (nPatch == TRUE) dwData = dwData & 0x0FFF;
			ListOut("Read Data (%04X)", dwData);
			if (dwData == nMatch) { ListOut("Check OK!!"); break; }
			Sleep(10);
		}
	}

	for (int i = 0; i < 2; i++)
	{
		nSlaveAddress = nSlave[i];
		ListOut("[%d] VCM Init - Standby to Active Transition-2 (%02X)", i, nSlaveAddress);
		wRegAddr = 0x0008;	wRegData[0] = 0x0001;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
		wRegAddr = 0x0108;	wRegData[0] = 0x0000;	if (I2cWrite(BIT16_BIT16, nSlaveAddress, wRegAddr, wRegData[0]) != TRUE) { ListOut("I2C Fail (%04X / %04X)", wRegAddr, wRegData[0]); return FALSE; }
	}

	return TRUE;
}

UINT	CCheetahBdCnt::VCM_Init(UINT nUsbID, UINT nSite, int nPatch)
{
	//if (!ReadDeviceID(nUsbID, nSite))
	//{
	//	m_pPfMemory->SetLog(nSite, "ReadDeviceID Fail");
	//	return FALSE;
	//}
	nPatch = FALSE;
	if (!Standby_Configuration(nUsbID, nSite))
	{
		ListOut("VCM Init - Standby_Configuration FAIL");
		return FALSE;
	}

	if (nPatch == TRUE)
	{
		if (!Patch(nUsbID, nSite))
		{
			ListOut("VCM Init - Patch FAIL");
			return FALSE;
		}
	}
	DWORD wRegData[5];
	wRegData[0] = 0x0003;
	int nSlave[2] = { 0x70, 0x74 };

	if (!I2cWrite(BIT16_BIT16, nSlave[0], 0x0107, wRegData[0])) { ListOut("I2C Fail 0x0107 / 0x0003)"); return FALSE; }
	if (!I2cWrite(BIT16_BIT16, nSlave[1], 0x0107, wRegData[0])) { ListOut("I2C Fail 0x0107 / 0x0003)"); return FALSE; }

	if (!Standby_to_Active_Transition(nUsbID, nSite, nPatch))
	{
		ListOut("VCM Init - Standby_to_Active_Transition FAIL");
		return FALSE;
	}

	ListOut("[ VCM Register Set ] Sequence - PASS");
	return TRUE;
}
UINT	CCheetahBdCnt::VCM_Move(UINT nUsbID, UINT nSite, UINT nSlave, UINT nDAC)
{
	BYTE buf[8];

	buf[0] = (nDAC >> 8) & 0xff;
	buf[1] = nDAC & 0xff;
	if (CHT_I2C_SYS_Write(gnDeviceIndex, nSlave, 2, 0x0034, 2, buf) != TRUE)
	{
		ListOut("[ VCM Move (B3 0x0035) to %04X ] Sequence - FAIL", nDAC);
		return FALSE;
	}
	int16_t nOrg = nDAC;
	if (nDAC & 0x0400) {
		nOrg |= 0xF800;
	}
	ListOut("[ VCM Move to %d ] Sequence - PASS", nOrg);
	return TRUE;
}
UINT	CCheetahBdCnt::VCM_Max(UINT nUsbID, UINT nSite, UINT nSlave)
{
	if (!VCM_Move(nUsbID, nSite, nSlave, 2047))
	{
		ListOut("[ VCM Move to Max ] Sequence - FAIL");
		return FALSE;
	}
	ListOut("[ VCM Move to Max ] Sequence - PASS");

	return TRUE;
}
UINT	CCheetahBdCnt::VCM_Min(UINT nUsbID, UINT nSite, UINT nSlave)
{
	if (!VCM_Move(nUsbID, nSite, nSlave, 0))
	{
		ListOut("[ VCM Move to Min ] Sequence - FAIL");
		return FALSE;
	}
	ListOut("[ VCM Move to Min ] Sequence - PASS");

	return TRUE;
}
int		CCheetahBdCnt::SeqRegisterSetVector(std::vector<regCommandSet> vList) {

	return 0;
}


int	CCheetahBdCnt::SeqGetDataGIS(LPSTR strRegSection, BYTE* btDatabuf)
{
	FILE* fp;
	int		i, nSensorType, nTemp, nI2cReadChk = 0;
	char	strFilePath[MAX_PATH * 10] = { 0 };
	char	strIniFile[MAX_PATH * 10] = { 0 };
	char	strRegCommand[3072] = { 0 };
	char	strRegSectionCmp[SINGLE_COMMAND * 10] = { 0 };
	char	strTempCmd[SINGLE_COMMAND * 10] = { 0 };
	char	strTempData[SINGLE_COMMAND * 10] = { 0 };
	BOOL	bCmdWriteStart = FALSE;
	BOOL	bRdCheck = FALSE;
	int		iLength = 0;

	nSensorType = gnCurrentSensorNo;

	strcpy_s(strIniFile, "GIS_Info");
	sprintf_s(strFilePath, "%s\\Ref\\%s\\%s.ini", gRootDir, gSensorName.Sensor_Unit[nSensorType].szSensorName, strIniFile);

	if (fopen_s(&fp, strFilePath, "r"))
	{
		ListOut("Fail : No ini.File in Folder");
		return -1;
	}

	memset(strRegCommand, 0, sizeof(strRegCommand));
	while (fgets(strRegCommand, 3072, fp))
	{
		memset(strRegSectionCmp, 0, sizeof(strRegSectionCmp));
		sscanf_s(strRegCommand, "%[^\n]", strRegSectionCmp, sizeof(strRegSectionCmp));

		if (0 == strcmp(strRegSection, strRegSectionCmp))
		{
			if (bCmdWriteStart == FALSE)
			{
				//ListOut(" - SeqGetDataGIS : %s", strRegSectionCmp);
				bCmdWriteStart = TRUE;
			}
		}
		else if (bCmdWriteStart && 0 == strcmp("[END]", strRegSectionCmp))
		{
			// End Register Set
			//ListOut(" - SeqGetDataGIS : [END] of %s", strRegSection);
			fclose(fp);
			bCmdWriteStart = FALSE;
			break;
		}

		if (bCmdWriteStart)
		{
			for (i = 0; i < 4; i++)
				strRegCommand[i] = toupper(strRegCommand[i]);	// Make Upper Spelling

			// Command Write to Sensor by I2C Write Function
			if (strRegCommand[0] == '0' && strRegCommand[1] == 'X')
			{
				char* pHex = strRegCommand + 2;
				char* pEnd = pHex + strlen(pHex) - 1;

				while (pEnd > pHex && isspace((unsigned char)*pEnd)) {
					*pEnd-- = '\0';
				}

				int iHexlen = strlen(pHex);
				if (iHexlen % 2 != 0) {
					ListOut("잘못된 16진수 길이: %s\n", pHex);
					continue;
				}

				// 2글자씩 잘라서 byte로 변환
				for (int i = 0; i < iHexlen; i += 2) {
					char byteStr[3] = { pHex[i], pHex[i + 1], '\0' };
					uint8_t byte = (uint8_t)strtoul(byteStr, NULL, 16);

					btDatabuf[iLength++] = byte;
				}
			
			}
			memset(strRegCommand, 0, sizeof(strRegCommand));
		}
	}

	fclose(fp);
	
	return TRUE;
}


int		CCheetahBdCnt::AutoExposure(int nMode, BOOL bDebugMode, int nAgingNo)
{
	int nRetVal = TRUE;
	int nMultiplyX = 0;
	DWORD dwXsize = 0;
	unsigned char buf[1024];
	char strType[32];

	AutoExposureParameters param;
	if (nMode == 0) {
		sprintf_s(strType, "D50");
		param.modeOfExposure = AutoExposureParameters::CHT_AE_Planar;
	}
	else if (nMode == 1) {
		sprintf_s(strType, "SFR");
		param.modeOfExposure = AutoExposureParameters::CHT_AE_SFR;
	}
	else if (nMode == 2) {
		sprintf_s(strType, "Colli");
		param.modeOfExposure = AutoExposureParameters::CHT_AE_Collimator;
	}
	gClsCheetahBdCnt.m_aeLastMode = nMode;

	if (gClsCheetahBdCnt.GetDataFormat() == 8)			nMultiplyX = 1;		// YUV
	else if (gClsCheetahBdCnt.GetDataFormat() == 10)	nMultiplyX = 2;		// 8bit
	else if (gClsCheetahBdCnt.GetDataFormat() == 12)	nMultiplyX = 2;		// 10-12bit
	dwXsize = nMultiplyX * gClsCheetahBdCnt.GetSizeX();
	param.dwImgSize = dwXsize * (gClsCheetahBdCnt.GetSizeY() + gClsCheetahBdCnt.GetSizeOffsetTop() + gClsCheetahBdCnt.GetSizeOffsetBtm());
	param.DebugMode = bDebugMode;

	param.cfaOrder = gClsCheetahBdCnt.GetOutMode();    //
	param.pxlBitCount = gClsCheetahBdCnt.GetDataFormat();
	param.roiSizeX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_WIDTH", gClsCheetahBdCnt.GetSizeX(), nAgingNo);
	param.roiStartX = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_STARTX", 0, nAgingNo);
	param.roiSizeY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_HEIGHT", gClsCheetahBdCnt.GetSizeY(), nAgingNo);
	param.roiStartY = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_ROI_STARTY", 0, nAgingNo);
	param.imgSizeY = gClsCheetahBdCnt.GetSizeY();
	param.imgSizeX = gClsCheetahBdCnt.GetSizeX();
	param.BlankFrameCount = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BlankFrameCount", 1, nAgingNo);
	param.targetBrightness_Min = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BrightnessLower", 760, nAgingNo);
	param.targetBrightness_Max = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_BrightnessUpper", 780, nAgingNo);
	param.pllMclk = uint32_t(gClsCheetahBdCnt.GetMCLKVal() * 1000000.0); //currently setting mclk frequency by Hz
	param.ExposureTimeStart = HVS_Header_Read_Float("SENSOR_SET", "HVS_SENSOR_AE_PreviousTime", 1, nAgingNo);
	param.nDataFormat = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_DATA_BIT", 10, nAgingNo);
	param.n12bitMode = HVS_Header_Read_Int("SENSOR_SET", "HVS_SENSOR_AE_12bit_Mode", 0, nAgingNo);
	param.targetBrightness_100Rank = HVS_Header_Read_Float("SENSOR_SET", "HVS_SENSOR_AE_SfrAeRank100", 85, nAgingNo); //0 < value <100 
	if (param.targetBrightness_100Rank < 10)	param.targetBrightness_100Rank = 85;

	if (bDebugMode == TRUE) {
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
		ListOut("AutoExposure[%s] has OKAY! %.3fms -- %f//%f", strType, GetTimeFinish(startTime), param.ExposureTimeStart, lastTime);
		HVS_Header_Write_Float("SENSOR_SET", "HVS_SENSOR_AE_PreviousTime", lastTime, nAgingNo);
		if (CHT_I2C_SYS_Read(gnDeviceIndex, gClsCheetahBdCnt.GetSlaveAddr() << 1, 2, 0x14D, 3, buf)) {
			HVS_Header_Write_Int("SENSOR_SET", "HVS_SENSOR_AE_PreviousCode", (buf[0] << 16) | (buf[1] << 8) | (buf[2]), nAgingNo);
		}
	}
	else {
		ListOut("AutoExposure[%s] has FAIL! %.3fms -- %f//%f[%d]", strType, GetTimeFinish(startTime), param.ExposureTimeStart, lastTime, param.opStatus);
	}

	return nRetVal;
}