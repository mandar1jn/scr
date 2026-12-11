#include "GLAPI/GLAPI3DS.h"

const char API3DSName[7] = "API3DS";

void GLAPI3DS::Set3DSParallax(float, float){}
void GLAPI3DS::Get3DSParallax(float&, float&){}
void GLAPI3DS::SetStereoActive(bool){}
bool GLAPI3DS::IsStereoActive(){return false;}
void GLAPI3DS::SetDepthSliderSensibility(float){}
float GLAPI3DS::GetDepthSliderSensibility(){return 0;}
bool GLAPI3DS::GetHeadphoneStatus(){return false;}
void GLAPI3DS::AllowHomeMenu(bool){}
bool GLAPI3DS::IsHomeMenuAllowed(){return false;}
void GLAPI3DS::SetUpperHUDStereo(bool){}
bool GLAPI3DS::IsUpperHUDStereo(){return false;}
void GLAPI3DS::AllowSleepAndPower(bool){}
bool GLAPI3DS::GetGameCoinCount(unsigned short&){return false;}
bool GLAPI3DS::UseGameCoin(unsigned short&, unsigned short){return false;}
// void GLAPI3DS::SetLogicStreetPass(GameObjHandle, GetObjParams*){} TODO: missing structs
// void GLAPI3DS::StreetPassSetInfo(unsigned int, unsigned int, char*, ResourceHandle, wchar_t*){} TODO: missing structs
bool GLAPI3DS::StreetPassResetScanningDebugOnly(){return false;}
bool GLAPI3DS::StreetPassSetExclusiveModeDebugOnly(bool){return false;}
StreetPassResults_e GLAPI3DS::StreetPassBoxCreate(){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassBoxOpen(){return kStreetPassResult_Failure;}
bool GLAPI3DS::StreetPassBoxGetMessageCount(bool, unsigned int&){return false;}
StreetPassResults_e GLAPI3DS::StreetPassBoxClose(){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassBoxCommit(){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassBoxDelete(){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassBoxDeleteByTitleID(){return kStreetPassResult_Failure;}
// StreetPassResults_e GLAPI3DS::StreetPassMessageWrite(bool, StreetPassMessage&, void*, unsigned int, ResourceHandle, wchar_t*){} TODO: missing structs
bool GLAPI3DS::StreetPassMessageIndexToMessageID(bool, unsigned int, StreetPassMessageID&){return false;}
bool GLAPI3DS::StreetPassMessageGetTag(bool, unsigned int, unsigned short&){return false;}
bool GLAPI3DS::StreetPassMessageGetBodySize(bool, unsigned int, unsigned int&){return false;}
StreetPassResults_e GLAPI3DS::StreetPassMessageRead(bool, StreetPassMessageID, void *, unsigned int){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassMessageDelete(bool, StreetPassMessageID){return kStreetPassResult_Failure;}
StreetPassResults_e GLAPI3DS::StreetPassMessageDeleteAll(bool){return kStreetPassResult_Failure;}
void GLAPI3DS::EnableGyroscope(bool){}
bool GLAPI3DS::IsRunningInExtendedMode(){return false;}
float GLAPI3DS::GetLastFrameClosestObject(){return 0;}
bool GLAPI3DS::GetMiiNickname(wchar_t*, unsigned int){return false;}
void GLAPI3DS::VerifyParentalControlAndEula(){}

void GLAPI3DS::InitAPI()
{
    this->mAPI.Set3DSParallax = GLAPI3DS::Set3DSParallax;
    this->mAPI.Get3DSParallax = GLAPI3DS::Get3DSParallax;
    this->mAPI.SetStereoActive = GLAPI3DS::SetStereoActive;
    this->mAPI.IsStereoActive = GLAPI3DS::IsStereoActive;
    this->mAPI.SetDepthSliderSensibility = GLAPI3DS::SetDepthSliderSensibility;
    this->mAPI.GetDepthSliderSensibility = GLAPI3DS::GetDepthSliderSensibility;
    this->mAPI.AllowHomeMenu = GLAPI3DS::AllowHomeMenu;
    this->mAPI.IsHomeMenuAllowed = GLAPI3DS::IsHomeMenuAllowed;
    this->mAPI.SetUpperHUDStereo = GLAPI3DS::SetUpperHUDStereo;
    this->mAPI.IsUpperHUDStereo = GLAPI3DS::IsUpperHUDStereo;
    this->mAPI.AllowSleepAndPower = GLAPI3DS::AllowSleepAndPower;
    this->mAPI.GetGameCoinCount = GLAPI3DS::GetGameCoinCount;
    this->mAPI.UseGameCoin = GLAPI3DS::UseGameCoin;
    this->mAPI.GetHeadphoneStatus = GLAPI3DS::GetHeadphoneStatus;
    this->mAPI.GetLastFrameClosestObject = GLAPI3DS::GetLastFrameClosestObject;
    this->mAPI.StreetPassResetScanningDebugOnly = GLAPI3DS::StreetPassResetScanningDebugOnly;
    this->mAPI.StreetPassSetExclusiveModeDebugOnly = GLAPI3DS::StreetPassSetExclusiveModeDebugOnly;
    this->mAPI.StreetPassBoxCreate = GLAPI3DS::StreetPassBoxCreate;
    this->mAPI.StreetPassBoxOpen = GLAPI3DS::StreetPassBoxOpen;
    this->mAPI.StreetPassBoxGetMessageCount = GLAPI3DS::StreetPassBoxGetMessageCount;
    this->mAPI.StreetPassBoxClose = GLAPI3DS::StreetPassBoxClose;
    this->mAPI.StreetPassBoxCommit = GLAPI3DS::StreetPassBoxCommit;
    this->mAPI.StreetPassBoxDelete = GLAPI3DS::StreetPassBoxDelete;
    this->mAPI.StreetPassBoxDeleteByTitleID = GLAPI3DS::StreetPassBoxDeleteByTitleID;
    this->mAPI.IsRunningInExtendedMode = GLAPI3DS::IsRunningInExtendedMode;
    this->mAPI.GetMiiNickname = GLAPI3DS::GetMiiNickname;
    this->mAPI.VerifyParentalControlAndEula = GLAPI3DS::VerifyParentalControlAndEula;
}
