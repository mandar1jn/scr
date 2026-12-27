#pragma once

class BUThread;

class BUThreadBC {
private:
  BUThreadBC();
  ~BUThreadBC();
  void StopThread();

  static void SetExtraStackSize(unsigned int _uiSize);
  static unsigned int DefaultPostStartFn(BUThread *_pThread);
  static unsigned int DefaultThreadFn(BUThread *_pThread);
  unsigned int RunThread();

private:
  unsigned int muiLastExitValue;
  unsigned int muiAffinityMask;
  bool mbStop;
  bool mbIsRunning;
  bool mbJoined;
  unsigned int (*mpPostStartFunc)(class BUThread *);
  char mszName[0x40];

  static unsigned int (*mpStaticStartFunc)(BUThread *_pThread);
  static unsigned int msuiThreadExtraStackSize;
};

class BUThreadImp : public BUThreadBC {};
class BUThread : public BUThreadImp {};
