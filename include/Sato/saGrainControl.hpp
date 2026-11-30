#ifndef SA_GRAIN_CONTROL
#define SA_GRAIN_CONTROL

#include "types.h"
#include <dolphin/types.h>

template <typename T>
struct saGrainList {
    void init() {
        mHead = &mSentinel;
        mHead->mNext = mHead;
        mHead->mPrev = mHead;
    }

    void append(T* node) {
        T* head = mHead;
        node->mNext = head;
        node->mPrev = head->mPrev;
        head->mPrev->mNext = node;
        head->mPrev = node;
    }

    void pushLast(T* node) {
        node->mNext = mHead;
        node->mPrev = mHead->mPrev;
        mHead->mPrev->mNext = node;
        mHead->mPrev = node;
    }

    T* popLast() {
        T* node = mHead->mPrev;
        if (node != mHead) {
            node->mPrev->mNext = mHead;
            mHead->mPrev = node->mPrev;
            return node;
        }

        return nullptr;
    }

    static void unlink(T* node) {
        node->mPrev->mNext = node->mNext;
        node->mNext->mPrev = node->mPrev;
    }

    T mSentinel;
    T* mHead;
};


template<typename Control, typename Param>
class saGrainControl {
public:
    void init(u16 paramCount, u16 controlCount);


    /* 0x00 */ Control* mControls;
    /* 0x04 */ Param* mParams;
    /* 0x08 */ saGrainList<Param> mListParam;
    saGrainList<Control> mControlList;
    saGrainList<Control> mControlList2;
};

template<typename Control, typename Param>
void saGrainControl<Control, Param>::init(u16 paramCount, u16 controlCount) {
    Param* param = mParams;
    Control* control = mControls;
    Param* nextParam = param + 1;
    Control* nextControl = control + 1;

    mControlList2.init();
    
    mControlList.mHead = &mControlList.mSentinel;
    mControlList.mHead->mNext = control;
    control->mPrev = mControlList.mHead;
    for (u16 i = 0; i < controlCount; i++, control++) {
        control->mParams.init();
    }

    control = mControls;
    for (u8 i = 0; i < controlCount - 1; i++, control++, nextControl++) {
        control->mNext = nextControl;
        nextControl->mPrev = control;
    }
    control->mNext = mControlList.mHead;
    mControlList.mHead->mPrev = control;

    mListParam.mHead = &mListParam.mSentinel;
    mListParam.mHead->mNext = param;
    param->mPrev = mListParam.mHead;
    for (u16 i = 0; i < paramCount - 1; i++, param++, nextParam++) {
        param->mNext = nextParam;
        nextParam->mPrev = param;
    }
    param->mNext = mListParam.mHead;
    mListParam.mHead->mPrev = param;
}

#endif
