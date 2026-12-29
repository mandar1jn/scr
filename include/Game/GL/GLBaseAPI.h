#pragma once

class GLBaseAPI {
  public:
    ~GLBaseAPI();
    void Init();
};

template <typename T, const char* name>
class GLBaseAPI_t : public GLBaseAPI {
  public:
    virtual ~GLBaseAPI_t<T, name>() {}

    virtual void* GetAPIStruct() {
        return &this->mAPI;
    }

    virtual unsigned int GetAPISize() {
        return sizeof(T) / 4;
    }

    virtual void InitAPI();

    virtual const char* GetAPIName() {
        return name;
    }

    virtual unsigned int (*GetOutputNotInitFn())();
    unsigned int OutputNotInitError() {
        return 0;
    };

    T mAPI;
};
