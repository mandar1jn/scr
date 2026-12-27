#pragma once

#include "GL/GLBaseAPI.h"

#include <cstddef>

extern const char API3DSName[7];

enum StreetPassResults_e {
    kStreetPassResult_Pending = 0x0,
    kStreetPassResult_Success = 0x1,
    kStreetPassResult_Failure = 0x2,
    kStreetPassResult_DaemonNotIdle = 0x3,
    kStreetPassResult_Busy = 0x4,
    kStreetPassResult_InvalidArguments = 0x5,
    kStreetPassResult_BoxNotAuthorized = 0x6,
    kStreetPassResult_ResultInvalidData = 0x7,
    kStreetPassResult_BoxAlreadyExists = 0x8,
    kStreetPassResult_BoxNumFull = 0x9,
    kStreetPassResult_ResultTooLarge = 0xA,
    kStreetPassResult_BoxNoData = 0xB,
    kStreetPassResult_MessageInvalidCombination = 0xC,
    kStreetPassResult_MessageDataSizeTooLarge = 0xD,
    kStreetPassResult_MessageNotAuthorized = 0xE,
    kStreetPassResult_MessageMisalignedSize = 0xF,
    kStreetPassResult_MessageBoxSizeFull = 0x10,
    kStreetPassResult_MessageBoxMessNumFull = 0x11,
    kStreetPassResult_MessageNoData = 0x12,
    kStreetPassResult_MessageNotAgreeEula = 0x13,
    kStreetPassResult_MessageParentalControlCec = 0x14
};

enum StreetPassDays_e {
    kStreetPassDay_Sunday = 0x0,
    kStreetPassDay_Monday = 0x1,
    kStreetPassDay_Tuesday = 0x2,
    kStreetPassDay_Wednesday = 0x3,
    kStreetPassDay_Thursday = 0x4,
    kStreetPassDay_Friday = 0x5,
    kStreetPassDay_Saturday = 0x6,
    kStreetPassDay_Count = 0x7
};

class StreetPassDateTimeParameters {
  public:
    int iYear;
    signed char iMonth;
    signed char iDay;
    StreetPassDays_e iWeek;
    signed char iHour;
    signed char iMinute;
    signed char iSecond;
    short iMilliSecond;
};

class StreetPassMessage {
  public:
    unsigned int uiGroupID;
    unsigned char uiMessageFlag;
    unsigned char uiSendMode;
    unsigned char uiSendCount;
    unsigned char uiPropagationCount;
    unsigned short uiTag;
    unsigned int uiSessionID;
    StreetPassDateTimeParameters dateCreated;
    StreetPassDateTimeParameters dateSent;
    StreetPassDateTimeParameters dateRecieved;
};

enum StreetPassMessageID {
    kStreetPassMessageIDInvalid = -1,
};

class API3DS {
  public:
    void (*Set3DSParallax)(float, float);
    void (*SetStereoActive)(bool);
    void (*SetDepthSliderSensibility)(float);
    void (*AllowHomeMenu)(bool);
    void (*SetUpperHUDStereo)(bool);
    void (*Get3DSParallax)(float&, float&);
    bool (*IsStereoActive)();
    float (*GetDepthSliderSensibility)();
    bool (*IsHomeMenuAllowed)();
    bool (*IsUpperHUDStereo)();
    bool (*GetGameCoinCount)(unsigned short&);
    bool (*UseGameCoin)(unsigned short&, unsigned short);
    // void (*SetLogicStreetPass)(GameObjHandle, GetObjParams*); TODO: missing structs
    // void (*StreetPassSetInfo)(unsigned int, unsigned int, char*, ResourceHandle, wchar_t*); TODO: missing structs
    bool (*StreetPassResetScanningDebugOnly)();
    bool (*StreetPassSetExclusiveModeDebugOnly)(bool);
    StreetPassResults_e (*StreetPassBoxCreate)();
    StreetPassResults_e (*StreetPassBoxOpen)();
    bool (*StreetPassBoxGetMessageCount)(bool, unsigned int&);
    StreetPassResults_e (*StreetPassBoxClose)();
    StreetPassResults_e (*StreetPassBoxCommit)();
    StreetPassResults_e (*StreetPassBoxDelete)();
    StreetPassResults_e (*StreetPassBoxDeleteByTitleID)();
    // StreetPassResults_e (*StreetPassMessageWrite)(bool, StreetPassMessage&, void*, unsigned int, ResourceHandle, wchar_t*); TODO: missing structs
    bool (*StreetPassMessageIndexToMessageID)(bool, unsigned int, StreetPassMessageID&);
    bool (*StreetPassMessageGetTag)(bool, unsigned int, unsigned short&);
    bool (*StreetPassMessageGetBodySize)(bool, unsigned int, unsigned int&);
    StreetPassResults_e (*StreetPassMessageRead)(bool, StreetPassMessageID, void*, unsigned int);
    StreetPassResults_e (*StreetPassMessageDelete)(bool, StreetPassMessageID);
    void (*EnableGyroscope)(bool);
    float (*GetLastFrameClosestObject)();
    StreetPassResults_e (*StreetPassMessageDeleteAll)(bool);
    void (*AllowSleepAndPower)(bool);
    bool (*GetHeadphoneStatus)();
    bool (*IsRunningInExtendedMode)();
    bool (*GetMiiNickname)(wchar_t*, unsigned int);
    void (*VerifyParentalControlAndEula)();
};

class GLAPI3DS : public GLBaseAPI_t<API3DS, API3DSName> {
  public:
    virtual void InitAPI();

    static void Set3DSParallax(float, float);
    static void SetStereoActive(bool);
    static void SetDepthSliderSensibility(float);
    static void AllowHomeMenu(bool);
    static void SetUpperHUDStereo(bool);
    static void Get3DSParallax(float&, float&);
    static bool IsStereoActive();
    static float GetDepthSliderSensibility();
    static bool IsHomeMenuAllowed();
    static bool IsUpperHUDStereo();
    static bool GetGameCoinCount(unsigned short&);
    static bool UseGameCoin(unsigned short&, unsigned short);
    // static void SetLogicStreetPass(GameObjHandle, GetObjParams*); TODO: missing structs
    // static void StreetPassSetInfo(unsigned int, unsigned int, char*, ResourceHandle, wchar_t*); TODO: missing structs
    static bool StreetPassResetScanningDebugOnly();
    static bool StreetPassSetExclusiveModeDebugOnly(bool);
    static StreetPassResults_e StreetPassBoxCreate();
    static StreetPassResults_e StreetPassBoxOpen();
    static bool StreetPassBoxGetMessageCount(bool, unsigned int&);
    static StreetPassResults_e StreetPassBoxClose();
    static StreetPassResults_e StreetPassBoxCommit();
    static StreetPassResults_e StreetPassBoxDelete();
    static StreetPassResults_e StreetPassBoxDeleteByTitleID();
    // static StreetPassResults_e StreetPassMessageWrite(bool, StreetPassMessage&, void*, unsigned int, ResourceHandle, wchar_t*); TODO: missing structs
    static bool StreetPassMessageIndexToMessageID(bool, unsigned int, StreetPassMessageID&);
    static bool StreetPassMessageGetTag(bool, unsigned int, unsigned short&);
    static bool StreetPassMessageGetBodySize(bool, unsigned int, unsigned int&);
    static StreetPassResults_e StreetPassMessageRead(bool, StreetPassMessageID, void*, unsigned int);
    static StreetPassResults_e StreetPassMessageDelete(bool, StreetPassMessageID);
    static void EnableGyroscope(bool);
    static float GetLastFrameClosestObject();
    static StreetPassResults_e StreetPassMessageDeleteAll(bool);
    static void AllowSleepAndPower(bool);
    static bool GetHeadphoneStatus();
    static bool IsRunningInExtendedMode();
    static bool GetMiiNickname(wchar_t*, unsigned int);
    static void VerifyParentalControlAndEula();
};
