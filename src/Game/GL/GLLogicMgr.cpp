#include "GL/GLLogicMgr.hpp"

API3dObj* gpAPI3dObj;
API3DS* gpAPI3DS;
APIAudio* gpAPIAudio;
APIAudio2* gpAPIAudio2;
APICamera* gpAPICamera;
APIDebug* gpAPIDebug;
APIEmitter* gpAPIEmitter;
APIUtil* gpAPIUtil;
APIString* gpAPIString;
APIEngine* gpAPIEngine;
APIPackage* gpAPIPackage;
APIEnvironment* gpAPIEnvironment;
APINavMesh* gpAPINavMesh;
APIResource* gpAPIResource;
APIWindows* gpAPIWindows;
APIPS3* gpAPIPS3;
APIPS4* gpAPIPS4;
APIWII* gpAPIWII;
APIWIIU* gpAPIWIIU;
APIXBOX360* gpAPIXBOX360;
APIXB1* gpAPIXB1;
APIGameObj* gpAPIGameObj;
APIGraphics* gpAPIGraphics;
APIHUD* gpAPIHUD;
APIInput* gpAPIInput;
APIInstall* gpAPIInstall;
APILight* gpAPILight;
APILogic* gpAPILogic;
APIMovie* gpAPIMovie;
APIPhysic* gpAPIPhysic;
APISaveGame* gpAPISaveGame;
APINetwork* gpAPINetwork;
APIReplica* gpAPIReplica;
APIOnline* gpAPIOnline;
APIBSpline* gpAPIBSpline;
APIGraph* gpAPIGraph;
APIZone* gpAPIZone;
APICurve* gpAPICurve;
APISoftBody* gpAPISoftBody;
APIMoveRecognition* gpAPIMoveRecognition;
APIAnimation* gpAPIAnimation;
APIDataMining* gpAPIDataMining;
APIContent* gpAPIContent;
APICutscene* gpAPICutscene;
APICity* gpAPICity;
APIScript* gpAPIScript;
APIDecal* gpAPIDecal;
APIWeb* gpAPIWeb;
APISkylanderPortal* gpAPISkylanderPortal;
APIProcMesh* gpAPIProcMesh;
APIMoodbox* gpAPIMoodbox;
APIComScore* gpAPIComScore;

void (*gNewFn)(unsigned int _uiSize);
void (*gNewStateArrayFn)(unsigned int _uiSize, unsigned int _uiCRC);
void (*gDeleteFn)(void*);

void* LogicNewFn(unsigned int _uiSize) {
    return 0x0;
}

GLLogicMgrBC::GLLogicMgrBC() {
    this->mAPIWIIU = GLAPIWIIU();

    this->mAPIWIIU.Init();
    gpAPIWIIU = &this->mAPIWIIU.mAPI;
}
