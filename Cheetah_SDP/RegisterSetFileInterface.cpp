//
//  CRegisterSetIniParser.cpp
//  HVS_SDP_MASTER
//
//  Created by Kangcheol Shin on 3/4/24.
//

// BLUEGRASS Camera Module EOL - Module test Initialization File format ERS
// Applied version: ver1.2 - 02/20/2025
// Applied date: 02/22/2025
// Applied by: KCSHIN@HVS


#ifdef _WINDOWS
//------- windows version -------

#ifndef STRING_COMPARE
#define STRING_COMPARE(strInput, strKeyword)    (_strnicmp(strInput.c_str(), strKeyword.c_str(), strKeyword.length()) == 0)
#endif // !STRING_COMPARE
//------- macOS version -------
#endif // _WINDOWS
#ifndef MAX
#define MAX(a , b)  ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a , b)  ((a) < (b) ? (a) : (b))
#endif

#include "RegisterSetFileInterface.hpp"
#include <algorithm>
#include <string>
#include <stddef.h>
#include <stdint.h>

std::vector<std::string> GetAppNameList(std::string strContents) {
    size_t nStringSize = strContents.length();
    size_t nStringCursor = 0;
    std::vector<std::string> strAppNames;
    const char strTokenOpen = '[';
    const char strTokenClose = ']';

    while (nStringSize > nStringCursor)
    {
        size_t nLinefeed = strContents.find('\n', nStringCursor);
        if (nLinefeed == size_t(-1))    break;
        std::string strLineText = strContents.substr(nStringCursor, nLinefeed - nStringCursor + 1);
        nStringCursor = nLinefeed + 1;
        strLineText.erase(strLineText.find_last_not_of(" \n\r\t") + 1);
        if (strLineText.length() < 3)    continue;

        if (strLineText.at(0) == strTokenOpen && *(strLineText.end() - 1) == strTokenClose)
        {
            //skip the reserved keywords!
//            if (strLineText.compare("[HVS_HW]") == 0)                    continue;
//            else if (strLineText.compare("[SENSOR_SET]") == 0)           continue;
//            else if (strLineText.compare("[OS_TEST]") == 0)              continue;
            if (strLineText.compare("[END]") == 0)                  continue;
            //            else if (strLineText.compare("[CurrentMeasure]") == 0)       continue;
            //            else if (strLineText.compare("[AGING_SET]") == 0)            continue;
            //            else if (strLineText.compare("[STANDBY_SET]") == 0)          continue;
            //            else if (strLineText.compare("[REGISTER_KEY]") == 0)         continue;
            strAppNames.push_back(strLineText);
        }
    }
    return strAppNames;
}
uint64_t MakeBitMask(int bitPosA, int bitPosB) {
    uint64_t retVal = 0;
    int startBit = MIN(bitPosA, bitPosB);
    int endBit = MAX(bitPosA, bitPosB);
    for (int i = startBit; i <= endBit; i++) {
        retVal |= uint64_t(uint64_t(1) << i);
    }
    return retVal;
}
std::vector<std::string> stringTokenize(std::string strTarget) {
    std::vector<std::string> retVal;
    if (strTarget.empty())   return retVal;

    static const char* delimterOnLine = " \t,_=";
    uint64_t tokenStart = 0, tokenEnd = 0;
    while (1) {
        tokenStart = strTarget.find_first_not_of(delimterOnLine, tokenEnd);
        tokenEnd = strTarget.find_first_of(delimterOnLine, tokenStart);
        if (tokenStart == uint64_t(-1))      break;
        if (tokenEnd == uint64_t(-1))       tokenEnd = strTarget.length();
        auto strToken = strTarget.substr(tokenStart, tokenEnd - tokenStart);
        if (strToken.length() > 0)       retVal.push_back(strToken);
    }
    return retVal;
}
std::vector<regCommandSet> ReadRegisterSetFile(std::string strRegisterFileContents, const char* strAppName, unsigned char uDefaultSlave, int nDefaultI2CMode, int BurstMode_FullyEnable) 
{
    //ABC ERS listed keywords.
    static const std::string strKeyword_END = "[end]";
    static const std::string strKeyword_Version = "version";
    static const std::string strKeyword_listout = "echo";
    static const std::string strKeyword_POWER1 = "spwr";
    static const std::string strKeyword_POWER2 = "ldoen";
    static const std::string strKeyword_Mclk = "mclk";
    static const std::string strKeyword_IoLevel = "io";
    static const std::string strKeyword_RESET = "reset";
    static const std::string strKeyword_Enb = "enb";
    static const std::string strKeyword_sleep = "sleep";
    static const std::string strKeyword_I2C_Speed = "i2ccs";
    static const std::string strKeyword_I2C_Mode = "i2cmode";
    static const std::string strKeyword_I2C_A8D8 = "a8d8";
    static const std::string strKeyword_I2C_A8D16 = "a8d16";
    static const std::string strKeyword_I2C_A16D8 = "a16d8";
    static const std::string strKeyword_I2C_A16D16 = "a16d16";
    static const std::string strKeyword_I2C_SlaveAddr = "slave";
    static const std::string strKeyword_I2C_Write = "0x";
    static const std::string strKeyword_I2C_RdCheck = "rdcheck";
    static const std::string strKeyword_I2C_RdByteM = "RdByteM";
    static const std::string strKeyword_I2C_RdByte = "RdByte";
    static const std::string strKeyword_I2C_RdBitM = "RdBitM";
    static const std::string strKeyword_I2C_RdBit = "RdBit";
    static const std::string strKeyword_I2C_WrtByte = "WrtByte";
    static const std::string strKeyword_I2C_WrtBit = "WrtBit";
    static const std::string strKeyword_I2C_PollByte = "PollByte";
    static const std::string strKeyword_I2C_PollBit = "PollBit";

    static const std::string strKeyword_sleep_settimestamp = "TimeStamp";
    static const std::string strKeyword_sleep_TimeStampSleep = "TSSleep";

    //ABC ERS unlisted keywords, but HVS used keywords.
    static const std::string strKeyword_I2C_Bulk = "bulk";
    static const std::string strKeyword_psleep = "psleep";
    static const std::string strKeyword_GPIO = "gpio";
    static const std::string strKeyword_I2C_INDP_WRITE = "INDP";
    static const std::string strKeyword_I2C_EXDP_WRITE = "EXDP";
    static const std::string strKeyword_I2C_EXDP_SLAVE = "EXDS160SLAVE";
    static const std::string strKeyword_ignorefalse = "ignorefalse";
    static const char* delimetersOnLine = "\t ,_=";
    const int AddrLengths[] = { 1, 1, 2, 2 };
    const int DataLengths[] = { 1, 2, 1, 2 };

    std::vector<regCommandSet> vRegCodes;
    int nI2CMode = nDefaultI2CMode;
    unsigned char uSlave = uDefaultSlave;
    unsigned char uExDs160Slave = 0x18;
    int bDomainStatus = 0;
    size_t nPosStart = strRegisterFileContents.find(strAppName, 0);
    if (nPosStart == size_t(-1))    return vRegCodes;
    if (nPosStart == 0)  bDomainStatus = 1;
    size_t nPosFinish = strRegisterFileContents.length();
    if (nPosFinish - nPosStart < strlen(strAppName) + 3)        return vRegCodes;

    size_t nStringSize = strRegisterFileContents.length();
    size_t nStringCursor = 0;
    if (strAppName == nullptr) {
        bDomainStatus = 1;
    }
    else if (strcmp(strAppName, "") == 0) {
        bDomainStatus = 1;
    }

    uint32_t burstMergeLastAddress = 0;
    regCommandSet burstMergeCommand;
    burstMergeCommand.nMode = RSC_I2C_Write;
    burstMergeCommand.d.iicWrite.nLine = RSC_I2CLine_SENSOR;
    burstMergeCommand.d.iicWrite.deviceID = uDefaultSlave;
    burstMergeCommand.d.iicWrite.dataLength = 0;
    memset(burstMergeCommand.d.iicWrite.dataBuf, 0x00, sizeof(burstMergeCommand.d.iicWrite.dataBuf));

    auto ldfunc_addMergedCommand = [&]() {
        if (burstMergeCommand.d.iicWrite.dataLength < 1)    
            return;

        vRegCodes.push_back(burstMergeCommand);
        burstMergeCommand.d.iicWrite.dataLength = 0;
        memset(burstMergeCommand.d.iicWrite.dataBuf, 0x00, sizeof(burstMergeCommand.d.iicWrite.dataBuf));
        };

    while (nStringSize > nStringCursor) 
    {
        size_t nLinefeed = strRegisterFileContents.find('\n', nStringCursor);
        if (nLinefeed == size_t(-1))    break;
        std::string strLineBuffer0 = strRegisterFileContents.substr(nStringCursor, nLinefeed - nStringCursor + 1);
        nStringCursor = nLinefeed + 1;

        size_t nPos = strLineBuffer0.find_first_of("//", 0);
        if (nPos != size_t(-1))        strLineBuffer0 = strLineBuffer0.erase(nPos);
        strLineBuffer0.erase(strLineBuffer0.find_last_not_of(" \n\r\t") + 1);
        if (strLineBuffer0.length() < 3)    continue;

        if (bDomainStatus) 
        {
            if (STRING_COMPARE(strLineBuffer0, strKeyword_END)) 
            {
                ldfunc_addMergedCommand();
                bDomainStatus = 0;
                break;
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_Version)) 
            {
                // version 1.1.1
                ldfunc_addMergedCommand();

                auto first_end = strLineBuffer0.find_first_of(delimetersOnLine, 0);
                auto second_start = strLineBuffer0.find_first_not_of(delimetersOnLine, first_end);
                auto strLogging = "VERSION: " + strLineBuffer0.substr(second_start);

                regCommandSet s;
                s.nMode = RSC_Echo;
                memcpy(s.d.buf, strLogging.c_str(), MIN(size_t(strLogging.length()), size_t(sizeof(s.d.buf) - 4)));
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_listout)) 
            {
                // echo start register setting..
                ldfunc_addMergedCommand();

                auto first_end = strLineBuffer0.find_first_of(delimetersOnLine, 0);
                auto second_start = strLineBuffer0.find_first_not_of(delimetersOnLine, first_end);
                auto strLogging = strLineBuffer0.substr(second_start);

                regCommandSet s;
                s.nMode = RSC_Echo;
                memset(s.d.buf, 0, sizeof(s.d.buf));
                memcpy(s.d.buf, strLogging.c_str(), MIN(size_t(strLogging.length()), size_t(sizeof(s.d.buf) - 4)));
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_POWER1)) 
            {
                //spwr 0 1.8
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                auto pwrCH = strtoul(vToken[1].c_str(), nullptr, 10);
                auto voltage = strtof(vToken[2].c_str(), nullptr);
                regCommandSet s;
                s.nMode = RSC_POWER;
                auto& v = s.d.power;
                v.nPowerPin = uint32_t(pwrCH);
                v.voltage = voltage;
                v.nPowerType = 1;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_POWER2)) 
            {
                //LDOEN 0 1.8
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                auto pwrCH = strtoul(vToken[1].c_str(), nullptr, 10);
                auto voltage = strtof(vToken[2].c_str(), nullptr);
                regCommandSet s;
                s.nMode = RSC_POWER;
                auto& v = s.d.power;
                v.nPowerPin = uint32_t(pwrCH);
                v.voltage = voltage;
                v.nPowerType = 2;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_Mclk)) 
            {
                //mclk 24.0
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() != 2)    continue;
                regCommandSet s;
                s.nMode = RSC_MCLK;
                auto& v = s.d.mclk;

                //if (vToken.size() == 3) {
                //    if (vToken[1].compare("on") == 0) {
                //        v.action = 2;
                //    }
                //    else if (vToken[1].compare("off") == 0) {
                //        v.action = 0;
                //    }
                //    else if (vToken[1].compare("fix") == 0) {
                //        v.action = 1;
                //        v.source = 0;
                //    }
                //}

                v.action = 1;
                v.source = 1;
                v.freq = strtof(vToken[1].c_str(), nullptr);

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_IoLevel)) 
            {
                // io 1.85
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto voltage = strtof(vToken[1].c_str(), nullptr);

                regCommandSet s;
                s.nMode = RSC_POWER;
                auto& v = s.d.power;
                v.voltage = voltage;
                v.nPowerType = 0;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_GPIO)) 
            {
                //gpio 0 1
                //gpio0 1
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                uint64_t nIoNo = 0;
                uint64_t bHigh = 0;

                if (vToken.size() == 2) {
                    auto pinIndex = vToken[0].substr(vToken[0].find_first_of("0123456789"), vToken[0].length());
                    nIoNo = strtoul(pinIndex.c_str(), nullptr, 10);
                    bHigh = strtoul(vToken[1].c_str(), nullptr, 10);
                }
                if (vToken.size() == 3) {
                    nIoNo = strtoul(vToken[1].c_str(), nullptr, 10);
                    bHigh = strtoul(vToken[2].c_str(), nullptr, 10);
                }
                regCommandSet s;
                s.nMode = RSC_GPIO;
                auto& v = s.d.gpio;
                v.ioIndex = uint32_t(nIoNo);
                v.bHigh = uint32_t(bHigh);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_RESET)) 
            {
                //Reset 1
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto bHigh = strtoul(vToken[1].c_str(), nullptr, 10);
                regCommandSet s;
                s.nMode = RSC_GPIO;
                auto& v = s.d.gpio;
                v.ioIndex = -2;
                v.bHigh = uint32_t(bHigh);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_Enb)) 
            {
                //Enb 1
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto bHigh = strtoul(vToken[1].c_str(), nullptr, 10);
                regCommandSet s;
                s.nMode = RSC_GPIO;
                auto& v = s.d.gpio;
                v.ioIndex = -1;
                v.bHigh = uint32_t(bHigh);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_sleep)) 
            {
                //Sleep 10.1
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto dataVal = strtod(vToken[1].c_str(), nullptr);

                regCommandSet s;
                s.nMode = RSC_Sleep;
                auto& v = s.d.sleep;
                v.type = 0;
                v.time = dataVal;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_psleep)) 
            {
                //usleep 100.0
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto dataVal = strtod(vToken[1].c_str(), nullptr);

                regCommandSet s;
                s.nMode = RSC_Sleep;
                auto& v = s.d.sleep;
                v.type = 1;
                v.time = dataVal;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_Speed)) 
            {
                //i2ccs 4
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto speed = strtoul(vToken[1].c_str(), nullptr, 10);
                regCommandSet s;
                s.nMode = RSC_I2C_Speed;
                auto& v = s.d.iicSpeed;
                v.nLine = RSC_I2CLine_SENSOR;
                v.nSpeed = uint32_t(speed);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_Mode)) 
            {
                //i2cmode 2
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                nI2CMode = strtoul(vToken[1].c_str(), nullptr, 10) & 3;
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_A8D8)) 
            {
                //a8d8 0x12 0x12
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                const auto i2c_mode = IICmode_A8D8; //nI2CMode
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.deviceID = uSlave;
                v.nLine = RSC_I2CLine_SENSOR;
                v.dataLength = lenAddr + lenData;

                int i = 0;
                if ((i2c_mode & 1) == 0) {
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                if ((i2c_mode & 2) == 0) {
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_A8D16)) 
            {
                //a8d16 0x12 0x1234
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                const auto i2c_mode = IICmode_A8D16; //nI2CMode
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.deviceID = uSlave;
                v.nLine = RSC_I2CLine_SENSOR;
                v.dataLength = lenAddr + lenData;
                int i = 0;
                if ((i2c_mode & 1) == 0) {
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                if ((i2c_mode & 2) == 0) {
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_A16D8)) 
            {
                //a16d8 0x1234 0x12
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                const auto i2c_mode = IICmode_A16D8; //nI2CMode
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.deviceID = uSlave;
                v.nLine = RSC_I2CLine_SENSOR;
                v.dataLength = lenAddr + lenData;
                int i = 0;
                if ((i2c_mode & 1) == 0) {
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                if ((i2c_mode & 2) == 0) {
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_A16D16)) 
            {
                //a16d16 0x1234 0x1234
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                const auto i2c_mode = IICmode_A16D16; //nI2CMode
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.deviceID = uSlave;
                v.nLine = RSC_I2CLine_SENSOR;
                v.dataLength = lenAddr + lenData;
                int i = 0;
                if ((i2c_mode & 1) == 0) {
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                if ((i2c_mode & 2) == 0) {
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                else {
                    v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_SlaveAddr)) 
            {
                //slave 0x10
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                uSlave = strtoul(vToken[1].c_str(), nullptr, 16) & 0x7f;
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_Write)) 
            {
                //0x0100 0x01
                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                const auto i2c_mode = nI2CMode;
                auto addrVal = strtoul(vToken[0].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];

                if (BurstMode_FullyEnable) 
                {
                    if ((burstMergeCommand.d.iicWrite.dataLength > 1) && (burstMergeCommand.d.iicWrite.dataLength < 250) && (burstMergeLastAddress + lenData == addrVal)) 
                    { 
                        // append
                        if (lenData == 1) 
                            burstMergeCommand.d.iicWrite.dataBuf[burstMergeCommand.d.iicWrite.dataLength++] = dataVal & 0xff;
                        else 
                        {
                            burstMergeCommand.d.iicWrite.dataBuf[burstMergeCommand.d.iicWrite.dataLength++] = (dataVal >> 8) & 0xff;
                            burstMergeCommand.d.iicWrite.dataBuf[burstMergeCommand.d.iicWrite.dataLength++] = dataVal & 0xff;
                        }
                        burstMergeLastAddress = addrVal;
                    }
                    else 
                    { 
                        // start or restart
                        ldfunc_addMergedCommand();
                        regCommandSet& s = burstMergeCommand;
                        s.nMode = RSC_I2C_Write;
                        auto& v = s.d.iicWrite;
                        v.deviceID = uSlave;
                        v.nLine = RSC_I2CLine_SENSOR;
                        v.dataLength = lenAddr + lenData;
                        int i = 0;

                        if (lenAddr == 1)
                            v.dataBuf[i++] = addrVal & 0xff;
                        else 
                        {
                            v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                            v.dataBuf[i++] = addrVal & 0xff;
                        }
                        if (lenData == 1)
                            v.dataBuf[i++] = dataVal & 0xff;
                        else 
                        {
                            v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                            v.dataBuf[i++] = dataVal & 0xff;
                        }
                        burstMergeLastAddress = addrVal;
                    }
                }
                else 
                {
                    regCommandSet s;
                    s.nMode = RSC_I2C_Write;
                    auto& v = s.d.iicWrite;
                    v.deviceID = uSlave;
                    v.nLine = RSC_I2CLine_SENSOR;
                    v.dataLength = lenAddr + lenData;
                    int i = 0;
                    if (lenAddr == 1) {
                        v.dataBuf[i++] = addrVal & 0xff;
                    }
                    else {
                        v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                        v.dataBuf[i++] = addrVal & 0xff;
                    }
                    if (lenData == 1) {
                        v.dataBuf[i++] = dataVal & 0xff;
                    }
                    else {
                        v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                        v.dataBuf[i++] = dataVal & 0xff;
                    }
                    vRegCodes.push_back(s);
                }
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_Bulk)) 
            {
                //bulk 5 0x01 0x02 0x03 0x04 0x05
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                auto dataSize = strtoul(vToken[1].c_str(), nullptr, 10);
                dataSize = MIN((unsigned long)(vToken.size() - 2), dataSize);

                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.deviceID = uSlave;
                v.nLine = RSC_I2CLine_SENSOR;
                v.dataLength = uint32_t(dataSize);
                for (uint32_t i = 0; i < dataSize; i++) {
                    v.dataBuf[i] = strtoul(vToken[i + 2].c_str(), nullptr, 16) & 0xff;
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_RdCheck)) 
            {
                //RDCHECK 0x1303=0x04, 100 --> under 1.1
                //RDCHECK 0x1303=0x04, 100 10  --> over 1.2
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 4)    
                    continue;
                const auto i2c_mode = nI2CMode;
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataData = strtoul(vToken[2].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken[3].c_str(), nullptr, 10);

                auto timeInterval = (vToken.size() < 5) ? 1 : strtoul(vToken[4].c_str(), nullptr, 10);
                regCommandSet s;
                s.nMode = RSC_I2C_PollByte;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.startBit = 0;
                v.endBit = 0;
                v.deviceID = uSlave;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = lenData;
                v.tryCount = uint32_t(countVal);
                v.timeInterval = timeInterval;
                v.dataData = dataData;

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_RdByteM)) 
            {
                //RDByteM 0x1307 0x01 0x01 1000 --> under v1.1
                //RDByteM 0x1307 0x01 0x01 1000 1 --> over v1.2
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 4)    continue;
                const auto i2c_mode = nI2CMode;
                auto& lenAddr = AddrLengths[i2c_mode];
                auto lenData = (vToken.size() - 3);

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken[3].c_str(), nullptr, 10);
                auto timeInterval = (vToken.size() < 6) ? 1 : strtoul(vToken[5].c_str(), nullptr, 10);

                regCommandSet s;
                s.nMode = RSC_I2C_PollByte;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = uint32_t(lenData);
                v.tryCount = uint32_t(countVal);
                v.timeInterval = timeInterval;
                v.dataData = 0;
                for (int i = 0; i < lenData; i++) {
                    v.dataData <<= 8;
                    v.dataData |= uint8_t(strtoul(vToken[i + 2].c_str(), nullptr, 16) & 0xff);
                }
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_RdByte)) 
            {
                //RDByte 0x1307 0x01 1000
                ldfunc_addMergedCommand();
                auto vToken = stringTokenize(strLineBuffer0);
                auto& lenAddr = AddrLengths[nI2CMode];
                auto& lenData = DataLengths[nI2CMode];
                if (vToken.size() < 1) {
                    continue;
                }
                else if (vToken.size() < 4) {
                    // RDByte 0x1307 1000
                    // RDByte 0x1307
                    auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                    regCommandSet s;
                    s.nMode = RSC_I2C_ReadToLog;
                    auto& v = s.d.iicRead;
                    v.nLine = RSC_I2CLine_SENSOR;
                    v.deviceID = uSlave;
                    v.addrLength = lenAddr;
                    v.dataLength = lenData;
                    for (int i = 0; i < lenAddr; i++) {
                        v.addrBuf[i] = (dataAddr >> ((lenAddr - i - 1) * 8)) & 0xff;
                    }
                    vRegCodes.push_back(s);
                }
                else /* if (vToken.size() > 4) */ {
                    // RDByte 0x1307 0x01 1000
                    auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                    auto dataData = strtoul(vToken[2].c_str(), nullptr, 16);
                    auto countVal = strtoul(vToken[3].c_str(), nullptr, 10);

                    regCommandSet s;
                    s.nMode = RSC_I2C_PollByte;
                    auto& v = s.d.iicPollingCheck;
                    v.nLine = RSC_I2CLine_SENSOR;
                    v.deviceID = uSlave;
                    v.startBit = 0;
                    v.endBit = 0;
                    v.addrLength = lenAddr;
                    v.addrData = dataAddr;
                    v.dataLength = lenData;
                    v.dataData = dataData;
                    v.tryCount = uint32_t(countVal);
                    v.timeInterval = 0;
                    vRegCodes.push_back(s);
                }
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_RdBitM)) 
            {
                // RDBitM 0x1307 [10:0] 0x01 0x01 1000  -> under v1.1
                // RDBitM 0x1307 [10:0] 0x01 0x01 1000 1 -> over v1.2
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 5)    continue;
                auto& lenAddr = AddrLengths[nI2CMode];
                auto lenData = vToken.size() - 4;

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken.back().c_str(), nullptr, 10);
                auto timeInterval = (vToken.size() < 7) ? 1 : strtoul(vToken[6].c_str(), nullptr, 10);
                uint32_t bitStart = 0;
                uint32_t bitFinish = 0;
                sscanf(vToken[2].c_str(), "[%d:%d]", &bitStart, &bitFinish);

                regCommandSet s;
                s.nMode = RSC_I2C_PollByte;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.startBit = bitStart;
                v.endBit = bitFinish;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = lenData;
                v.dataData = 0;
                for (int i = 0; i < lenData; i++) {
                    v.dataData <<= 8;
                    v.dataData |= (strtoul(vToken[i + 4].c_str(), nullptr, 16) & 0xff);
                }
                v.tryCount = uint32_t(countVal);
                v.timeInterval = timeInterval;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_RdBit)) 
            {
                // RDBit 0x1307 [1:0] 0x01 1000
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 5)    continue;
                auto& lenAddr = AddrLengths[nI2CMode];
                auto& lenData = DataLengths[nI2CMode];

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataData = strtoul(vToken[3].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken[4].c_str(), nullptr, 10);
                uint32_t bitStart = 0;
                uint32_t bitFinish = 0;
                sscanf(vToken[2].c_str(), "[%d:%d]", &bitStart, &bitFinish);
                regCommandSet s;
                s.nMode = RSC_I2C_PollByte;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.startBit = bitStart;
                v.endBit = bitFinish;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = lenData;
                v.dataData = dataData;
                v.tryCount = uint32_t(countVal);
                v.timeInterval = 0;
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_WrtByte)) 
            {
                // wrtbyte 0x0100 0x01
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 3)    continue;
                const auto i2c_mode = nI2CMode;
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                regCommandSet s;
                s.nMode = RSC_I2C_Write;
                auto& v = s.d.iicWrite;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.dataLength = lenAddr + lenData;
                int i = 0;
                if (lenAddr == 1) {
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                else if (lenAddr == 2) {
                    v.dataBuf[i++] = (addrVal >> 8) & 0xff;
                    v.dataBuf[i++] = addrVal & 0xff;
                }
                if (lenData == 1) {
                    v.dataBuf[i++] = dataVal & 0xff;
                }
                else if (lenData == 2) {
                    v.dataBuf[i++] = (dataVal >> 8) & 0xff;
                    v.dataBuf[i++] = dataVal & 0xff;
                }

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_WrtBit)) 
            {
                // wrtbit 0x0100 [1:0] 0x01
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 4)    continue;
                const auto i2c_mode = nI2CMode;
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];
                auto addrVal = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataVal = strtoul(vToken[2].c_str(), nullptr, 16);

                uint32_t bitStart = 0;
                uint32_t bitFinish = 0;
                sscanf(vToken[2].c_str(), "[%d:%d]", &bitStart, &bitFinish);

                regCommandSet s;
                s.nMode = RSC_I2C_WrtBit;
                auto& v = s.d.iicWriteBit;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.startBit = bitStart;
                v.endBit = bitFinish;
                v.addrLength = lenAddr;
                v.addrData = addrVal;
                v.dataLength = lenData;
                v.dataData = dataVal;

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_PollByte)) 
            {
                // PollByte 0x1307 0x01 1000 12
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 5)    continue;
                const auto i2c_mode = nI2CMode;
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataData = strtoul(vToken[2].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken[3].c_str(), nullptr, 10);
                auto interval = strtod(vToken[4].c_str(), nullptr);

                regCommandSet s;
                s.nMode = RSC_I2C_PollByte;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.startBit = 0;
                v.endBit = 0;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = lenData;
                v.dataData = dataData;
                v.tryCount = uint32_t(countVal);
                v.timeInterval = interval;

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_PollBit)) 
            {
                // PollBit 0x1307 [1:0] 0x01 1000 12
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 6)    continue;
                const auto i2c_mode = nI2CMode;
                auto& lenAddr = AddrLengths[i2c_mode];
                auto& lenData = DataLengths[i2c_mode];

                auto dataAddr = strtoul(vToken[1].c_str(), nullptr, 16);
                auto dataData = strtoul(vToken[3].c_str(), nullptr, 16);
                auto countVal = strtoul(vToken[4].c_str(), nullptr, 10);
                auto interval = strtod(vToken[5].c_str(), nullptr);
                uint32_t bitStart = 0;
                uint32_t bitFinish = 0;
                sscanf(vToken[2].c_str(), "[%d:%d]", &bitStart, &bitFinish);
                regCommandSet s;
                s.nMode = RSC_I2C_PollBit;
                auto& v = s.d.iicPollingCheck;
                v.nLine = RSC_I2CLine_SENSOR;
                v.deviceID = uSlave;
                v.startBit = bitStart;
                v.endBit = bitFinish;
                v.addrLength = lenAddr;
                v.addrData = dataAddr;
                v.dataLength = lenData;
                v.dataData = dataData;
                v.tryCount = uint32_t(countVal);
                v.timeInterval = interval;

                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_INDP_WRITE)) 
            {
                //INDP 0x10 0x10 0x10
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 4)    continue;

                regCommandSet s;
                s.nMode = RSC_SetRptEq;
                auto& v = s.d.ds160;
                v.type = 0;
                v.eqValues[0] = static_cast<uint8_t>(strtoul(vToken[1].c_str(), nullptr, 16) & 0xff);
                v.eqValues[1] = static_cast<uint8_t>(strtoul(vToken[2].c_str(), nullptr, 16) & 0xff);
                v.eqValues[2] = static_cast<uint8_t>(strtoul(vToken[3].c_str(), nullptr, 16) & 0xff);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_EXDP_WRITE)) 
            {
                //EXDP 0x10 0x10 0x10
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 4)    continue;
                regCommandSet s;
                s.nMode = RSC_SetRptEq;
                auto& v = s.d.ds160;
                v.type = 1;
                v.slave = uExDs160Slave;
                v.eqValues[0] = static_cast<uint8_t>(strtoul(vToken[1].c_str(), nullptr, 16) & 0xff);
                v.eqValues[1] = static_cast<uint8_t>(strtoul(vToken[2].c_str(), nullptr, 16) & 0xff);
                v.eqValues[2] = static_cast<uint8_t>(strtoul(vToken[3].c_str(), nullptr, 16) & 0xff);
                vRegCodes.push_back(s);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_I2C_EXDP_SLAVE)) 
            {
                //EXDS160SLAVE 0x18
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                uExDs160Slave = static_cast<uint8_t>(strtoul(vToken[1].c_str(), nullptr, 16) & 0xff);
            }
            else if (STRING_COMPARE(strLineBuffer0, strKeyword_ignorefalse)) 
            {
                // ignorefalse 1
                ldfunc_addMergedCommand();

                auto vToken = stringTokenize(strLineBuffer0);
                if (vToken.size() < 2)    continue;
                auto val = strtoul(vToken[1].c_str(), nullptr, 10);
                regCommandSet s;
                s.nMode = RSC_IgnoreFalseFlag;
                s.d.buf[0] = (val) & 0xff;
                vRegCodes.push_back(s);
            }
            else {
                continue;
            }
        }
        else
        {
            if (strLineBuffer0.substr(strLineBuffer0.find_first_not_of(L' ', 0)).compare(strAppName) == 0)
            {
                bDomainStatus = 1;
            }
        }
    }
    return vRegCodes;
}
