
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APIProcMeshName[12];

class APIProcMesh {
  public:
};

class GLAPIProcMesh : public GLBaseAPI_t<APIProcMesh, APIProcMeshName> {
    virtual void InitAPI();
};
