
#pragma once

#include "GL/GLBaseAPI.h"

extern const char APINavMeshName[11];

class APINavMesh {
  public:
};

class GLAPINavMesh : public GLBaseAPI_t<APINavMesh, APINavMeshName> {
    virtual void InitAPI();
};
