#pragma once

class LogicState;
class BaseObject;

class BaseObjectStateInfo {
  public:
    unsigned char uiCurrentState;
    unsigned char uiNextState;
    unsigned char uiStateFlags;
    unsigned char uiPAD;
    BaseObject* pCurrentModule;
    BaseObject* pNextModule;
};

enum ModuleCRC_e {
    kModuleCRC_NotAModule = 0xFFFFFFFF,
    kModuleCRC_Generic = 0xFFFFFFFE
};

class ActivateParams {
  public:
    unsigned int uiStructId;
    unsigned int uiSizeof;
    unsigned int uiFlags;
};

class DeactivateParams {
    unsigned int uiStructId;
    unsigned int uiSizeof;
    unsigned int uiFlags;
};

class GLClassMembersInfos {
  public:
    unsigned int mpuiMemberOffset;
    unsigned int muiSize;
    int miMin;
    int miMax;
    unsigned short muiMemType;
    unsigned short muiRegType;
    char* mszName;
    char* mszHelp;
    GLClassMembersInfos* mpNext;
};

class BaseArgs {
  public:
    unsigned int uiOwnerDataCRC;
    unsigned int uiCRC;
    unsigned int uiFlags;
};

class BaseObject {
  private:
    char _0[4]; // padding
    unsigned char muiPad[4];
    LogicState* mpStates;
    unsigned char muiFlags;
    unsigned char muiStateCount;
    unsigned char muiConcurrentStateCount;
    unsigned char muiCurrentConcurrentStateIndex;
    union {
        BaseObjectStateInfo mSingleStateInfo;
        BaseObjectStateInfo* mpStateInfoArray;
    };

  public:
    BaseObject(unsigned int _uiStateCount, ModuleCRC_e _uiModuleCRC, unsigned int _uiConcurrentStateCount);
    virtual ~BaseObject();
    virtual void Init();
    virtual void PostInit();
    virtual void OnModuleRegistered();
    virtual void OnModuleUnregistered();
    virtual void Activate(const ActivateParams&);
    virtual void Deactivate(const DeactivateParams&);
    virtual unsigned int HandleMessage(unsigned int, void*);
    virtual void GLExposeClassMembers(bool);
    virtual GLClassMembersInfos** GLGetClassPtrMembersInfos();
    void SetStateFn(unsigned int _uiStateIndex, void (BaseObject::*)(float), void (BaseObject::*)(unsigned int),
      void (BaseObject::*)(unsigned int), void (BaseObject::*)(float), void (BaseObject::*)(float), void (BaseObject::*)(float),
      unsigned int _uiParentState);
    void SetNextState(unsigned int _uiConcurrentStateIndex, unsigned int);
    void SetNextModule(BaseObject* _pNextModule, unsigned int _uiConcurrentStateIndex);
    void SetNextModuleNow(BaseObject* _pNextModule, unsigned int _uiConcurrentStateIndex);
    unsigned int GetCurrentConcurrentStateIndex() const;
    BaseObjectStateInfo& GetStateInfo(unsigned int _uiConcurrentStateIndex);
    const BaseObjectStateInfo& GetStateInfo(unsigned int _uiConcurrentStateIndex) const;
    unsigned int GetNextState(unsigned int _uiConcurrentStateIndex) const;
    unsigned int GetCurrentState(unsigned int _uiConcurrentStateIndex) const;
    BaseObject* GetNextModule(unsigned int _uiConcurrentStateIndex) const;
    BaseObject* GetCurrentModule(unsigned int _uiConcurrentStateIndex) const;
    unsigned int GetStateCount() const;
    unsigned int GetConcurrentStateCount() const;
    virtual void LinkUpdateGO(const BaseArgs*) {}
};

class LogicState {
  public:
    void (BaseObject::*pStateEnterFn)(void*, void*, unsigned int);
    void (BaseObject::*pStateExitFn)(void*, void*, unsigned int);
    void (BaseObject::*pPreStateFn)(void*, void*, float);
    void (BaseObject::*pStateFn)(void*, void*, float);
    void (BaseObject::*pPostStateFn)(void*, void*, float);
    void (BaseObject::*pPostLogicStateFn)(void*, void*, float);
    unsigned char uiParentState;
    unsigned char uiPAD[3];
};
