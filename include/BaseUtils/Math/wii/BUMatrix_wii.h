#pragma once

#include "Math/BUMatrix_BC.h"

class BUMatrix_Wii : BUMatrix_BC {
  public:
    BUMatrix_Wii() {}
    BUMatrix_Wii(bool) {}
    BUMatrix_Wii(float _f00, float _f01, float _f02, float _f03, float _f10, float _f11, float _f12, float _f13, float _f20,
      float _f21, float _f22, float _f23, float _f30, float _f31, float _f32, float _f33) {}
    void TransformPoint(BUVector3& _dest, const BUVector3& _src) const {}
    void TransformVector(BUVector3& _dest, const BUVector3& _src) {}
    void Rotate(const BUVector3& _axis, float _fAngle) {}
    void Invert(BUMatrix_Wii& _pDest) const {}
    void Multiply(BUMatrix_Wii& _Dest, const BUMatrix_Wii& _Src) const {}
    void MultiplyAlreadyTransposed(BUMatrix_Wii& _Dest, const BUMatrix_Wii& _Src) const {}
};
