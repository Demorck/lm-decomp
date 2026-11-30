#include "Sato/DustBase.hpp"
#include "Sato/saGrainControl.hpp"
#include "System/MathUtils.hpp"
#include "Unsorted/Player.hpp"
#include "dolphin/types.h"
#include "macros.h"
#include "types.h"

Player* fn_800AD39C(u32);

#define RANDF() (randomInt() / MAX_U32_IN_FLOAT)

static inline f32 randS() {
    return 1.0f - 2.0f * RANDF();
}

#define RANDS() randS()

static GrainParam sGrainParamTable[17] = {
    // Luigi's Breath
    {{2.0f, 1.2f, 2.0f}, 0.42f, 35, 2.6f, 0.05f, -0.001f, 0.96f, 0.96f, -1, 15, 0.27f, 28, 3, {0.0f, 0.0f, 0.0f}, 4.6f, 0.3f, 1430.0f, 0.8f, 0.2f, 0.0f, 0.0f, 3, 3, {0x7F, 0x7F, 0x7F, 0xC8}, 20.0f, 200.0f, 900.0f, 2, 5, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.7f, 0.0f, 0.6f}, 1.5f, 400, 2.0f, 0.022f, 0.0003f, 0.995f, 0.96f, -1, 10, 0.43f, 5, 3, {60.0f, 10.0f, 0.0f}, 3.2f, 0.1f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 3, 3, {0x7F, 0x7F, 0x7F, 0xC8}, 60.0f, 200.0f, 900.0f, 5, 100, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.7f, 0.0f, 0.6f}, 0.5f, 100, 2.0f, 2.5f, 1e-05f, 0.96f, 0.96f, 25, 25, 0.58f, 5, 8, {700.0f, 0.0f, 700.0f}, 0.25f, 0.1f, 500.0f, 0.2f, 0.05f, 0.029f, 500.0f, 3, 3, {0x7F, 0x7F, 0x7F, 0xC8}, 60.0f, 200.0f, 900.0f, 33, 0, 1, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{6.0f, 0.0f, 6.0f}, 1.6f, 100, 4.0f, 0.1f, 0.001f, 0.96f, 0.96f, 25, 50, 0.7f, 5, 6, {90.0f, 0.0f, 90.0f}, 4.0f, 0.35f, 400.0f, 0.2f, 0.05f, 0.029f, 500.0f, 3, 3, {0x7F, 0x7F, 0xBA, 0xC8}, 60.0f, 200.0f, 900.0f, 20, 100, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.0f, 0.0f, 0.0f}, 1.6f, 100, 0.0f, 0.15f, 0.001f, 0.96f, 0.96f, 25, 50, 1.0f, 3, 2, {70.0f, 0.0f, 70.0f}, 2.5f, 0.35f, 400.0f, 0.2f, 0.05f, 0.029f, 500.0f, 3, 3, {0x7F, 0x7F, 0xBA, 0xC8}, 60.0f, 200.0f, 900.0f, 3, 100, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{6.5f, 0.0f, 6.5f}, 1.6f, 100, 4.0f, 0.5f, 0.0f, 0.96f, 0.96f, 25, 50, 0.9f, 0, 100, {130.0f, 20.0f, 130.0f}, 4.0f, 0.35f, 400.0f, 0.2f, 0.05f, 0.029f, 500.0f, 3, 3, {0xE1, 0xCD, 0xB9, 0xC8}, 60.0f, 200.0f, 900.0f, 18, 100, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.7f, 0.0f, 0.6f}, 1.5f, 120, 2.0f, 0.05f, -0.001f, 0.995f, 0.96f, 50, 75, 0.28f, 5, 6, {120.0f, 0.0f, 120.0f}, 2.6f, 0.25f, 525.0f, 0.2f, 0.05f, 0.06f, 600.0f, 3, 3, {0x7F, 0x7F, 0x7F, 0xC8}, 60.0f, 200.0f, 900.0f, 9, 30, 3, 0.36f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.0f, 0.0f, 0.0f}, 0.5f, 100, 0.2f, 0.0035f, -0.0013f, 0.995f, 0.96f, 25, 25, 0.58f, 5, 3, {0.0f, 0.0f, 0.0f}, 3.5f, 0.2f, 830.0f, 0.2f, 0.05f, 0.004f, 218.0f, 3, 3, {0x23, 0x4B, 0xC8, 0xC8}, 60.0f, 200.0f, 900.0f, 8, 0, 10, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{0.0f, 0.0f, 0.0f}, 2.0f, 150, 0.2f, 0.0035f, -0.001f, 0.995f, 0.96f, 25, 25, 0.58f, 5, 3, {0.0f, 0.0f, 0.0f}, 3.5f, 0.2f, 830.0f, 0.2f, 0.05f, 0.004f, 218.0f, 3, 3, {0x4B, 0x4B, 0xC8, 0xC8}, 60.0f, 200.0f, 900.0f, 32, 50, 10, 0.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.5f, 5.0f}, 2.25f, 19, 30.0f, 0.19f, 0.01f, 0.99f, 0.99f, -1, 25, 0.11f, 0, 3, {0.0f, 0.0f, 0.0f}, 10.0f, 0.18f, 1050.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0xFF, 0xFF, 0xF4, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 3, 0.57f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.5f, 5.0f}, 1.5f, 36, 25.0f, 0.19f, 0.0345f, 0.964f, 0.964f, -1, 20, 0.9f, 0, 3, {0.0f, 0.0f, 0.0f}, 10.0f, 0.18f, 1050.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0x6F, 0x9D, 0x9A, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 1, 0.35f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.0f, 5.0f}, 1.45f, 25, 24.0f, 0.17f, -0.04f, 0.99f, 0.99f, -1, 25, 1.0f, 0, 5, {0.0f, 0.0f, 0.0f}, 15.0f, 0.42f, 2000.0f, 1.0f, 0.0f, 0.0f, 0.0f, 3, 3, {0xFF, 0x72, 0x35, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 0, 0.35f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.5f, 3.5f, 5.5f}, 3.0f, 30, 24.0f, 0.17f, 0.0f, 0.975f, 0.975f, -1, 15, 0.65f, 0, 5, {0.0f, 0.0f, 0.0f}, 15.0f, 0.42f, 2000.0f, 1.0f, 0.0f, 0.0f, 0.0f, 3, 3, {0xFF, 0x72, 0x37, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 2, 1.8f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.6f, 10.0f}, 3.0f, 45, 26.0f, 0.2f, -0.02f, 0.98f, 0.98f, 30, 15, 0.6f, 0, 2, {0.0f, 0.0f, 0.0f}, 10.0f, 0.18f, 1050.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0x78, 0x78, 0x78, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 1, 1.0f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.5f, 5.0f}, 1.4f, 36, 20.0f, 0.19f, -0.01f, 0.964f, 0.964f, -1, 20, 0.5f, 0, 2, {0.0f, 0.0f, 0.0f}, 3.15f, 0.18f, 1050.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0x97, 0x59, 0x81, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 1, 0.35f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{5.0f, 3.5f, 5.0f}, 0.73f, 36, 20.0f, 0.19f, -0.01f, 0.964f, 0.964f, -1, 20, 0.29f, 0, 1, {0.0f, 0.0f, 0.0f}, 2.9f, 0.18f, 1050.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0x32, 0x8D, 0x2A, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 1, 0.35f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    // 
    {{8.0f, 8.0f, 8.0f}, 0.64f, 36, 30.0f, 0.19f, -0.01f, 0.94f, 0.94f, -1, 17, 0.22f, 0, 1, {0.0f, 0.0f, 0.0f}, 4.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 500.0f, 3, 3, {0xFF, 0x81, 0x00, 0xFF}, 30.0f, 200.0f, 900.0f, 4, 0, 1, 0.35f, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

DustBase::DustBase() : _008(false) {}

void DustBase::init(u16 dustUnk1Count, u16 dustUnk2Count) {
    DustUnk1* dustUnk1 = mDustUnk1;
    DustUnk2* dustUnk2 = mDustUnk2;
    DustUnk1* nextUnk1 = dustUnk1 + 1;
    DustUnk2* nextUnk2 = dustUnk2 + 1;

    mActiveDustUnk2.init();

    mFreeDustUnk2.mHead = &mFreeDustUnk2.mSentinel;
    mFreeDustUnk2.mHead->mNext = dustUnk2;
    dustUnk2->mPrev = mFreeDustUnk2.mHead;
    for (u16 i = 0; i < dustUnk2Count; i++) {
        dustUnk2[i].mDustUnk1List.init();
        fn_8012B308(&dustUnk2[i]);
    }

    dustUnk2 = mDustUnk2;
    for (u8 i = 0; i < dustUnk2Count - 1; i++, dustUnk2++, nextUnk2++) {
        dustUnk2->mNext = nextUnk2;
        nextUnk2->mPrev = dustUnk2;
    }

    dustUnk2->mNext = mFreeDustUnk2.mHead;
    mFreeDustUnk2.mHead->mPrev = dustUnk2;

    mFreeDustUnk1.mHead = &mFreeDustUnk1.mSentinel;
    mFreeDustUnk1.mHead->mNext = dustUnk1;
    dustUnk1->mPrev = mFreeDustUnk1.mHead;
    for (u16 i = 0; i < dustUnk1Count - 1; i++, dustUnk1++, nextUnk1++) {
        dustUnk1->mNext = nextUnk1;
        nextUnk1->mPrev = dustUnk1;
    }
    
    dustUnk1->mNext = mFreeDustUnk1.mHead;
    mFreeDustUnk1.mHead->mPrev = dustUnk1;
}

DustUnk1* DustBase::popLast_00c() {
    DustUnk1* unk1;
    if ((unk1 = mFreeDustUnk1.mHead->mPrev) != mFreeDustUnk1.mHead) {
        unk1->mPrev->mNext = mFreeDustUnk1.mHead;
        mFreeDustUnk1.mHead->mPrev = unk1->mPrev;

        return unk1;
    }

    return nullptr;
}

bool DustBase::appendUnk1ToUnk2(DustUnk2* unk2, DustUnk1* unk1) {
    if (unk1 != nullptr) {
        unk2->mDustUnk1List.append(unk1);
        return true;
    }
    return false;
}

void DustBase::freeDustUnk1(DustUnk1* unk1) {
    saGrainList<DustUnk1>::unlink(unk1);
    mFreeDustUnk1.pushLast(unk1);
}

DustUnk2* DustBase::popLast_064() {
    DustUnk2* unk2;
    if ((unk2 = mFreeDustUnk2.mHead->mPrev) != mFreeDustUnk2.mHead) {
        unk2->mPrev->mNext = mFreeDustUnk2.mHead;
        mFreeDustUnk2.mHead->mPrev = unk2->mPrev;

        return unk2;
    }

    return nullptr;
}

DustUnk2* DustBase::pushFirst_220(DustUnk2* node) {
    if (node != nullptr) {
        node->mNext = mActiveDustUnk2.mHead;
        node->mPrev = mActiveDustUnk2.mHead->mPrev;
        node->mPrev->mNext = node;
        mActiveDustUnk2.mHead->mPrev = node;
        return node;
    }

    return nullptr;
}

void DustBase::fn_80127B5C(DustUnk2* node) {
    DustUnk1* current = node->mDustUnk1List.mHead->mNext;
    if (current != node->mDustUnk1List.mHead) {
        do {
            DustUnk1* next = current->mNext;
            freeDustUnk1(current);
            current = next;
        } while (current != node->mDustUnk1List.mHead);
    }

    node->mPrev->mNext = node->mNext;
    node->mNext->mPrev = node->mPrev;
    node->mNext = mFreeDustUnk2.mHead;
    node->mPrev = mFreeDustUnk2.mHead->mPrev;
    mFreeDustUnk2.mHead->mPrev->mNext = node;
    mFreeDustUnk2.mHead->mPrev = node;
}

void DustBase::sortActiveDustUnk2() {
    DustUnk2* node = mActiveDustUnk2.mHead->mNext;
    if (node == mActiveDustUnk2.mHead) return;

    node = node->mNext;
    if (node == mActiveDustUnk2.mHead) return;

    DustUnk2* next = node;
    DustUnk2* current = node;

    while (current != mActiveDustUnk2.mHead) {
        while (current->mPrev->_1A0.z > current->_1A0.z) {
            swapAdjacentDustUnk2(current->mPrev, current);
            if (current->mPrev == mActiveDustUnk2.mHead) break;
        }
        next = next->mNext;
        current = next;
    }
}

void DustBase::swapAdjacentDustUnk2(DustUnk2* a, DustUnk2* b) {
    a->mPrev->mNext = b;
    b->mNext->mPrev = a;

    DustUnk2* aPrev = a->mPrev;
    a->mNext = b->mNext;
    a->mPrev = b;
    b->mNext = a;
    b->mPrev = aPrev;
}

bool DustBase::fn_80127CDC(DustUnk2* unk2, GrainParam* param) {
    if (appendUnk1ToUnk2(unk2, mFreeDustUnk1.popLast()) == true) {
        DustUnk1* unk1 = unk2->mDustUnk1List.mHead->mPrev;
        DustPTMFPlaceholder_164 func = unk2->_ptmf164;
        (this->*func)(unk2, unk1);

        Vec vec = {0.0f, 0.0f, 0.0f};
        vec.x = unk2->_18.x + param->_00.x * RANDS();
        vec.y = unk2->_18.y + param->_00.y * RANDS();
        vec.z = unk2->_18.z + param->_00.z * RANDS();

        unk1->_0C = gZeroVec;
        unk1->_18 = vec;
        unk1->mInactive = false;
        unk1->mLifeTime = param->mLifeTime;
        unk1->_26 = 65535.0f * RANDF();
        unk1->_28 = param->_40 * RANDS();
        unk1->_2C = 360.0f * RANDF();
        unk1->_30 = 0.0f;
        unk1->_38 = 0.0f;
        unk1->_3C = 0.0f;
        unk1->_44 = 0;

        f32 sign = RANDS();
        if (sign >= 0.0f) {
            unk1->_34 = 1.0f;
        } else {
            unk1->_34 = -1.0f;
        }
        unk1->_48 = 0;
        
        return true;
    }
    return false;
}

bool DustBase::fn_80127FF4(DustUnk2* unk2, GrainParam* param) {
    if (appendUnk1ToUnk2(unk2, mFreeDustUnk1.popLast()) == true) {
        DustUnk1* unk1 = unk2->mDustUnk1List.mHead->mPrev;
        unk1->_00 = unk2->_1A0;

        Vec vec = {0.0f, 0.0f, 0.0f};
        vec.x = unk2->_18.x + param->_7C * RANDS();
        vec.y = unk2->_18.y + param->_80 * RANDS();
        vec.z = unk2->_18.z + param->_84 * RANDS();

        unk1->_18 = vec;
        unk1->_0C = gZeroVec;
        unk1->mInactive = false;
        unk1->mLifeTime = param->mLifeTime;
        unk1->_26 = 65535.0f * RANDF();
        f32 s = RANDS();
        unk1->_28 = param->_40 * s;
        unk1->_2C = 360.0f * RANDF();
        unk1->_30 = (1.0f + param->_90) * RANDF();
        unk1->_34 = param->_9C;
        unk1->_3C = param->_98;
        unk1->_44 = 0;
        unk1->_48 = 0;
        
        return true;
    }

    return false;
}

void DustBase::fn_801282D8(DustUnk2* unk2) {
    DustUnk1* unk1 = unk2->mDustUnk1List.mHead->mNext;
    if (unk1 != unk2->mDustUnk1List.mHead) {
        GrainParam* param = &unk2->mParam;
        Player* player = fn_800AD39C(0);
        if (player->_A8 != nullptr && unk2->_1ac < 9) {
            unk2->_ptmf14c = &DustBase::fn_8012989C;
        } else {
            unk2->_ptmf14c = &DustBase::fn_80129BC0;
        }

        unk2->_24 = param->_0C * _3DC._10;
        do {
            DustUnk1* next = unk1->mNext;
            if ((this->*unk2->_ptmf14c)(unk1, unk2, _450->_1C, _450->_20, _450->_24, _450->_40, _450->_54) == TRUE) {
                unk1 = next;
            } else if ((this->*unk2->_ptmf158)(unk2, unk1) == TRUE) {
                unk1 = next;
            } else {
                unk1 = unk1->mNext;
            }
        } while (unk1 != unk2->mDustUnk1List.mHead);
    }
}

void DustBase::fn_8012B308(DustUnk2* dustUnk2) {
    dustUnk2->_2E = 0;
}


// For DustUnk2->_ptmf1B0 used in fn_8012E350 which is in DustlvlMgr
f32 fn_8012BEC8(f32 a, f32 b, f32 c) {
    f32 x = b * a;
    return c + x;
}


Unk3DC::Unk3DC(): _0C(480.0), _10(40.0) {}
