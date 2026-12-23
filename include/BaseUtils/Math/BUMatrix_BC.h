#pragma once
#include "BUQuaternion.h"
#include "BUShapes.h"
#include "BUVector.h"

class BUMatrixLine {
  public:
    float x;
    float y;
    float z;
    float w;
};

class BUMatrix_BC {
  public:
    void Normalize();
    void ToQuat(BUQuaternion& _quat) const;
    void ComputeClipPlanes(BUPlane* _pPlanes) const;
    void MakeOrthoNormal(const BUVector3* _pUp, const BUVector3* _pAt, const BUVector3* _pTrans);
    bool IsIdentical(const BUMatrix_BC& _m, float _fEpsilon) const;
    void GetFaceCameraMat(BUMatrix_BC& _result, const BUMatrix_BC& _cameraMat, const BUMatrix_BC* _pParentMatrix,
      unsigned int _uiFlags) const;

    BUVector3& Trans() {}
    BUVector3& Up() {}
    BUVector3& Right() {}
    BUVector3& At() {}
    BUVector3& Trans() const {}
    BUVector3& Up() const {}
    BUVector3& Right() const {}
    BUVector3& At() const {}
    void SetIdentity() {}
    void FromQuat(float fXX, float fXY, float fXZ, float fXW) {}
    BUVector3& Row(unsigned int) const {}
    BUVector4& operator[](int) const {}

  protected:
    union {
        BUMatrixLine lines[4];
        float m[4];
    };
};
