//
//  RegisterSetFileInterface.hpp
//  HVS_SDP_MASTER
//
//  Created by Kangcheol Shin on 3/4/24.
//

#ifndef RegisterSetFileInterface_hpp_ 
#define RegisterSetFileInterface_hpp_

#include <stdio.h>
#include <vector>
#include <memory>
#include <string>

enum IICmode {
    IICmode_A8D8 = 0,
    IICmode_A8D16,
    IICmode_A16D8,
    IICmode_A16D16,
    IICmode_Count,
};
#ifndef __COMMANDLIST__
#define __COMMANDLIST__

enum regCommandList : uint32_t {
    RSC_I2C_Speed,
    RSC_I2C_Write,
    RSC_I2C_ReadToLog,
    RSC_I2C_WrtBit,
    RSC_I2C_PollByte,
    RSC_I2C_PollBit,

    RSC_POWER,
    RSC_MCLK,
    RSC_GPIO,
    RSC_Sleep,
    RSC_Echo,
    RSC_SetRptEq,
    RSC_IgnoreFalseFlag,
    RSC_FrameTrigger,
};

enum RSC_I2CLine : int {
    RSC_I2CLine_SENSOR,     //sensor
    RSC_I2CLine_AD,        //internal DS160 repeater
};

struct regCommandSet {
    regCommandList nMode;
    union data
    {
        uint8_t buf[1024 * 8];
        struct {
            RSC_I2CLine nLine;
            int nSpeed; //1~10.
        }iicSpeed;
        struct {
            RSC_I2CLine nLine;
            uint8_t deviceID; //7bit
            uint32_t dataLength;
            uint8_t dataBuf[7168];
        }iicWrite;
        struct {
            RSC_I2CLine nLine;
            uint8_t deviceID; //7bit
            uint32_t addrLength;
            uint8_t addrBuf[7168];
            uint32_t dataLength;
        }iicRead;
        struct {
            RSC_I2CLine nLine;
            uint8_t deviceID; //7bit
            uint32_t startBit;
            uint32_t endBit;
            uint32_t addrLength;
            uint64_t addrData;
            uint32_t dataLength;
            uint64_t dataData;
        }iicWriteBit;
        struct {
            RSC_I2CLine nLine;
            uint8_t deviceID; //7bit
            uint32_t startBit;
            uint32_t endBit;
            uint32_t addrLength;
            uint64_t addrData;
            uint32_t dataLength;
            uint64_t dataData;
            uint32_t tryCount;
            double timeInterval;
        }iicPollingCheck;
        struct {
            int nPowerType; //0: IO, 1: powerboard 2:PLDO
            int nPowerPin;
            double voltage;
        }power;
        struct {
            int ioIndex; // -2: reset, -1: enable, 0~3: gpio, 4~7: os/ext_gpio
            int bHigh;
        }gpio;
        struct {
            int action;
            int source; //0: fixed, 1: programable osc
            double freq;
        }mclk;
        struct {
            int type;
            double time;
        }sleep;
        struct {
            int type;
            uint8_t slave; //only using for external ds160
            uint8_t eqValues[4];
        }ds160;

    }d;

};
#endif // __COMMANDLIST__

uint64_t MakeBitMask(int bitPosA, int bitPosB);
std::vector<std::string> GetAppNameList(std::string strContents);
std::vector<regCommandSet> ReadRegisterSetFile(std::string strRegisterFileContents, const char* strAppName, unsigned char uDefaultSlave, int nDefaultI2CMode, int BurstMode_FullyEnable);

#endif /* RegisterSetFileInterface */
