#pragma once
#include "BUCriticalSection.h"

template <typename T> class ArrayNode {
public:
  ArrayNode<T> *pNext;
  T *pFreeHead;
  int iNbUsed;
  int iMaxSize;
};

template <typename T, unsigned int C> class BUPool {
private:
  unsigned int muiFreeInArray;
  unsigned int muiAllocNb;
  T *mpNextInArray;
  ArrayNode<T> *mpArrayList;
  ArrayNode<T> *mpCurArray;
  ArrayNode<T> *mpFirstAvailableArray;
  BUCriticalSection mCritical;
  bool mbShouldDeleteHead;
  int miNbUsed;
  int miNbElementsAllocated;

public:
  void Init(unsigned int _uiInitNB) {}
  void AllocArray(unsigned int _uiNb) {}
  void Resize() {}
};
