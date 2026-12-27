#include "BUThread.h"

unsigned int (*BUThreadBC::mpStaticStartFunc)(BUThread *_pThread) =
    BUThreadBC::DefaultThreadFn;
unsigned int BUThreadBC::msuiThreadExtraStackSize;

void BUThreadBC::SetExtraStackSize(unsigned int _uiSize) {
  BUThreadBC::msuiThreadExtraStackSize = _uiSize;
}

unsigned int BUThreadBC::DefaultPostStartFn(BUThread *_pThread) {}

unsigned int BUThreadBC::DefaultThreadFn(BUThread *_pThread) {
  return _pThread->mpPostStartFunc(_pThread);
}

unsigned int BUThreadBC::RunThread() {
  unsigned int uiResult = BUThreadBC::mpStaticStartFunc((BUThread*)this);
  this->muiLastExitValue = uiResult;
  return uiResult;
}
