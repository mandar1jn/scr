#pragma once

#include "BUQuaternion.h"
#include "wii/BUMatrix_wii.h"

class BUMatrix : public BUMatrix_Wii {
  public:
    void Decompose(BUVector3& _outScale, BUQuaternion& _outRot, BUVector3& _outTrans);

    BUMatrix() {}
    BUMatrix(bool) {}
};

class BUMatrix3 {
  public:
    void Invert(BUMatrix3& _Mat) const;
    void Transpose(BUMatrix3& _Mat) const;
    void Multiply(BUMatrix3& _pDest, const BUMatrix3& _pSrc) const;
    void Multiply(BUMatrix3& _pDest, float _fScalar) const;

    BUMatrix3() {}
    BUVector3& Right() {}
    BUVector3& Right() const {}
    BUVector3& Up() {}
    BUVector3& Up() const {}
    BUVector3& At() {}
    BUVector3& At() const {}

  private:
    float m[3];
};
