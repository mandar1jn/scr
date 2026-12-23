#include "API/APIBaseObject.hpp"

BaseObject::BaseObject(unsigned int _uiStateCount, ModuleCRC_e _uiModuleCRC, unsigned int _uiConcurrentStateCount) {
    this->muiStateCount = _uiStateCount;
    this->muiPad[3] = 0;
    this->muiPad[2] = 0;
    this->muiPad[1] = 0;
    this->muiPad[0] = 0;
    this->muiFlags = 0;
    bool bModule = true;

    if (bModule)
        this->muiFlags = 4;

    if (!_uiStateCount) {
        this->mpStates = 0x0;
    } else if (!bModule) {
    } else if (_uiModuleCRC != kModuleCRC_Generic) {
        this->muiFlags = this->muiFlags | 0x10;
    } else {
        for (int i = 0; i < _uiStateCount; i++) {
            this->mpStates[i].pStateEnterFn = 0x0;
            this->mpStates[i].pStateExitFn = 0x0;
            this->mpStates[i].pPreStateFn = 0x0;
            this->mpStates[i].pStateFn = 0x0;
            this->mpStates[i].pPostStateFn = 0x0;
            this->mpStates[i].pPostLogicStateFn = 0x0;
            this->mpStates[i].uiParentState = -1;
        }
    }

    if (_uiConcurrentStateCount <= 1) {
        this->muiCurrentConcurrentStateIndex = 1;
        this->mSingleStateInfo.uiCurrentState = -1;
        this->mSingleStateInfo.uiNextState = -1;
        this->mSingleStateInfo.uiStateFlags = -1;
        this->mSingleStateInfo.uiPAD = -1;
    } else {
        this->muiConcurrentStateCount = _uiConcurrentStateCount;
    }

    { unsigned int i; }

    this->muiCurrentConcurrentStateIndex = 0;
}

BaseObject::~BaseObject() {
    char szTxt[64];
}

void BaseObject::Init() {}
void BaseObject::PostInit() {}
void BaseObject::OnModuleRegistered() {}
void BaseObject::OnModuleUnregistered() {}
void BaseObject::Activate(const ActivateParams&) {}
void BaseObject::Deactivate(const DeactivateParams&) {}
unsigned int BaseObject::HandleMessage(unsigned int, void*) {
    return 0x0;
}
void BaseObject::GLExposeClassMembers(bool) {}
GLClassMembersInfos** BaseObject::GLGetClassPtrMembersInfos() {
    return 0x0;
}

void BaseObject::SetStateFn(unsigned int _uiStateIndex, void (BaseObject::*pStateFn)(float),
  void (BaseObject::*pStateEnterFn)(unsigned int), void (BaseObject::*pStateExitFn)(unsigned int),
  void (BaseObject::*pPostLogicStateFn)(float), void (BaseObject::*pPreStateFn)(float), void (BaseObject::*pPostStateFn)(float),
  unsigned int _uiParentState) {
    LogicState& state = this->mpStates[_uiStateIndex];
    state.pStateEnterFn = pStateEnterFn;
    state.pStateExitFn = pStateExitFn;
    state.pPreStateFn = pPreStateFn;
    state.pStateFn = pStateFn;
    state.pPostStateFn = pPostStateFn;
    state.pPostLogicStateFn = pPostLogicStateFn;
    state.uiParentState = _uiParentState;

    unsigned int uiStateDepth = 0;
    unsigned int uiCurrentState = _uiStateIndex;

    while (uiCurrentState < 0xFF) {
        uiStateDepth++;
        uiCurrentState = this->mpStates[uiCurrentState].uiParentState;

        if (uiStateDepth >= 0x10) {
            break;
        }
    }
}

void BaseObject::SetNextState(unsigned int _uiStateIndex, unsigned int _uiConcurrentStateIndex) {
    if ((_uiStateIndex >= this->muiStateCount && _uiStateIndex < 0xFF) ||
      (_uiConcurrentStateIndex >= this->muiConcurrentStateCount && _uiConcurrentStateIndex != -1))
        return;

    GetStateInfo(_uiConcurrentStateIndex).uiNextState = _uiStateIndex;
    GetStateInfo(_uiConcurrentStateIndex).pNextModule = 0x0;
}

void BaseObject::SetNextModule(BaseObject* _pNextModule, unsigned int _uiConcurrentStateIndex) {
    if (_uiConcurrentStateIndex >= this->muiConcurrentStateCount && _uiConcurrentStateIndex != -1)
        return;

    GetStateInfo(_uiConcurrentStateIndex).pNextModule = _pNextModule;
    GetStateInfo(_uiConcurrentStateIndex).uiNextState = 0xFF;
}

void BaseObject::SetNextModuleNow(BaseObject* _pNextModule, unsigned int _uiConcurrentStateIndex) {
    this->SetNextModule(_pNextModule, _uiConcurrentStateIndex);
}

unsigned int BaseObject::GetCurrentConcurrentStateIndex() const {
    return this->muiCurrentConcurrentStateIndex;
}

BaseObjectStateInfo& BaseObject::GetStateInfo(unsigned int _uiConcurrentStateIndex) {
    if (_uiConcurrentStateIndex == -1) {
        _uiConcurrentStateIndex = this->muiCurrentConcurrentStateIndex;
    }

    if (this->muiConcurrentStateCount == 1) {
        return this->mSingleStateInfo;
    }

    return this->mpStateInfoArray[_uiConcurrentStateIndex];
}

const BaseObjectStateInfo& BaseObject::GetStateInfo(unsigned int _uiConcurrentStateIndex) const {
    if (_uiConcurrentStateIndex == -1) {
        _uiConcurrentStateIndex = this->muiCurrentConcurrentStateIndex;
    }

    if (this->muiConcurrentStateCount == 1) {
        return this->mSingleStateInfo;
    }

    return this->mpStateInfoArray[_uiConcurrentStateIndex];
}

unsigned int BaseObject::GetNextState(unsigned int _uiConcurrentStateIndex) const {
    return this->GetStateInfo(_uiConcurrentStateIndex).uiNextState;
}

unsigned int BaseObject::GetCurrentState(unsigned int _uiConcurrentStateIndex) const {
    return this->GetStateInfo(_uiConcurrentStateIndex).uiCurrentState;
}

BaseObject* BaseObject::GetNextModule(unsigned int _uiConcurrentStateIndex) const {
    return this->GetStateInfo(_uiConcurrentStateIndex).pNextModule;
}

BaseObject* BaseObject::GetCurrentModule(unsigned int _uiConcurrentStateIndex) const {
    return this->GetStateInfo(_uiConcurrentStateIndex).pCurrentModule;
}

unsigned int BaseObject::GetStateCount() const {
    return this->muiStateCount;
}

unsigned int BaseObject::GetConcurrentStateCount() const {
    return this->muiConcurrentStateCount;
}
