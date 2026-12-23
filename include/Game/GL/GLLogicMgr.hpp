#pragma once
#include "GLAPI/GLAPI3DS.h"
#include "GLAPI/GLAPI3dObj.h"
#include "GLAPI/GLAPIAnimation.h"
#include "GLAPI/GLAPIAudio.h"
#include "GLAPI/GLAPIAudio2.h"
#include "GLAPI/GLAPIBSpline.h"
#include "GLAPI/GLAPICamera.h"
#include "GLAPI/GLAPICity.h"
#include "GLAPI/GLAPIComScore.h"
#include "GLAPI/GLAPIContent.h"
#include "GLAPI/GLAPICurve.h"
#include "GLAPI/GLAPICutscene.h"
#include "GLAPI/GLAPIDataMining.h"
#include "GLAPI/GLAPIDebug.h"
#include "GLAPI/GLAPIDecal.h"
#include "GLAPI/GLAPIEmitter.h"
#include "GLAPI/GLAPIEngine.h"
#include "GLAPI/GLAPIEnvironment.h"
#include "GLAPI/GLAPIGameObj.h"
#include "GLAPI/GLAPIGraph.h"
#include "GLAPI/GLAPIGraphics.h"
#include "GLAPI/GLAPIHUD.h"
#include "GLAPI/GLAPIInput.h"
#include "GLAPI/GLAPIInstall.h"
#include "GLAPI/GLAPILight.h"
#include "GLAPI/GLAPILogic.h"
#include "GLAPI/GLAPIMoodbox.h"
#include "GLAPI/GLAPIMoveRecognition.h"
#include "GLAPI/GLAPIMovie.h"
#include "GLAPI/GLAPINavMesh.h"
#include "GLAPI/GLAPINetwork.h"
#include "GLAPI/GLAPIOnline.h"
#include "GLAPI/GLAPIPS3.h"
#include "GLAPI/GLAPIPS4.h"
#include "GLAPI/GLAPIPackage.h"
#include "GLAPI/GLAPIPhysic.h"
#include "GLAPI/GLAPIProcMesh.h"
#include "GLAPI/GLAPIReplica.h"
#include "GLAPI/GLAPIResource.h"
#include "GLAPI/GLAPISaveGame.h"
#include "GLAPI/GLAPIScript.h"
#include "GLAPI/GLAPISkylanderPortal.h"
#include "GLAPI/GLAPISoftBody.h"
#include "GLAPI/GLAPIString.h"
#include "GLAPI/GLAPIUtil.h"
#include "GLAPI/GLAPIWII.h"
#include "GLAPI/GLAPIWeb.h"
#include "GLAPI/GLAPIWiiU.h"
#include "GLAPI/GLAPIWindows.h"
#include "GLAPI/GLAPIXB1.h"
#include "GLAPI/GLAPIXBOX360.h"
#include "GLAPI/GLAPIZone.h"

extern API3dObj* gpAPI3dObj;
extern API3DS* gpAPI3DS;
extern APIAudio* gpAPIAudio;
extern APIAudio2* gpAPIAudio2;
extern APICamera* gpAPICamera;
extern APIDebug* gpAPIDebug;
extern APIEmitter* gpAPIEmitter;
extern APIUtil* gpAPIUtil;
extern APIString* gpAPIString;
extern APIEngine* gpAPIEngine;
extern APIPackage* gpAPIPackage;
extern APIEnvironment* gpAPIEnvironment;
extern APINavMesh* gpAPINavMesh;
extern APIResource* gpAPIResource;
extern APIWindows* gpAPIWindows;
extern APIPS3* gpAPIPS3;
extern APIPS4* gpAPIPS4;
extern APIWII* gpAPIWII;
extern APIWIIU* gpAPIWIIU;
extern APIXBOX360* gpAPIXBOX360;
extern APIXB1* gpAPIXB1;
extern APIGameObj* gpAPIGameObj;
extern APIGraphics* gpAPIGraphics;
extern APIHUD* gpAPIHUD;
extern APIInput* gpAPIInput;
extern APIInstall* gpAPIInstall;
extern APILight* gpAPILight;
extern APILogic* gpAPILogic;
extern APIMovie* gpAPIMovie;
extern APIPhysic* gpAPIPhysic;
extern APISaveGame* gpAPISaveGame;
extern APINetwork* gpAPINetwork;
extern APIReplica* gpAPIReplica;
extern APIOnline* gpAPIOnline;
extern APIBSpline* gpAPIBSpline;
extern APIGraph* gpAPIGraph;
extern APIZone* gpAPIZone;
extern APICurve* gpAPICurve;
extern APISoftBody* gpAPISoftBody;
extern APIMoveRecognition* gpAPIMoveRecognition;
extern APIAnimation* gpAPIAnimation;
extern APIDataMining* gpAPIDataMining;
extern APIContent* gpAPIContent;
extern APICutscene* gpAPICutscene;
extern APICity* gpAPICity;
extern APIScript* gpAPIScript;
extern APIDecal* gpAPIDecal;
extern APIWeb* gpAPIWeb;
extern APISkylanderPortal* gpAPISkylanderPortal;
extern APIProcMesh* gpAPIProcMesh;
extern APIMoodbox* gpAPIMoodbox;
extern APIComScore* gpAPIComScore;

extern void (*gNewFn)(unsigned int);
extern void (*gNewStateArrayFn)(unsigned int, unsigned int);
extern void (*gDeleteFn)(void*);

class GLLogicMgrBC {
  private:
    GLAPIWIIU mAPIWIIU;

  public:
    GLLogicMgrBC();
};
