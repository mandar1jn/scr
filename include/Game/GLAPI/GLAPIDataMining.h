
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIDataMiningName[14];

class APIDataMining {
  public:
};

class GLAPIDataMining : public GLBaseAPI_t<APIDataMining, APIDataMiningName> {
    virtual void InitAPI();
};
