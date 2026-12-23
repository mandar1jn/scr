#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIInstallName[11];

class APIInstall {
  public:
    bool (*IsChunkInstalled)(unsigned int);
    void (*DebugRequestNextChunk)();
    float (*GetProgress)(unsigned int);
};

class GLAPIInstall : public GLBaseAPI_t<APIInstall, APIInstallName> {
    virtual void InitAPI();

    static bool IsChunkInstalled(unsigned int);
    static void DebugRequestNextChunk();
    static float GetProgress(unsigned int);
};
