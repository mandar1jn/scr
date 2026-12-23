#pragma once

class BUTimerBC {
  public:
    static float sfInvFrequency;
    static float sfFrequency;
};

class BUTimerImp : public BUTimerBC {
  public:
    void ReadCounter(unsigned long long& _counter);
};

class BUTimerInit {
  public:
    BUTimerInit();

    static BUTimerInit gTimerInit;
};

class BUTimer : public BUTimerImp {
  public:
    BUTimer(bool) {}
    void Start() {}
    void Stop() {}
    void Reset() {}
    float GetTime() {}
    float TimeFromHiResTime(unsigned long long) {}

  private:
    unsigned long long mui64Elapsed;
    unsigned long long mui64StartTime;
    unsigned int muiFlags;
    unsigned long long mui64MarkElapsed;
    unsigned long long mui64MarkStartTime;
    unsigned long long mui64PauseTime;
};
