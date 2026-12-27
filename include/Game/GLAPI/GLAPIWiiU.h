#pragma once

#include "GL/GLBaseAPI.h"

#include <stddef.h>

extern const char APIWIIUName[8];

enum WiiUMoteExtensions_e {
    kWiiUMoteExtension_None = 0x0,
    kWiiUMoteExtension_Nunchuk = 0x1,
    kWiiUMoteExtension_Classic = 0x2,
    kWiiUMoteExtension_MotionPlus = 0x3,
    kWiiUMoteExtension_MotionPlus_Nunchuk = 0x4,
    kWiiUMoteExtension_MotionPlus_Classic = 0x5,
    kWiiUMoteExtension_DRC = 0x6,
    kWiiUMoteExtension_GamePadPro = 0x7,
    kWiiUMoteExtension_Not_Supported = 0x8,
    kWiiUMoteExtension_Count = 0x9
};

enum WiiUErrorViewerScreen_e {
    kWiiUErrorViewerScreen_Dual = 0x0,
    kWiiUErrorViewerScreen_Tv = 0x1,
    kWiiUErrorViewerScreen_DRC = 0x2,
    kWiiUErrorViewerScreen_Count = 0x3
};

class WIIUErrorViewerParams {
  public:
    unsigned int miErrorCode;
    WiiUErrorViewerScreen_e meDisplayScreen;
    unsigned int muiNbOfButtons;
    unsigned int muiGLTag;
    wchar_t mpTitleText[11];
    wchar_t mpMainText[2001];
    wchar_t mpButton1[25];
    wchar_t mpButton2[25];
};

class APIWIIU {
  public:
    enum WiiUMoteExtensions_e (*GetWiiUMoteExtType)(unsigned int);
    bool (*ErrorViewerStart)(WIIUErrorViewerParams&);
    void (*AllowHomeMenu)(bool);
    void (*ErrorViewerClose)();
    void (*EnableAutoDim)(bool);
    bool (*IsDimEnabled)();
    void (*PlayAllAudioDRC)(bool);
};

class GLAPIWIIU : public GLBaseAPI_t<APIWIIU, APIWIIUName> {
  public:
    virtual ~GLAPIWIIU();

    virtual void InitAPI();
};
