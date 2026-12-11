#pragma once
#include "GLAPI/GLAPIWiiU.h"

extern APIWIIU* gpAPIWIIU;
extern void (*gNewFn)(unsigned int);
extern void (*gNewStateArrayFn)(unsigned int, unsigned int);
extern void (*gDeleteFn)(void *);

class GLLogicMgrBC {
private:
    GLAPIWIIU mAPIWIIU;
public:
    GLLogicMgrBC();
};
