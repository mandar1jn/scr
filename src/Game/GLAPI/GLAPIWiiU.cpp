#include "GLAPI/GLAPIWiiU.h"
#include "GL/GLBaseAPI.h"

const char APIWIIUName[8] = "APIWIIU";

void GLAPIWIIU::InitAPI()
{
    this->mAPI.AllowHomeMenu = this->mAPI.EnableAutoDim;
}

template<>
unsigned int GLBaseAPI_t<APIWIIU, APIWIIUName>::OutputNotInitError()
{
    return 0;
}

GLAPIWIIU::~GLAPIWIIU()
{

}
