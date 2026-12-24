#include "GL/GLLogicMgr.hpp"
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
#include "GLAPI/GLAPIDecal.h"
#include "GLAPI/GLAPIEmitter.h"
#include "GLAPI/GLAPIEngine.h"
#include "GLAPI/GLAPIEnvironment.h"
#include "GLAPI/GLAPIGameObj.h"
#include "GLAPI/GLAPIGraph.h"
#include "GLAPI/GLAPIGraphics.h"
#include "GLAPI/GLAPIHUD.h"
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
#include "GLAPI/GLAPIXBOX360.h"
#include "GLAPI/GLAPIZone.h"

API3dObj *gpAPI3dObj;
API3DS *gpAPI3DS;
APIAudio *gpAPIAudio;
APIAudio2 *gpAPIAudio2;
APICamera *gpAPICamera;
APIDebug *gpAPIDebug;
APIEmitter *gpAPIEmitter;
APIUtil *gpAPIUtil;
APIString *gpAPIString;
APIEngine *gpAPIEngine;
APIPackage *gpAPIPackage;
APIEnvironment *gpAPIEnvironment;
APINavMesh *gpAPINavMesh;
APIResource *gpAPIResource;
APIWindows *gpAPIWindows;
APIPS3 *gpAPIPS3;
APIPS4 *gpAPIPS4;
APIWII *gpAPIWII;
APIWIIU *gpAPIWIIU;
APIXBOX360 *gpAPIXBOX360;
APIXB1 *gpAPIXB1;
APIGameObj *gpAPIGameObj;
APIGraphics *gpAPIGraphics;
APIHUD *gpAPIHUD;
APIInput *gpAPIInput;
APIInstall *gpAPIInstall;
APILight *gpAPILight;
APILogic *gpAPILogic;
APIMovie *gpAPIMovie;
APIPhysic *gpAPIPhysic;
APISaveGame *gpAPISaveGame;
APINetwork *gpAPINetwork;
APIReplica *gpAPIReplica;
APIOnline *gpAPIOnline;
APIBSpline *gpAPIBSpline;
APIGraph *gpAPIGraph;
APIZone *gpAPIZone;
APICurve *gpAPICurve;
APISoftBody *gpAPISoftBody;
APIMoveRecognition *gpAPIMoveRecognition;
APIAnimation *gpAPIAnimation;
APIDataMining *gpAPIDataMining;
APIContent *gpAPIContent;
APICutscene *gpAPICutscene;
APICity *gpAPICity;
APIScript *gpAPIScript;
APIDecal *gpAPIDecal;
APIWeb *gpAPIWeb;
APISkylanderPortal *gpAPISkylanderPortal;
APIProcMesh *gpAPIProcMesh;
APIMoodbox *gpAPIMoodbox;
APIComScore *gpAPIComScore;

void *(*gNewFn)(unsigned int _uiSize);
void *(*gNewStateArrayFn)(unsigned int _uiSize, unsigned int _uiCRC);
void (*gDeleteFn)(void *);

void *LogicNewFn(unsigned int _uiSize) { return 0x0; }

void *LogicNewStateArrayFn(unsigned int _uiSize, unsigned int _uiCRC) {
  return 0x0;
}

void LogicDeleteFn(void *_pPtr) {}

GLLogicMgrBC::GLLogicMgrBC() {
//   this->mAPIGameObj = GLAPIGameObj();
//   this->mAPIDebug = GLAPIDebug();
//   this->mAPIInput = GLAPIInput();
//   this->mAPIInstall = GLAPIInstall();
//   this->mAPILogic = GLAPILogic();
//   this->mAPIHUD = GLAPIHUD();
//   this->mAPICamera = GLAPICamera();
//   this->mAPIPhysic = GLAPIPhysic();
//   this->mAPIAudio = GLAPIAudio();
//   this->mAPI3dObj = GLAPI3dObj();
//   this->mAPIUtil = GLAPIUtil();
//   this->mAPIString = GLAPIString();
//   this->mAPIEmitter = GLAPIEmitter();
//   this->mAPIPackage = GLAPIPackage();
//   this->mAPIEnvironment = GLAPIEnvironment();
//   this->mAPINavMesh = GLAPINavMesh();
//   this->mAPIResource = GLAPIResource();
//   this->mAPIEngine = GLAPIEngine();
//   this->mAPIWindows = GLAPIWindows();
//   this->mAPIXBOX360 = GLAPIXBOX360();
//   this->mAPIDurango = GLAPIDurango();
//   this->mAPIGraphics = GLAPIGraphics();
//   this->mAPILight = GLAPILight();
//   this->mAPISaveGame = GLAPISaveGame();
//   this->mAPIMovie = GLAPIMovie();
//   this->mAPINetwork = GLAPINetwork();
//   this->mAPIReplica = GLAPIReplica();
//   this->mAPIWII = GLAPIWII();
//   this->mAPIWIIU = GLAPIWIIU();
//   this->mAPIOnline = GLAPIOnline();
//   this->mAPIBSpline = GLAPIBSpline();
//   this->mAPIGraph = GLAPIGraph();
//   this->mAPIZone = GLAPIZone();
//   this->mAPICurve = GLAPICurve();
//   this->mAPISoftBody = GLAPISoftBody();
//   this->mAPIMoveRecognition = GLAPIMoveRecognition();
//   this->mAPIAnimation = GLAPIAnimation();
//   this->mAPIDataMining = GLAPIDataMining();
//   this->mAPIContent = GLAPIContent();
//   this->mAPIPS3 = GLAPIPS3();
//   this->mAPIOrbis = GLAPIOrbis();
//   this->mAPICutscene = GLAPICutscene();
//   this->mAPICity = GLAPICity();
//   this->mAPIAudio2 = GLAPIAudio2();
//   this->mAPI3DS = GLAPI3DS();
//   this->mAPIScript = GLAPIScript();
//   this->mAPIDecal = GLAPIDecal();
//   this->mAPIWeb = GLAPIWeb();
//   this->mAPISkylanderPortal = GLAPISkylanderPortal();
//   this->mAPIProcMesh = GLAPIProcMesh();
//   this->mAPIMoodbox = GLAPIMoodbox();
//   this->mAPIComScore = GLAPIComScore();

  this->mAPIGameObj.Init();
  gpAPIGameObj = &this->mAPIGameObj.mAPI;
  this->mAPIDebug.Init();
  gpAPIDebug = &this->mAPIDebug.mAPI;
  this->mAPIInput.Init();
  gpAPIInput = &this->mAPIInput.mAPI;
  this->mAPIInstall.Init();
  gpAPIInstall = &this->mAPIInstall.mAPI;
  this->mAPILogic.Init();
  gpAPILogic = &this->mAPILogic.mAPI;
  this->mAPIHUD.Init();
  gpAPIHUD = &this->mAPIHUD.mAPI;
  this->mAPICamera.Init();
  gpAPICamera = &this->mAPICamera.mAPI;
  this->mAPIPhysic.Init();
  gpAPIPhysic = &this->mAPIPhysic.mAPI;
  this->mAPIAudio.Init();
  gpAPIAudio = &this->mAPIAudio.mAPI;
  this->mAPI3dObj.Init();
  gpAPI3dObj = &this->mAPI3dObj.mAPI;
  this->mAPIUtil.Init();
  gpAPIUtil = &this->mAPIUtil.mAPI;
  this->mAPIString.Init();
  gpAPIString = &this->mAPIString.mAPI;
  this->mAPIEmitter.Init();
  gpAPIEmitter = &this->mAPIEmitter.mAPI;
  this->mAPIPackage.Init();
  gpAPIPackage = &this->mAPIPackage.mAPI;
  this->mAPIEnvironment.Init();
  gpAPIEnvironment = &this->mAPIEnvironment.mAPI;
  this->mAPINavMesh.Init();
  gpAPINavMesh = &this->mAPINavMesh.mAPI;
  this->mAPIResource.Init();
  gpAPIResource = &this->mAPIResource.mAPI;
  this->mAPIEngine.Init();
  gpAPIEngine = &this->mAPIEngine.mAPI;
  this->mAPIWindows.Init();
  gpAPIWindows = &this->mAPIWindows.mAPI;
  this->mAPIXBOX360.Init();
  gpAPIXBOX360 = &this->mAPIXBOX360.mAPI;
  this->mAPIDurango.Init();
  gpAPIXB1 = &this->mAPIDurango.mAPI;
  this->mAPIGraphics.Init();
  gpAPIGraphics = &this->mAPIGraphics.mAPI;
  this->mAPILight.Init();
  gpAPILight = &this->mAPILight.mAPI;
  this->mAPISaveGame.Init();
  gpAPISaveGame = &this->mAPISaveGame.mAPI;
  this->mAPIMovie.Init();
  gpAPIMovie = &this->mAPIMovie.mAPI;
  this->mAPINetwork.Init();
  gpAPINetwork = &this->mAPINetwork.mAPI;
  this->mAPIReplica.Init();
  gpAPIReplica = &this->mAPIReplica.mAPI;
  this->mAPIWII.Init();
  gpAPIWII = &this->mAPIWII.mAPI;
  this->mAPIWIIU.Init();
  gpAPIWIIU = &this->mAPIWIIU.mAPI;
  this->mAPIOnline.Init();
  gpAPIOnline = &this->mAPIOnline.mAPI;
  this->mAPIBSpline.Init();
  gpAPIBSpline = &this->mAPIBSpline.mAPI;
  this->mAPIGraph.Init();
  gpAPIGraph = &this->mAPIGraph.mAPI;
  this->mAPIZone.Init();
  gpAPIZone = &this->mAPIZone.mAPI;
  this->mAPICurve.Init();
  gpAPICurve = &this->mAPICurve.mAPI;
  this->mAPISoftBody.Init();
  gpAPISoftBody = &this->mAPISoftBody.mAPI;
  this->mAPIMoveRecognition.Init();
  gpAPIMoveRecognition = &this->mAPIMoveRecognition.mAPI;
  this->mAPIAnimation.Init();
  gpAPIAnimation = &this->mAPIAnimation.mAPI;
  this->mAPIDataMining.Init();
  gpAPIDataMining = &this->mAPIDataMining.mAPI;
  this->mAPIContent.Init();
  gpAPIContent = &this->mAPIContent.mAPI;
  this->mAPIPS3.Init();
  gpAPIPS3 = &this->mAPIPS3.mAPI;
  this->mAPIOrbis.Init();
  gpAPIPS4 = &this->mAPIOrbis.mAPI;
  this->mAPICutscene.Init();
  gpAPICutscene = &this->mAPICutscene.mAPI;
  this->mAPICity.Init();
  gpAPICity = &this->mAPICity.mAPI;
  this->mAPIAudio2.Init();
  gpAPIAudio2 = &this->mAPIAudio2.mAPI;
  this->mAPI3DS.Init();
  gpAPI3DS = &this->mAPI3DS.mAPI;
  this->mAPIScript.Init();
  gpAPIScript = &this->mAPIScript.mAPI;
  this->mAPIDecal.Init();
  gpAPIDecal = &this->mAPIDecal.mAPI;
  this->mAPIWeb.Init();
  gpAPIWeb = &this->mAPIWeb.mAPI;
  this->mAPISkylanderPortal.Init();
  gpAPISkylanderPortal = &this->mAPISkylanderPortal.mAPI;
  this->mAPIProcMesh.Init();
  gpAPIProcMesh = &this->mAPIProcMesh.mAPI;
  this->mAPIMoodbox.Init();
  gpAPIMoodbox = &this->mAPIMoodbox.mAPI;
  this->mAPIComScore.Init();
  gpAPIComScore = &this->mAPIComScore.mAPI;
  gNewFn = LogicNewFn;
  gNewStateArrayFn = LogicNewStateArrayFn;
  gDeleteFn = LogicDeleteFn;
}
