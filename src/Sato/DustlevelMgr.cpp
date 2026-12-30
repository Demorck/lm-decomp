#include "Sato/DustlevelMgr.hpp"
#include "Koga/GameModeUtil.hpp"
#include "Sato/GasEffect.hpp"
#include "Sato/saGrainControl.hpp"
#include "System/MathUtils.hpp"
#include "macros.h"
#include <dolphin/mtx.h>

u16* fn_8001CEAC(u32, u32);
u8 fn_8002EC58(u32);

// From GasEffect.cpp
f32 fn_8012BEC8(f32, f32, f32);
f32 fn_8012BED4(f32, f32, f32);

dummy_float_data()
enemies_float_data()

static f32 lbl_804D5A00 = 60.0f;
static f32 lbl_804D5A04 = 0.085f;
static f32 lbl_804D5A08 = 0.5f;
static u8 lbl_804D5A0C = 10;
static f32 lbl_804D5A10 = 0.98f;

static u8 lbl_80377900[0x400] ATTRIBUTE_ALIGN(32) = {
#include "dust/lbl_80377900.inc"
};

GrainParam Dust::sGrainParams[5] = {
    {{0.3f, 1.0f, 0.0f}, 1.07f, 140, 3.0f, 0.0217f, 0.0003f, 0.98f, 0.93f, -1, 20, 1.0f, 5, 3, {80.0f, 80.0f,
     100.0f}, 3.2f, 0.34f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 207, 91, {0x96, 0x96, 0x96, 0xCF}, 60.0f, 300.0f,
     850.0f, 0, 0, 5, 0.1271f, 4, 18.0f, 1.0f, 10.0f, 0.2f, 0.2f, 0.22f, 0.5f, 1.0357f, 1.035f, 0.0f, 0.0f},

    {{0.3f, 1.0f, 0.0f}, 0.8f, 210, 3.0f, 0.0217f, 0.0003f, 0.97f, 0.93f, -1, 20, 1.0f, 5, 3, {80.0f, 80.0f,
     100.0f}, 3.2f, 0.3f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 207, 91, {0x96, 0x96, 0x96, 0xCF}, 60.0f, 300.0f,
     850.0f, 0, 0, 5, 0.114f, 4, 18.0f, 1.0f, 10.0f, 0.2f, 0.24f, 0.22f, 0.5f, 1.489f, 1.035f, 0.0f, 0.0f},

    {{0.3f, 2.0f, 0.0f}, 0.93f, 370, 3.0f, 0.0217f, 0.0003f, 0.97f, 0.93f, -1, 20, 1.0f, 5, 3, {80.0f, 80.0f,
     100.0f}, 3.2f, 0.27f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 207, 91, {0x96, 0x96, 0x96, 0xCF}, 60.0f, 300.0f,
     850.0f, 0, 0, 5, 0.106f, 5, 18.0f, 3.0f, 10.0f, 0.18f, 0.1f, 0.22f, 0.5f, 1.611f, 1.0085f, 0.0f, 0.0f},

    {{0.3f, 3.0f, 0.0f}, 1.37f, 510, 3.0f, 0.0175f, 0.0003f, 0.97f, 0.93f, -1, 20, 1.0f, 5, 3, {80.0f, 80.0f,
     100.0f}, 3.2f, 0.2f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 207, 91, {0x96, 0x96, 0x96, 0xCF}, 60.0f, 300.0f,
     850.0f, 0, 0, 5, 0.169f, 3, 18.0f, 6.0f, 10.0f, 0.1f, 0.327f, 0.22f, 0.5f, 1.48f, 1.0085f, 0.0f, 0.0f},

    {{0.3f, 1.0f, 0.0f}, 1.4f, 1300, 3.0f, 0.0175f, 0.0003f, 0.97f, 0.93f, -1, 20, 1.0f, 5, 3, {80.0f, 80.0f,
     100.0f}, 3.2f, 0.2f, 998.0f, 0.2f, 0.05f, 0.029f, 500.0f, 207, 91, {0x96, 0x96, 0x96, 0xCF}, 60.0f, 300.0f,
     850.0f, 0, 0, 5, 0.169f, 3, 18.0f, 6.0f, 10.0f, 0.1f, 0.327f, 0.22f, 0.5f, 1.48f, 1.0085f, 0.0f, 0.0f},
};

Dust sDust;
static DustlevelMgr sDustlevelMgr;

inline DustlevelMgr::DustlevelMgr() {
    _90 = &sDust;
}


Dust::Dust() {
    mIsDisabled = false;
    _459 = false;
    _45C = 0.98f;
    _460 = 0.36f;
    _464 = sGrainParams;
    mBaseType = 0;
    _468 = &gZeroVec;
    _46C = &gZeroVec;
    _470 = 0.0f;
}

void Dust::fn_8012E350() {
    if (_450->_59) {
        _450->_5B++;
        if (_450->_5B > lbl_804D5A0C) {
            _450->_5A = true;
            _450->_5B = 0;
        }
    } else {
        _450->_5A = false;
        _450->_5B = 0;
    }

    if (_450->_5A || _450->_48 > 0.0f) {
        u8 count = fn_8002EC58(_450->_50);

        if (_450->_5A && count < 2) {
            count = 2;
        }

        if (count == 0) {
            return;
        }

        GasEmitter* emitter = fn_8012F25C();
        if (emitter != nullptr) {
            if (_450->_5A) {
                emitter->_3E = true;
                emitter->_ptmf1B0 = fn_8012BED4;
            } else {
                emitter->_3E = false;
                emitter->_ptmf1B0 = fn_8012BEC8;
            }

            emitter->_148 = _450;
            if (_450->_5A) {
                emitter->_148->mSpeed *= 2.0f;
            }

            u8 level = count + mBaseType;
            if (level > 5) {
                level = 5;
            }

            fn_8012E614(emitter, level, _450->_5C);
        }
    }

    if (_454->_59) {
        _454->_5B++;
        if (_454->_5B > lbl_804D5A0C) {
            _454->_5A = true;
            _454->_5B = 0;
        }
    } else {
        _454->_5A = false;
        _454->_5B = 0;
    }

    if (_454->_48 > 0.0f) {
        u8 count = fn_8002EC58(_454->_50);

        if (_454->_5A && count < 2) {
            count = 2;
        }

        if (count == 0) {
            return;
        }

        GasEmitter* emitter = fn_8012F25C();
        if (emitter != nullptr) {
            if (_454->_5A) {
                emitter->_3E = true;
                emitter->_ptmf1B0 = fn_8012BED4;
            } else {
                emitter->_3E = false;
                emitter->_ptmf1B0 = fn_8012BEC8;
            }

            emitter->_148 = _454;
            if (_454->_5A) {
                emitter->_148->mSpeed *= 2.0f;
            }

            u8 type = count + mBaseType;
            if (type > 5) {
                type = 5;
            }
            
            fn_8012E614(emitter, type, _454->_5C);
        }
    }
}

void Dust::fn_8012E614(GasEmitter* emitter, u8 type, u8 param2) {
    Vec pos;
    f32 funk;

    emitter->_038 = type;
    emitter->mParam = sGrainParams[type - 1];
    calcForceThreshold(emitter);
    emitter->mIsActive = true;

    GrainParam* param = &emitter->mParam;
    Vec size = param->_34;
    u16 countX = 6;
    u16 countZ = 6;

    if (param2) {
        PSVECScale(&size, &size, lbl_804D5A08);
        countX = 3;
        countZ = 3;
    }

    
    f32 halfX = 0.5f * size.x;
    f32 halfZ = 0.5f * size.z;
    f32 startX = -halfX;
    f32 startZ = -halfZ;
    f32 divX = countX - 1;
    f32 divZ = countZ - 1;
    f32 stepX = size.x / divX;
    f32 stepZ = size.z / divZ;

    emitter->mInitVel.x = param->_90 * emitter->_148->mSpeed;
    emitter->mInitVel.y = emitter->_ptmf1B0(emitter->_148->mSpeed, param->_88, param->_8C);
    emitter->mInitVel.z = param->_90 * emitter->_148->mSpeed;
    param->_A4 = 0.0f;
    param->_A0 = param->_0C * param->_94;
    emitter->mSpawnPos = *emitter->_148->mPos;
    emitter->mSpawnPos.x += emitter->_148->mDir.x * param->mCurrentVelRange.x;
    emitter->mSpawnPos.x += param->mCurrentVelRange.z;
    emitter->mSpawnPos.y += param->mCurrentVelRange.y;

    for (u16 z = 0; z < countZ; z++) {
        funk = 0.5f * (z * stepZ);
        for (u16 x = 0; x < countX; x++) {
            pos.x = emitter->mSpawnPos.x + (startX + 0.5f * (x * stepX) * (1.0f + randF()));
            pos.y = emitter->mSpawnPos.y;
            pos.z = emitter->mSpawnPos.z + (startZ + funk * (1.0f + randF()));
            spawnGrainAt(emitter, param, &pos);
        }
    }
}


bool Dust::spawnGrainAt(GasEmitter* emitter, GrainParam* param, Vec* pos) {
    if (addGrainToEmitter(emitter, takeFreeGrain()) == 1) {
        GasGrain* grain = emitter->mGrainList.mHead->mPrev;
        grain->mPos = *pos;

        Vec vel;
        Vec dir;
        PSVECSubtract(pos, &emitter->mSpawnPos, &vel);
        if (VECMag(&vel) > 0.0f) PSVECNormalize(&vel, &dir);

        PSVECScale(&dir, &vel, emitter->mInitVel.x + param->mVelRange.x * randS());
        vel.y = emitter->mInitVel.y + param->mVelRange.y * randF();

        grain->mAccel = gZeroVec;
        grain->mVel = vel;
        grain->_40 = 0;
        grain->_44 = 0;
        grain->mLifeTime = param->mLifeTime;
        grain->mSinAngle = 65535.0f * randF();
        grain->mAngularVel = param->mAngularVelRange * (1.0f - 2.0f * randF());
        grain->mAngle = 360.0f * randF();
        grain->_30 = 0.0f;
        grain->mScale = 0.0f;
        grain->_3C = 1.0f;
        if (randS() >= 0.0f) {
            grain->_34 = 1.0f;
        } else {
            grain->_34 = -1.0f;
        }
        grain->mState = GAS_INACTIVE;

        return true;
    }
    
    return false;
}

void Dust::update() {
    if (mIsDisabled != 0) return;
    fn_8012E350();

    GasEmitter* current = mActiveGasEmitter.mHead->mNext;
    if (current != mActiveGasEmitter.mHead) {
        do {
            GasEmitter* next = current->mNext;
            if ((*fn_8001CEAC(current->_30, 0) & 1) == 0) {
                current->mIsActive = 0;
            }

            if (fn_8012F9C8(current) == 1) {
                current = current->mNext;
            } else {
                current = next;
            }
        } while (current != mActiveGasEmitter.mHead);
    }

    sortActiveEmitter();
}

u32 DustlevelMgr::calcCurrentLevel() {
    u32 result = 0;
    Vec* pos = _90->_450->mPos;
    DustlevelControl* control = mControlList.mHead->mNext;
    DustlevelParam* head = control->mParams.mHead;

    DustlevelParam* node = head->mNext;
    if (node != head) {
        Vec diff;
        PSVECSubtract(pos, &node->mPos, &diff);
        f32 bestMagnitude = VECMag(&diff);
        if (bestMagnitude <= (f32)node->mRadius) {
            result = node->mLevel;
        }

        node = node->mNext;
        if (node != control->mParams.mHead) {
            do {
                PSVECSubtract(pos, &node->mPos, &diff);
                f32 currentMagnitude = VECMag(&diff);
                if (currentMagnitude <= (f32)node->mRadius && currentMagnitude < bestMagnitude) {
                    result = node->mLevel;
                    bestMagnitude = currentMagnitude;
                }
                node = node->mNext;
            } while (node != control->mParams.mHead);
        }
    }

    return result;
}

BOOL DustlevelMgr::vt_0C(ToolDataRef*) { return true; }
BOOL DustlevelMgr::vt_10(ToolDataRef*) { return true; }

// It uses some stuff in BSS here but it something like that
void DustlevelMgr::setup() {
    Koga::GameModeUtil::addJmpReceiver(&sDustlevelMgr);
    sDustlevelMgr.mControls = new DustlevelControl[1];
    sDustlevelMgr.mParams = new DustlevelParam[30];
    sDustlevelMgr.init(30, 1);
    sDust.create(1500, 80);
}
