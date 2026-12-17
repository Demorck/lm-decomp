#include "Sato/GasEffect.hpp"
#include <JSystem/JGeometry/JGVec3.hpp>
#include "Koga/800E9568.hpp"
#include "Koga/CharacterEventObserver.hpp"
#include "Sato/EnThought.hpp"
#include "Sato/saGrainControl.hpp"
#include "System/Camera.hpp"
#include "System/MathUtils.hpp"
#include "System/Memory.hpp"
#include "System/Scenes/MainGameScene.hpp"
#include "System/Scenes/MapNumber.hpp"
#include "Unsorted/Player.hpp"
#include "Unsorted/PlayerInteraction.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "Unsorted/804D8BF0.hpp"
#include "Unsorted/Character.hpp"
#include <dolphin/gx/GXCull.h>
#include <dolphin/gx/GXDispList.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXLighting.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXTransform.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>
#include "macros.h"
#include "types.h"

// Extern stuff
struct Unk_803767fc;

void fn_80016C98(u32, Vec*, GXColor, u16, u16);
u32 fn_80017ADC(JGeometry::TVec3f, int);
void fn_80017EC0(u32, Vec*, Vec*);
s32 fn_8001CE1C(u32, u32);
u16* fn_8001CEAC(u32, u32);
bool fn_800AC194(Unk_803767fc*, Vec*, GasGrain*, s32, Vec*);
u32 fn_800AC2B4(Character*);

void fn_800BCEF8(void*, u32);
void fn_800BD1EC(void*, void*, u32);

void stopEmitter(GasEmitter*, bool);
void fn_8012D91C(u32, Vec*, bool, f32);

s32 fn_8012DB68(s32, s32);
Unk450* fn_8014586C();
Unk450* fn_8014587C();
void fn_80148144();
void fn_801481CC();
bool fn_801482D4(s32);
void fn_8015D0FC(Vec*, s32, s32);
void fn_8016EF10(void*);
void fn_8016F0E4(void*, GasGrain*);


struct Unk80128fcc_1 {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ void* _04;
    /* 0x08 */ Vec* _08;
    /* 0x0C */ u8 _0C[4];
    /* 0x10 */ Vec _10;
    /* 0x1C */ u8 _1C[0x30 - 0x1C];
};

struct Unk80128fcc_2 {
    /* 0x00 */ Vec mPos;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ Vec mVel;
};

// .bss (and too big so the compiler need to take the address with lis+addi)
extern Vec lbl_80377D00[4];
extern f32 lbl_80377D30[4][2];
extern u8 lbl_80377D60[0x20];
extern Unk_804D8BF0_wrapper* lbl_804D8BF0;

extern u8 lbl_803DAAEC[0x20];
extern u8 lbl_803DAB0C[0x20];
extern u8 lbl_803DAB2C[0x20];

//

static GasBase sGas;

dummy_float_data()
enemies_float_data()
static const Vec lbl_8020CBA8 = {0.0f, 1.0f, 0.0f};
static const Vec lbl_8020CBB4 = {0.0f, 1.0f, 0.0f};
static Vec lbl_80374B78 = {0.0f, -1.0f, 0.0f};

// TODO: Region static_data
static u8 lbl_80374BA0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_80374BA0.inc"
};

static u8 lbl_80374FA0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_80374FA0.inc"
};

static u8 lbl_803753A0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_803753A0.inc"
};

static u8 lbl_803757A0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_803757A0.inc"
};

static u8 lbl_80375BA0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_80375BA0.inc"
};

static u8 lbl_80375FA0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_80375FA0.inc"
};

static u8 lbl_803763A0[0x400] ATTRIBUTE_ALIGN(32) = {
#include "gas/lbl_803763A0.inc"
};

static u8* lbl_803767A0[7] = {
    lbl_80374BA0, lbl_80374FA0, lbl_803753A0, lbl_803757A0, lbl_80375BA0, lbl_80375FA0, lbl_803763A0,
};

static GXTexMapID lbl_803767BC[7] = {GX_TEXMAP0, GX_TEXMAP1, GX_TEXMAP2, GX_TEXMAP3, GX_TEXMAP4, GX_TEXMAP5, GX_TEXMAP6};
static Vec lbl_803767D8 = {2.0f, 1.2f, 2.0f};
Vec lbl_803767E4 = {100.0f, 100.0f, 100.0f};
static Vec lbl_803767F0 = {0.0f, 0.0f, 0.0f};

struct Unk_803767fc {
    u32 _00;
    u32 _04;
    Vec* _08;
};

Unk_803767fc lbl_803767FC = {1, 0, &lbl_803767E4};

struct GasEvent : public Koga::CharacterEvent {
    GasEvent() : Koga::CharacterEvent(Koga::CharacterEvent::MESSAGE_TRUE) {}
};

static f32 sMaxGrainSpeed = 25.0f;
static f32 sBaseSpeedScale = 1.0f;
static f32 sNormalVelScale = 5.0f;
static f32 sMinVelScale = 3.0f;
static f32 lbl_804D592C = 0.5f;
static f32 lbl_804D5930 = 150.0f;
static f32 sMinScaleThreshold = 0.5f;
static f32 sEmitterType9OffsetY = 80.0f;
static Koga::CharacterEvent::Message sMessageSprayedWithIce = Koga::CharacterEvent::MESSAGE_SPRAYED_WITH_ICE;
static Koga::CharacterEvent::Message sMessageSprayedWithFire = Koga::CharacterEvent::MESSAGE_SPRAYED_WITH_FIRE;
static u8 sMaxSpawnCount = 10;
static GXColor sFireColor = {0xDC, 0x6E, 0x32, 0xFF};
static GXColor sIceColor = {0x32, 0x92, 0xAF, 0xFF};
static GXColor sGasColor = {0x00, 0xFA, 0x00, 0xFF};
static s16 lbl_804D5954 = 300;
static f32 lbl_804D5958 = 1.25f;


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

struct Unk_8012A904 {
    /* 0x00 */ f32 mSpeed;
    /* 0x04 */ f32 mVelRangeX;
    /* 0x08 */ f32 mVelRangeY;
    /* 0x0C */ u8 mSpawnCount;
    /* 0x0D */ u8 mEmitDuration;
    /* 0x0E */ u8 mWaitDuration;
};

static Unk_8012A904 sUnkTable[3] = {
    {1.6f, 1.3f, 0.94f, 1, 20, 10},
    {2.6f, 2.0f, 1.2f, 3, 16, 12},
    {3.0f, 2.0f, 1.7f, 6, 20, 8},
};

///

inline GasEmitter* GasBase::createEmitter(GAS_TYPE type, Vec* pos, Vec* vel) {
    GasEmitter* grain = addEmitterToActiveList(takeFreeEmitter());
    if (grain != nullptr) {
        grain->mType = type;
        grain->mParam = sGrainParamTable[grain->mType];
        calcForceThreshold(grain);
        initEmitter(pos, vel, grain);
    }
    return grain;
}

GasBase::GasBase() : mIsPaused(false) {}

void GasBase::init(u16 grainCount, u16 emitterCount) {
    GasGrain* currentGrain = mGasGrain;
    GasEmitter* currentEmitter = mGasEmitter;
    GasGrain* nextGrain = currentGrain + 1;
    GasEmitter* nextEmitter = currentEmitter + 1;

    mActiveGasEmitter.init();

    mFreeGasEmitter.mHead = &mFreeGasEmitter.mSentinel;
    mFreeGasEmitter.mHead->mNext = currentEmitter;
    currentEmitter->mPrev = mFreeGasEmitter.mHead;
    for (u16 i = 0; i < emitterCount; i++) {
        currentEmitter[i].mGrainList.init();
        resetSpawnTimer(&currentEmitter[i]);
    }

    currentEmitter = mGasEmitter;
    for (u8 i = 0; i < emitterCount - 1; i++, currentEmitter++, nextEmitter++) {
        currentEmitter->mNext = nextEmitter;
        nextEmitter->mPrev = currentEmitter;
    }

    currentEmitter->mNext = mFreeGasEmitter.mHead;
    mFreeGasEmitter.mHead->mPrev = currentEmitter;

    mFreeGasGrain.mHead = &mFreeGasGrain.mSentinel;
    mFreeGasGrain.mHead->mNext = currentGrain;
    currentGrain->mPrev = mFreeGasGrain.mHead;
    for (u16 i = 0; i < grainCount - 1; i++, currentGrain++, nextGrain++) {
        currentGrain->mNext = nextGrain;
        nextGrain->mPrev = currentGrain;
    }
    
    currentGrain->mNext = mFreeGasGrain.mHead;
    mFreeGasGrain.mHead->mPrev = currentGrain;
}

GasGrain* GasBase::takeFreeGrain() {
    GasGrain* currentGrain;
    if ((currentGrain = mFreeGasGrain.mHead->mPrev) != mFreeGasGrain.mHead) {
        currentGrain->mPrev->mNext = mFreeGasGrain.mHead;
        mFreeGasGrain.mHead->mPrev = currentGrain->mPrev;

        return currentGrain;
    }

    return nullptr;
}

bool GasBase::addGrainToEmitter(GasEmitter* emitter, GasGrain* grain) {
    if (grain != nullptr) {
        emitter->mGrainList.append(grain);
        return true;
    }
    return false;
}

void GasBase::freeGrain(GasGrain* grain) {
    saGrainList<GasGrain>::unlink(grain);
    mFreeGasGrain.pushLast(grain);
}

GasEmitter* GasBase::takeFreeEmitter() {
    GasEmitter* currentEmitter;
    if ((currentEmitter = mFreeGasEmitter.mHead->mPrev) != mFreeGasEmitter.mHead) {
        currentEmitter->mPrev->mNext = mFreeGasEmitter.mHead;
        mFreeGasEmitter.mHead->mPrev = currentEmitter->mPrev;

        return currentEmitter;
    }

    return nullptr;
}

GasEmitter* GasBase::addEmitterToActiveList(GasEmitter* emitter) {
    if (emitter != nullptr) {
        emitter->mNext = mActiveGasEmitter.mHead;
        emitter->mPrev = mActiveGasEmitter.mHead->mPrev;
        emitter->mPrev->mNext = emitter;
        mActiveGasEmitter.mHead->mPrev = emitter;
        return emitter;
    }

    return nullptr;
}

void GasBase::freeEmitter(GasEmitter* emitter) {
    GasGrain* current = emitter->mGrainList.mHead->mNext;
    if (current != emitter->mGrainList.mHead) {
        do {
            GasGrain* next = current->mNext;
            freeGrain(current);
            current = next;
        } while (current != emitter->mGrainList.mHead);
    }

    emitter->mPrev->mNext = emitter->mNext;
    emitter->mNext->mPrev = emitter->mPrev;
    emitter->mNext = mFreeGasEmitter.mHead;
    emitter->mPrev = mFreeGasEmitter.mHead->mPrev;
    mFreeGasEmitter.mHead->mPrev->mNext = emitter;
    mFreeGasEmitter.mHead->mPrev = emitter;
}

void GasBase::sortActiveEmitter() {
    GasEmitter* node = mActiveGasEmitter.mHead->mNext;
    if (node == mActiveGasEmitter.mHead) return;

    node = node->mNext;
    if (node == mActiveGasEmitter.mHead) return;

    GasEmitter* next = node;
    GasEmitter* current = node;

    while (current != mActiveGasEmitter.mHead) {
        while (current->mPrev->mSpawnPos.z > current->mSpawnPos.z) {
            swapAdjacentEmitter(current->mPrev, current);
            if (current->mPrev == mActiveGasEmitter.mHead) break;
        }
        next = next->mNext;
        current = next;
    }
}

void GasBase::swapAdjacentEmitter(GasEmitter* a, GasEmitter* b) {
    a->mPrev->mNext = b;
    b->mNext->mPrev = a;

    GasEmitter* aPrev = a->mPrev;
    a->mNext = b->mNext;
    a->mPrev = b;
    b->mNext = a;
    b->mPrev = aPrev;
}

bool GasBase::fn_80127CDC(GasEmitter* emitter, GrainParam* param) {
    if (addGrainToEmitter(emitter, mFreeGasGrain.popLast()) == true) {
        GasGrain* grain = emitter->mGrainList.mHead->mPrev;
        CollisionFunc func = emitter->mCollisionFunc;
        (this->*func)(emitter, grain);

        Vec vec = {0.0f, 0.0f, 0.0f};
        vec.x = emitter->mInitVel.x + param->mVelRange.x * randS();
        vec.y = emitter->mInitVel.y + param->mVelRange.y * randS();
        vec.z = emitter->mInitVel.z + param->mVelRange.z * randS();

        grain->mAccel = gZeroVec;
        grain->mVel = vec;
        grain->_40 = false;
        grain->mLifeTime = param->mLifeTime;
        grain->mSinAngle = 65535.0f * randF();
        grain->mAngularVel = param->mAngularVelRange * randS();
        grain->mAngle = 360.0f * randF();
        grain->_30 = 0.0f;
        grain->mScale = 0.0f;
        grain->_3C = 0.0f;
        grain->_44 = 0;

        f32 sign = randS();
        if (sign >= 0.0f) {
            grain->_34 = 1.0f;
        } else {
            grain->_34 = -1.0f;
        }
        grain->mState = GAS_INACTIVE;
        
        return true;
    }
    return false;
}

bool GasBase::spawnGrainFromEmitter(GasEmitter* emitter, GrainParam* param) {
    if (addGrainToEmitter(emitter, mFreeGasGrain.popLast()) == true) {
        GasGrain* grain = emitter->mGrainList.mHead->mPrev;
        grain->mPos = emitter->mSpawnPos;

        Vec vec = {0.0f, 0.0f, 0.0f};
        vec.x = emitter->mInitVel.x + param->mCurrentVelRange.x * randS();
        vec.y = emitter->mInitVel.y + param->mCurrentVelRange.y * randS();
        vec.z = emitter->mInitVel.z + param->mCurrentVelRange.z * randS();

        grain->mVel = vec;
        grain->mAccel = gZeroVec;
        grain->_40 = false;
        grain->mLifeTime = param->mLifeTime;
        grain->mSinAngle = 65535.0f * randF();
        f32 s = randS();
        grain->mAngularVel = param->mAngularVelRange * s;
        grain->mAngle = 360.0f * randF();
        grain->_30 = (1.0f + param->_90) * randF();
        grain->_34 = param->mCurrentScale;
        grain->_3C = param->mCurrentMinScale;
        grain->_44 = 0;
        grain->mState = GAS_INACTIVE;
        
        return true;
    }

    return false;
}

void GasBase::fn_801282D8(GasEmitter* emitter) {
    GasGrain* grain = emitter->mGrainList.mHead->mNext;
    if (grain != emitter->mGrainList.mHead) {
        GrainParam* param = &emitter->mParam;
        PlayerStatus* status = fn_800AD39C(0);
        if (status->_A8 != nullptr && emitter->mType < GAS_TYPE_UNK_9) {
            emitter->mConeForceFunc = &GasBase::fn_8012989C;
        } else {
            emitter->mConeForceFunc = &GasBase::fn_80129BC0;
        }

        emitter->_24 = param->_0C * _3DC._10;
        do {
            GasGrain* next = grain->mNext;
            if ((this->*emitter->mConeForceFunc)(grain, emitter, _450->mOrigin, _450->mConeDir, _450->mConeStrength, _450->mConeLength, _450->mConeCosThreshold) == TRUE) {
                grain = next;
            } else if ((this->*emitter->mGrainUpdateFunc)(emitter, grain) == TRUE) {
                grain = next;
            } else {
                grain = grain->mNext;
            }
        } while (grain != emitter->mGrainList.mHead);
    }
}

// Sort of update because of the lifetime ?
BOOL GasBase::fn_80128424(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mState == GAS_INACTIVE) {
        GrainParam* param = &emitter->mParam;
        if (grain->_3C <= param->_0C && !grain->_40) {
            grain->_3C += param->_18; 
        } else {
            grain->_44 = 2;
        }

        grain->mSinAngle += param->_48;
        grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
        grain->mAngle += grain->mAngularVel;
        grain->_30 += grain->_34 * param->_58 * (1.0f + 0.5f * randF());
        grain->mAccel.y -= param->mGravity;
        grain->mVel.x += param->_54 * sinTable[(u16) grain->_30 >> 4]; 

        if (VECMag(&grain->mVel) > param->_14) {
            PSVECScale(&grain->mVel, &grain->mVel, param->_24);
        } else {
            PSVECScale(&grain->mVel, &grain->mVel, param->_20);
        }
        PSVECAdd(&grain->mVel, &grain->mAccel, &grain->mVel);
        PSVECAdd(&grain->mVel, &grain->mPos, &grain->mPos);
        fn_80129374(param, grain);
        
        grain->mLifeTime--;
        if (grain->mLifeTime <= 0) {
            freeGrain(grain);
            return TRUE;
        }
    }

    fn_80128FCC(grain);
    return FALSE;
}

BOOL GasBase::fn_8012867C(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mState == GAS_INACTIVE) {
        GrainParam* param = &emitter->mParam;
        if (grain->_3C <= param->_0C && !grain->_40) {
            grain->_3C += param->_18; 
        } else {
            grain->_44 = 2;
        }

        grain->mSinAngle += param->_48;
        grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
        grain->mAngle += grain->mAngularVel;
        grain->_30 += grain->_34 * param->_58 * (1.0f + 0.5f * randF());
        grain->mAccel.y -= param->mGravity;
        grain->mVel.x += param->_54 * sinTable[(u16) grain->_30 >> 4]; 

        if (VECMag(&grain->mVel) > param->_14) {
            PSVECScale(&grain->mVel, &grain->mVel, param->_24);
        } else {
            PSVECScale(&grain->mVel, &grain->mVel, param->_20);
        }
        PSVECAdd(&grain->mVel, &grain->mAccel, &grain->mVel);
        PSVECAdd(&grain->mVel, &grain->mPos, &grain->mPos);
        fn_80129374(param, grain);
        
        if (grain->_40) {
            grain->mLifeTime -= param->_72;
        } else {
            grain->mLifeTime--;
        }

        if (grain->mLifeTime <= 0) {
            freeGrain(grain);
            return TRUE;
        }
        
        fn_80128FCC(grain);
    }
    return FALSE;
}

BOOL GasBase::fn_801288F4(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mState == GAS_INACTIVE) {
        GrainParam* param = &emitter->mParam;
        if (grain->_3C <= param->_0C && !grain->_40) {
            grain->_3C += param->_18; 
        } else {
            grain->_44 = 2;
        }

        grain->mSinAngle += param->_48;
        grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
        grain->mAngle += grain->mAngularVel;
        grain->_30 += 2.0f;
        grain->_30 = minF(grain->_30, param->mRadius);
        grain->mAccel.y -= param->mGravity;

        PSVECScale(&grain->mVel, &grain->mVel, param->_20);
        PSVECAdd(&grain->mVel, &grain->mAccel, &grain->mVel);
        PSVECAdd(&grain->mVel, &grain->mPos, &grain->mPos);
        fn_801294D0(param, grain);
        

        grain->mLifeTime--;
        if (grain->mLifeTime <= 0) {
            freeGrain(grain);
            return TRUE;
        }
    }
    return FALSE;
}

BOOL GasBase::fn_80128AD8(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mState == GAS_INACTIVE) {
        GrainParam* param = &emitter->mParam;
        if (grain->_3C <= param->_0C && !grain->_40) {
            grain->_3C += param->_18; 
        } else {
            grain->_44 = 2;
        }

        grain->mSinAngle += param->_48;
        grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
        grain->mAngle += grain->mAngularVel;
        grain->_30 += grain->_34 * param->_58 * (1.0f + 0.5f * randF());
        grain->mAccel.y -= param->mGravity;
        grain->mVel.x += param->_54 * sinTable[(u16) grain->_30 >> 4]; 

        if (VECMag(&grain->mVel) > param->_14) {
            PSVECScale(&grain->mVel, &grain->mVel, param->_24);
        } else {
            PSVECScale(&grain->mVel, &grain->mVel, param->_20);
        }
        PSVECAdd(&grain->mVel, &grain->mAccel, &grain->mVel);
        PSVECAdd(&grain->mVel, &grain->mPos, &grain->mPos);
        fn_80129374(param, grain);
        
        if (grain->_40) {
            grain->mLifeTime -= param->_72;
        } else {
            grain->mLifeTime--;
        }

        if (grain->mLifeTime <= 0) {
            freeGrain(grain);
            return TRUE;
        }

        keepGrainPosInEmitterRange(emitter, grain);
    }

    return FALSE;
}

BOOL GasBase::fn_80128D58(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mState == GAS_INACTIVE) {
        GrainParam* param = &emitter->mParam;
        if (grain->_3C <= grain->_34 && !grain->_40) {
            grain->_3C += param->_18; 
        } else {
            grain->_44 = 2;
        }

        grain->mSinAngle += param->_48;
        grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
        grain->mAngle += grain->mAngularVel;
        if (param->_72 < 3 && grain->_30 >= 0) {
            grain->_30 -= 1.0f;
            if (grain->_30 <= 0.0f) {
                grain->_30 = -1.0f;
                s32 unk = param->_72;
                if (unk == 0) {
                    fn_8016F0E4(&lbl_803DAAEC, grain);
                } else if (unk == 1) {
                    fn_8016F0E4(&lbl_803DAB0C, grain);
                } else if (MainGameScene::sCurMapNo == MAP_BOWSER_ARENA) {
                    fn_8016F0E4(&lbl_803DAB2C, grain);
                }
            }
        }
        grain->mAccel.y -= param->mGravity;

        if (VECMag(&grain->mVel) > param->_14) {
            PSVECScale(&grain->mVel, &grain->mVel, param->_24);
        } else {
            PSVECScale(&grain->mVel, &grain->mVel, param->_20);
        }
        PSVECAdd(&grain->mVel, &grain->mAccel, &grain->mVel);
        PSVECAdd(&grain->mVel, &grain->mPos, &grain->mPos);
        grain->mLifeTime--;
        if (grain->mLifeTime <= 0) {
            freeGrain(grain);
            return TRUE;
        }
    }

    fn_80128FCC(grain);
    return FALSE;
}

// https://decomp.me/scratch/6LHdN
// seems to be a collision stuff
void GasBase::fn_80128FCC(GasGrain* grain) {
    if (grain->mScale > 0.1f) {
        Unk80128fcc_1 unk;
        fn_800BCEF8(&unk, 1);
        Unk80128fcc_2 object = {{0.0f, 0.0f, 0.0f}, 0.0f, {0.0f, 0.0f, 0.0f}};
        object.mPos = grain->mPos;
        object._0C = 45.0f * grain->mScale;
        object.mVel = grain->mVel;
        fn_800BD1EC(&unk, &object, 1);
        bool flag = unk._08 != nullptr || unk._04 != nullptr;
        if (flag) {
            PSVECAdd(&grain->mPos, &unk._10, &grain->mPos);
        }
        if (unk._04 != nullptr) {
            grain->mVel.y = 0.0f;
        }
        Vec* vec = unk._08;
        if (vec != nullptr) {
            f32 mag = VECMag(&grain->mVel);
            if (0.0f != mag) {
                Vec vec1;
                Vec vec2;
                Vec vec3;
                Vec vec4;
                PSVECNormalize(&grain->mVel, &vec2);
                PSVECScale(&vec2, &vec2, -1.0f);
                PSVECCrossProduct(&vec2, vec, &vec1);
                PSVECCrossProduct(&vec1, vec, &vec3);
                PSVECScale(&vec3, &grain->mVel, mag);
            }
        }
    }
}

// https://decomp.me/scratch/ouLDT - float registers swap 
void GasBase::keepGrainPosInEmitterRange(GasEmitter* emitter, GasGrain* grain) {
    f32 grainPos = grain->mPos.x;
    f32 radius = 45.0f * grain->mScale;
    f32 minPos = emitter->mMinPos.x;
    if (grainPos - radius < minPos) {
        grain->mPos.x = minPos + radius;
    } else {
        minPos = emitter->mMaxPos.x;
        if (grainPos + radius > minPos) {
            grain->mPos.x = minPos - radius;
        }
    }

    grainPos = grain->mPos.y;
    minPos = emitter->mMinPos.y;
    if (grainPos - radius < minPos) {
        grain->mPos.y = minPos + radius;
    } else {
        minPos = emitter->mMaxPos.y;
        if  (grainPos + radius > minPos) {
            grain->mPos.y = minPos - radius;
        }
    }

    grainPos = grain->mPos.z;
    minPos = emitter->mMinPos.z;
    if (grainPos - radius < minPos) {
        grain->mPos.z = minPos + radius;
    } else {
        minPos = emitter->mMaxPos.z;
        if (grainPos + radius > minPos ) {
            grain->mPos.z = minPos - radius;
        }
    }
}

bool GasBase::fn_80129228(Character* player, GAS_TYPE type) {
    if (type >= 0xA) {
        s32 result = fn_800AC2B4(player);

        GasEmitter* head = mActiveGasEmitter.mHead;
        GasEmitter* next = head->mNext;
        Vec* pos = player->mPosition;

        if (next != head) {
            do {
                if (next->mType == type) {
                    if (fn_801292D8(result, pos, next)) return true;
                    return false;
                }
                next = next->mNext;
            } while (next != head);
            
            return false;
        }
    }

    return false;
}

bool GasBase::fn_801292D8(s32 unk, Vec* vec, GasEmitter* emitter) {
    GasGrain* next = emitter->mGrainList.mHead->mNext;
    if (next != emitter->mGrainList.mHead) {
        do {
            if (next->mLifeTime > 10) {
                Vec unused;
                bool result = fn_800AC194(&lbl_803767FC, &unused, next, unk, vec);
                
                if (result) return true;
            }
            next = next->mNext;
        } while (next != emitter->mGrainList.mHead); 

        return false;
    }
    
    return false;
}

// Vertical collision circle stuff (projection on XZ and testing <= which is a radius) 
void GasBase::fn_80129374(GrainParam* param, GasGrain* grain) {
    Vec diff;
    PSVECSubtract(&grain->mPos, _450->mPos, &diff);
    diff.y = 0;
    if (VECMag(&diff) <= param->mRadius && grain->mPos.y >= _450->mPos->y && grain->mPos.y <= _450->mHeight) {
        PSVECNormalize(&diff, &diff);
        grain->mPos.x = _450->mPos->x + param->mRadius * diff.x;
        grain->mPos.z = _450->mPos->z + param->mRadius * diff.z;
        f32 speed = VECMag(&grain->mVel);
        Vec vec;
        PSVECSubtract(&diff, &_450->mDir, &vec);
        grain->mAccel = gZeroVec;
        PSVECScale(&vec, &grain->mVel, param->_4C * speed + param->_50 * _450->mSpeed);
    }
}

void GasBase::fn_801294D0(GrainParam* param, GasGrain* grain) {
    Vec diff;
    PSVECSubtract(&grain->mPos, _450->mPos, &diff);
    diff.y = 0;
    if (VECMag(&diff) <= grain->_30 && grain->mPos.y >= _450->mPos->y && grain->mPos.y <= _450->mHeight) {
        PSVECNormalize(&diff, &diff);
        grain->mPos.x = _450->mPos->x + grain->_30 * diff.x;
        grain->mPos.z = _450->mPos->z + grain->_30 * diff.z;
        f32 speed = VECMag(&grain->mVel);
        Vec vec;
        PSVECSubtract(&diff, &_450->mDir, &vec);
        grain->mAccel = gZeroVec;
        PSVECScale(&vec, &grain->mVel, param->_4C * speed + param->_50 * _450->mSpeed);
    }
}

void GasBase::fn_8012962C(GasEmitter* emitter, GasGrain* grain) {
    Vec vec = {0.0f, 0.0f, 0.0f};
    vec.x = emitter->mParam._34.x;
    vec.y = emitter->mParam._34.y;
    vec.z = emitter->mParam._34.z;
    grain->mPos.x = emitter->mSpawnPos.x + vec.x * randS();
    grain->mPos.y = emitter->mSpawnPos.y + vec.y * randS();
    grain->mPos.z = emitter->mSpawnPos.z + vec.z * randS();
}

void GasBase::fn_80129770(GasEmitter* emitter, GasGrain* grain) {
    Vec vec = {0.0f, 0.0f, 0.0f};
    vec.x = emitter->mParam._34.x;
    vec.y = emitter->mParam._34.y;
    vec.z = emitter->mParam._34.z;
    grain->mPos.x = emitter->mSpawnPos.x + vec.x * randS();
    grain->mPos.y = emitter->mSpawnPos.y + vec.y;
    grain->mPos.z = emitter->mSpawnPos.z + vec.z * randS();
}

void GasBase::fn_80129880(GasEmitter* emitter, GasGrain* grain) {
    grain->mPos = emitter->mSpawnPos;
}

// Probably particles when sucked by the poltergust because there is a cone stuff
BOOL GasBase::fn_8012989C(GasGrain* grain, GasEmitter* emitter, Vec* vec1, Vec* vec2, f32 strength, f32 f2, f32 f3) {
    if (grain->mLifeTime < emitter->mForceLifeThreshold) {
        Vec lVec1;
        Vec lVec2;
        Vec lVec3;
        PSVECSubtract(&grain->mPos, vec1, &lVec1);
        f32 dist = VECMag(&lVec1);
        if (dist > 0.0f) PSVECNormalize(&lVec1, &lVec2);

        if (dist <= 30.0f) {
            PlayerInteractionInfo infos;
            switch (emitter->mType) {
                case GAS_TYPE_UNK_11:
                    infos._60 = 0;
                    break;
                case GAS_TYPE_UNK_1:
                    infos._60 = 1;
                    break;
            }
            infos._64 = emitter->_038;
            sendPlayerInteraction(0, INTERACTION_UNK_GAS_EFFECT_13, &infos);
            freeGrain(grain);
            return TRUE;
        } 

        if (dist <= f2) {
            PSVECScale(&lVec2, &lVec3, -1.0f);
            if (PSVECDotProduct(&lVec2, vec2) > f3) {
                grain->mState = GAS_ACTIVE;
                grain->_40 = true;
                return (this->*emitter->mConeAffectFunc)(emitter, grain, &lVec3, vec1, vec2, dist, strength);
            }
        }

        if (grain->mState == GAS_ACTIVE) {
            grain->mState = GAS_INACTIVE;
            grain->mAccel = gZeroVec;
        }
        return FALSE;
    }

    return FALSE;
}

BOOL GasBase::fn_80129A98(GasGrain* grain, GasEmitter* emitter, Vec* vec1, Vec* vec2, f32 f1, f32 f2, f32 f3) {
    GrainParam* param = &emitter->mParam;
    Vec lvec1;
    PSVECSubtract(&grain->mPos, vec1, &lvec1);
    f32 mag = VECMag(&lvec1);
    if (mag <= f2) {
        Vec lvec2;
        PSVECNormalize(&lvec1, &lvec2);
        if (PSVECDotProduct(&lvec2, vec2) > f3 || mag < 50.0f) {
            grain->mState = GAS_ACTIVE;
            grain->_40 = true;
            blowGrain(param, grain, &lvec2, vec1, vec2, mag, f1);
            return FALSE;
        }
    }

    if (grain->mState == GAS_ACTIVE) {
        grain->mState = GAS_INACTIVE;
        grain->mAccel = gZeroVec;
    }

    return FALSE;
}

BOOL GasBase::fn_80129BC0(GasGrain* grain, GasEmitter* emitter, Vec*, Vec*, f32, f32, f32) {
    if (grain->mState == GAS_ACTIVE) {
        grain->mState = GAS_INACTIVE;
        grain->mAccel = gZeroVec;
    }

    if (grain->_40 == 1) {
        if (emitter->mType == GAS_TYPE_UNK_11) {
            grain->mLifeTime = minS16(grain->mLifeTime, 200);
        } else if (emitter->mType == GAS_TYPE_UNK_1) {
            s16 lifeTime = grain->mLifeTime;  
            grain->mLifeTime = minS16(lifeTime, emitter->mParam.mFadeOut);
        }
    }

    return FALSE;
}

// https://decomp.me/scratch/mphss
BOOL GasBase::fn_80129C50(GasEmitter* emitter, GasGrain* grain, Vec* vec1, Vec* vec2, Vec* vec3, f32 dist, f32 strength) {
    GrainParam* param = &emitter->mParam;
    if (dist <= 200.0f && grain->mScale > 0.36f) {
        grain->_3C = 0.9f * grain->_3C;
    } else {
        f32 lF1 = 0.98f * grain->_3C;
        grain->_3C = lF1 < 0.36f ? 0.36f : lF1;
    }

    f32 k = strength / dist;
    f32 lF1 = k * param->mOrbitAccel;
    f32 lF2 = k * param->mSuckSpeed;
    Vec lVec1;
    PSVECScale(fn_8012A7FC(grain, vec1, vec2, vec3), &lVec1, lF1);
    PSVECAdd(&lVec1, &grain->mAccel, &grain->mAccel);
    PSVECScale(vec1, &grain->mVel, lF2);
    PSVECAdd(&grain->mAccel, &grain->mVel, &grain->mVel);
    capGrainSpeed(grain);
    PSVECAdd(&grain->mPos, &grain->mVel, &grain->mPos);

    grain->mSinAngle += param->_48;
    grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
    grain->mAngle += grain->mAngularVel * (2.0f + strength);

    return FALSE;
}

// https://decomp.me/scratch/66W1h
BOOL GasBase::suckGrain(GasEmitter* emitter, GasGrain* grain, Vec* vec1, Vec* vec2, Vec* vec3, f32 dist, f32 strength) {
    GrainParam* param = &emitter->mParam;
    if (dist <= 200.0f && grain->mScale > param->mMinScale) {
        grain->_3C = 0.9f * grain->_3C;
    } else {
        f32 lF1 = 0.98f * grain->_3C;
        grain->_3C = lF1 < param->mMinScale ? param->mMinScale : lF1;
    }

    f32 k = strength / dist;
    f32 lF1 = k * param->mOrbitAccel;
    f32 lF2 = k * param->mSuckSpeed;
    Vec lVec1;
    PSVECScale(fn_8012A7FC(grain, vec1, vec2, vec3), &lVec1, lF1);
    PSVECAdd(&lVec1, &grain->mAccel, &grain->mAccel);
    PSVECScale(vec1, &grain->mVel, lF2);
    PSVECAdd(&grain->mAccel, &grain->mVel, &grain->mVel);
    capGrainSpeed(grain);
    PSVECAdd(&grain->mPos, &grain->mVel, &grain->mPos);

    grain->mSinAngle += param->_48;
    grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
    if (grain->mScale <= 0.0f) {
        freeGrain(grain);
        return TRUE;
    }

    grain->mAngle += grain->mAngularVel * (2.0f + strength);
    if (grain->_40) {
        grain->mLifeTime -= param->_72;
    } else {
        grain->mLifeTime = param->mFadeOut;
    }

    if (grain->mLifeTime <= 0) {
        freeGrain(grain);
        return TRUE;
    }

    fn_80128FCC(grain);
    return FALSE;
}

BOOL GasBase::fn_8012A0DC(GasEmitter* emitter, GasGrain* grain, Vec* vec1, Vec* vec2, Vec* vec3, f32 dist, f32 strength) {
    GrainParam* param = &emitter->mParam;
    if (dist <= 200.0f && grain->mScale > param->mMinScale) {
        grain->_3C = 0.9f * grain->_3C;
    } else {
        f32 lF1 = 0.98f * grain->_3C;
        grain->_3C = lF1 < param->mMinScale ? param->mMinScale : lF1;
    }

    f32 k = strength / dist;
    f32 lF1 = k * param->mOrbitAccel;
    f32 lF2 = k * param->mSuckSpeed;
    Vec lVec1;
    PSVECScale(fn_8012A7FC(grain, vec1, vec2, vec3), &lVec1, lF1);
    PSVECAdd(&lVec1, &grain->mAccel, &grain->mAccel);
    PSVECScale(vec1, &grain->mVel, lF2);
    PSVECAdd(&grain->mAccel, &grain->mVel, &grain->mVel);
    capGrainSpeed(grain);
    PSVECAdd(&grain->mPos, &grain->mVel, &grain->mPos);

    grain->mSinAngle += param->_48;
    grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
    if (grain->mScale <= 0.0f) {
        freeGrain(grain);
        return TRUE;
    }

    grain->mAngle += grain->mAngularVel * (2.0f + strength);
    if (grain->_40) {
        grain->mLifeTime -= param->_72;
    } else {
        grain->mLifeTime = param->mFadeOut;
    }

    if (grain->mLifeTime <= 0) {
        freeGrain(grain);
        return TRUE;
    }

    keepGrainPosInEmitterRange(emitter, grain);
    return FALSE;
}

// prob when the poltergust blows stuff
void GasBase::blowGrain(GrainParam* param, GasGrain* grain, Vec* vec1, Vec*, Vec*, f32 dist, f32 strength) {
    if (dist <= 200.0f && grain->mScale > 0.36f) {
        grain->_3C = 0.9f * grain->_3C;
    } else {
        f32 lF1 = 0.98f * grain->_3C;
        grain->_3C = lF1 < 0.36f ? 0.36f : lF1;
    }

    f32 k = dist > 1.0f ? strength / dist : strength;
    f32 lF1 = k * param->mOrbitAccel;
    f32 lF2 = maxF(sNormalVelScale * (k * param->mSuckSpeed), sMinVelScale);
    Vec rand;
    Vec lVec2;
    Vec accel;
    fn_8015D0FC(&rand, 0x1000, 0x1000); // prob a rand vector from a BAM amplitude
    PSVECCrossProduct(&rand, vec1, &lVec2);
    PSVECScale(&lVec2, &accel, lF1 * sBaseSpeedScale);
    PSVECAdd(&accel, &grain->mAccel, &grain->mAccel);
    PSVECScale(vec1, &grain->mVel, lF2);
    PSVECAdd(&grain->mAccel, &grain->mVel, &grain->mVel);
    capGrainSpeed(grain);
    PSVECAdd(&grain->mPos,&grain->mVel,&grain->mPos);

    grain->mSinAngle += param->_48;
    grain->mScale = grain->_3C * ((1.0f - param->_44) + param->_44 * sinTable[grain->mSinAngle >> 4]);
    grain->mAngle += grain->mAngularVel * (2.0f + strength);
}

void GasBase::create(u16 grainCount, u16 emitterCount) {
    mGasEmitter = reinterpret_cast<GasEmitter*>(allocMem( ALIGN_NEXT(emitterCount * sizeof(GasEmitter), 32), 32));
    mGasGrain = reinterpret_cast<GasGrain*>(allocMem(ALIGN_NEXT(grainCount * sizeof(GasGrain), 32), 32));
    init(grainCount, emitterCount);
    MTXTrans(_3DC.mTextureCenterToOriginMtx, -0.5f, -0.5f, 0.0f);
    MTXTrans(_3DC.mTextureOriginToCenterMtx, 0.5f, 0.5f, 0.0f);
    _450 = fn_8014586C();
    _454 = fn_8014587C();
}

void GasBase::fn_8012A658() {
    if (!mIsPaused) {
        _3DC.fn_8012C210(_450);
        GasEmitter* emitter = mActiveGasEmitter.mHead->mNext;
        if (emitter != mActiveGasEmitter.mHead) {
            do {
                EmitterUpdateFunc ptmf = emitter->mEmitterUpdateFunc;
                (this->*ptmf)(emitter);
                if (emitter->mIsActive == 1) {
                    fn_801282D8(emitter);
                }
                
                if (emitter->mIsStopped) {
                    if (!hasGrains(emitter)) {
                        GasEmitter* next = emitter->mNext;
                        freeEmitter(emitter);
                        emitter = next;
                    } else {
                        emitter = emitter->mNext;
                    }
                } else {
                    emitter = emitter->mNext;
                }
            } while (emitter != mActiveGasEmitter.mHead);
        }
    }
}


bool GasBase::hasGrains(GasEmitter* emitter) {
    if (emitter->mGrainList.mHead->mNext != emitter->mGrainList.mHead) {
        return true;
    }

    return false;
}

// i tried to match this without JGeometry::TVec3f but it's impossible or i don't understand. So, it seems it's TVec3f here
// https://decomp.me/scratch/49IJ1
JGeometry::TVec3f GasBase::fn_8012A7FC(GasGrain* grain, Vec* vec1, Vec* vec2, Vec* vec3) {
    Vec diff;
    JGeometry::TVec3f lVec1;
    PSVECSubtract(&grain->mPos, vec2, &diff);
    PSVECScale(vec3, &lVec1, PSVECDotProduct(&diff, vec3));
    PSVECSubtract(&lVec1, &diff, &lVec1);
    
    if (VECMag(&lVec1) <= 20.0f * (1.0f +  randF())) {
        return *(JGeometry::TVec3f*)vec1;
    } 
    
    PSVECNormalize(&lVec1, &lVec1);
    return lVec1;
}

void GasBase::emitType0(GasEmitter* emitter) {
    emitter->mParam = sGrainParamTable[emitter->mType];
    emitter->_038 = 0;
    if (MainGameScene::sCurMapNo != MAP_PORTRIFICATION) {
        emitter->mIsActive = true;
    } else {
        emitter->mIsActive = false;
        return;
    }

    GrainParam* param = &emitter->mParam;
    PlayerStatus* status;
    s32 index;
    u8 count;
    f32 unk_f32;

    emitter->mSpawnPos = *_450->mEmitPos;
    status = fn_800AD39C(0);
    index = status->_40;
    if ((s32)status->_40 > 0) {
        index = index > 3 ? 2 : index - 1;
        count = param->mSpawnCount;
        unk_f32 = param->_14;
        if (_450->_5C) {
            count *= 0.5f; 
            unk_f32 *= 0.5f;
            param->mRadius *= 0.3f;
        }

        param->_14 = sUnkTable[index].mSpeed;
        param->mVelRange.x = sUnkTable[index].mVelRangeX;
        param->mVelRange.z = param->mVelRange.x;
        param->mVelRange.y = sUnkTable[index].mVelRangeY;
        param->mSpawnCount = sUnkTable[index].mSpawnCount;
        PSVECScale(_450->mEmitDir, &emitter->mInitVel, unk_f32);
        if (status->_3C > 0.0f) {
            fn_80127CDC(emitter, param);
        } else if (status->_3C < 0.0f) {
            if (emitter->mSpawnTimer <= sUnkTable[index].mEmitDuration) {
                for (u8 i = 0; i < count; i++) fn_80127CDC(emitter, param);
            }
            emitter->mSpawnTimer++;
            if (emitter->mSpawnTimer > sUnkTable[index].mWaitDuration + sUnkTable[index].mEmitDuration) {
                emitter->mSpawnTimer = 0;
            }
        }
    }
}

void GasBase::emitDefault(GasEmitter* emitter) {
    if (MainGameScene::sCurMapNo == MAP_MANSION || emitter->mType == GAS_TYPE_UNK_5) {
        emitter->_038 = 1;
        GrainParam* param = &emitter->mParam;
        if ((*fn_8001CEAC(emitter->_30, 0) & 1) == 0) {
            emitter->mIsActive = false;
            return;
        }

        emitter->mIsActive = true;
        PSVECScale(&emitter->mBaseDir, &emitter->mInitVel, param->_14);
        if (emitter->mSpawnTimer > param->mSpawnInterval) {
            emitter->mSpawnTimer = 0;
            for (u8 i = 0; i < param->mSpawnCount; i++) {
                fn_80127CDC(emitter, param);
            }
        }
        emitter->mSpawnTimer++;
    }
}

void GasBase::emitIce(GasEmitter* emitter) {
    PlayerStatus* status = fn_800AD39C(0);
    if (status->_709 != 0 || status->_30->getCharacter()->mFlags & 0x10) {
        return;
    }

    Vec diff = *_450->mOrigin;
    Vec vel = *status->getVel();
    PSVECSubtract(&diff, &vel, &diff);
    if (fn_801482D4(10) && status->_94 == 4) {
        spawnEmitterGrainsWithVel(emitter, status, &diff, _450->mConeDir, status->_44->_2C);
        if (status->_44->_2C) {
            fn_8012AFDC(0, GAS_ELEMENT_ICE,  status->_44->_2C);
        }
        fn_8012D91C(0, _450->mOrigin, false, status->_44->_2C);
    }
}

void GasBase::emitFire(GasEmitter* emitter) {
    PlayerStatus* status = fn_800AD39C(0);
    if (status->_709 != 0 || status->_30->getCharacter()->mFlags & 0x10) {
        return;
    }

    Vec diff = *_450->mOrigin;
    Vec vel = *status->getVel();
    PSVECSubtract(&diff, &vel, &diff);
    if (fn_801482D4(11) && status->_94 == 2) {
        spawnEmitterGrainsWithVel(emitter, status, &diff, _450->mConeDir, status->_44->_2C);
        if (status->_44->_2C) {
            fn_8012AFDC(0, GAS_ELEMENT_FIRE, status->_44->_2C);
        }
        fn_8012D91C(1, _450->mOrigin, false, status->_44->_2C);
    }
}

void GasBase::emitType12and13(GasEmitter* emitter) {
    if (emitter->mEmitRate != 0.0f) {
        spawnEmitterGrains(emitter, &emitter->mSpawnPos, &emitter->mBaseDir, emitter->mEmitRate);
    }
}

void GasBase::emitType9(GasEmitter* emitter) {
    PlayerStatus* status = fn_800AD39C(0);
    if (status->_709 != 0 || status->_30->getCharacter()->mFlags & 0x10) {
        return;
    }

    if (status->_94 == 6) {
        Vec diff = *_450->mOrigin;
        Vec vel = *status->getVel();
        PSVECSubtract(&diff, &vel, &diff);
        spawnEmitterGrainsWithVel(emitter, status, &diff, _450->mConeDir, status->_44->_2C);
    }
}

void GasBase::fn_8012AFA4(GasEmitter* emitter) {
    if (emitter->mEmitRate > 0.0f) {
        spawnEmitterGrains(emitter, &emitter->mSpawnPos, &emitter->mInitVel, emitter->mEmitRate);
    }
}

void GasBase::fn_8012AFDC(s32 playerID, GAS_ELEMENT element, f32 float1) {
    PlayerInteractionInfo info;
    info._D4 = element;
    info._D8 = float1;
    sendPlayerInteraction(playerID, INTERACTION_ELEMENT_GAS_SPRAY, &info);
}

void GasBase::spawnEmitterGrainsWithVel(GasEmitter* emitter, PlayerStatus* status, Vec* vec1, Vec* vec2, f32 f1) {
    GrainParam* param = &emitter->mParam;
    if (_450->mCanEmit == 0) {
        emitter->mIsActive = false;
        return;
    }

    emitter->mIsActive = true;
    if (f1 > 0.0f) {
        PSVECScale(vec2, &emitter->mInitVel, f1 * param->_14);
        Vec v = *status->mVel;
        PSVECAdd(&emitter->mInitVel, &v, &emitter->mInitVel);
        PSVECScale(&param->mVelRange, &param->mCurrentVelRange, f1);
        param->mCurrentScale = f1 * param->_0C;
        param->mCurrentMinScale = f1 < sMinScaleThreshold ? 0.0f : param->mMinScale * f1;
        emitter->mSpawnPos = *vec1;
        param->_90 = lbl_804D5930 * (4.0f - 3.0f * f1);
        for (u8 i = 0; i < param->mSpawnCount; i++) {
            spawnGrainFromEmitter(emitter, param);
        }
    }
}

void GasBase::spawnEmitterGrains(GasEmitter* emitter, Vec* vec1, Vec* vec2, f32 f1) {
    if (_450->mCanEmit == 0) {
        emitter->mIsActive = false;
        return;
    }

    GrainParam* param = &emitter->mParam;
    emitter->mIsActive = true;
    PSVECScale(vec2, &emitter->mInitVel, f1 * param->_14);
    PSVECScale(&param->mVelRange, &param->mCurrentVelRange, f1);
    param->mCurrentScale = f1 * param->_0C;
    param->mCurrentMinScale = f1 < sMinScaleThreshold ? 0.0f : param->mMinScale * f1;
    emitter->mSpawnPos = *vec1;
    param->_90 = lbl_804D5930 * (4.0f - 3.0f * f1) * lbl_804D592C;
    for (u8 i = 0; i < param->mSpawnCount; i++) {
        spawnGrainFromEmitter(emitter, param);
    }
}

void GasBase::clampMinY(GasEmitter* emitter, GasGrain* grain) {
    if (grain->mPos.y <= emitter->mMinPos.y) {
        grain->mPos.y = emitter->mMinPos.y;
        grain->mVel.y = 0.0f;
        grain->mAccel.y = 0.0f;
    }
}

void GasBase::free() {
    freeMem(mGasEmitter);
    freeMem(mGasGrain);
}

void GasBase::resetSpawnTimer(GasEmitter* emitter) {
    emitter->mSpawnTimer = 0;
}

void GasBase::setupRender() {
    GXTexObj textObjs[7];

    GXSetDstAlpha(GX_FALSE, 0xFF);
    for (u8 i = 0; i < 7; i++) {
        GXInitTexObj(&textObjs[i], lbl_803767A0[i], 32, 32, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&textObjs[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&textObjs[i], lbl_803767BC[i]);
    }

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetArray(GX_VA_POS, lbl_80377D00, sizeof(Vec));
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetArray(GX_VA_TEX0, lbl_80377D30, 2 * sizeof(f32));

    GXSetNumTexGens(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXSetDither(GX_TRUE);
}

void GasBase::setRenderState(GasEmitter* emitter) {
    GXTexMapID map = lbl_803767BC[0];
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    switch (emitter->mType) {
    case GAS_TYPE_UNK_9:
        map = lbl_803767BC[3];
        break;
    case GAS_TYPE_UNK_10:
        map = lbl_803767BC[2];
        break;
    case GAS_TYPE_UNK_11:
        map = lbl_803767BC[1];
        break;
    case GAS_TYPE_UNK_6:
        map = lbl_803767BC[6];
        break;
    case GAS_TYPE_UNK_7:
        map = lbl_803767BC[6];
        break;
    case GAS_TYPE_UNK_8:
        map = lbl_803767BC[6];
        break;
    case GAS_TYPE_UNK_16:
        map = lbl_803767BC[4];
        break;
    case GAS_TYPE_UNK_15:
        map = lbl_803767BC[5];
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        break;
    case GAS_TYPE_UNK_14:
        map = lbl_803767BC[1];
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        break;
    case GAS_TYPE_UNK_12:
        map = lbl_803767BC[1];
        break;
    case GAS_TYPE_UNK_13:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        break;
    case GAS_TYPE_UNK_5:
        map = lbl_803767BC[0];
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        break;
    }

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, map, GX_COLOR0A0);
    GXSetTevColor(GX_TEVREG1, emitter->mParam.mColor);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
}

// Register swap: https://decomp.me/scratch/OsmtH
void GasBase::renderEmitter(Mtx matrix, GasEmitter* emitter) {
    GXSetCurrentMtx(GX_PNMTX0);
    setRenderState(emitter);
    GrainParam* param = &emitter->mParam;
    GasGrain* grain = emitter->mGrainList.mHead->mNext;
    if (grain != emitter->mGrainList.mHead) {
        do {
            Mtx trans;
            Mtx posMtx;
            Mtx temp;
            Mtx rotMtx;
            GXColor color;

            if (param->mFadeIn != 0 && grain->mLifeTime > param->mLifeTime - param->mFadeIn) {
                color.a = (255.0f * param->mAlpha) * (param->mLifeTime - grain->mLifeTime) / param->mFadeIn;
            } else if (grain->mLifeTime > param->mFadeOut) {
                color.a = 255.0f * param->mAlpha;
            } else {
                color.a = 255.0f * (param->mAlpha * grain->mLifeTime / param->mFadeOut);
            }

            GXSetTevColor(GX_TEVREG0, color);
            MTXTrans(trans, grain->mPos.x, grain->mPos.y, grain->mPos.z);
            PSMTXConcat(matrix, trans, posMtx);
            MTXRotRad(rotMtx, 'Z', PI_OVER_180 * grain->mAngle);
            PSMTXConcat(rotMtx, _3DC.mTextureCenterToOriginMtx, temp);
            PSMTXConcat(_3DC.mTextureOriginToCenterMtx, temp, rotMtx);
            GXLoadTexMtxImm(rotMtx, GX_TEXMTX0, GX_MTX2x4);

            posMtx[0][0] = grain->mScale;
            posMtx[0][1] = 0.0f;
            posMtx[0][2] = 0.0f;
            posMtx[1][0] = 0.0f;
            posMtx[1][1] = grain->mScale;
            posMtx[1][2] = 0.0f;
            posMtx[2][0] = 0.0f;
            posMtx[2][1] = 0.0f;
            posMtx[2][2] = grain->mScale;
            
            GXLoadPosMtxImm(posMtx, GX_PNMTX0);
            GXCallDisplayList(lbl_80377D60, 0x20);

            grain = grain->mNext;
        } while (grain != emitter->mGrainList.mHead);
    }
}

// https://decomp.me/scratch/zFMOx
// checking collision ?
void GasBase::applyElementToEnemy() {
    unkEnManager1Wrapper list = getEnList();
    unkEnManager1Wrapper* pList = &list;
    unkEnManager1* current = pList->mBegin;

    while (true) {
        current = nextAlive(pList, current);
        if (current == pList->mEnd) return;

        Character* enemy = current->getCharacter();
        if (fn_8001CE1C(enemy->_B4 >> 24, 0) != 0 || fn_8001CE1C(enemy->_B4 >> 24, 1) != 0) {
            for (s32 i = 10; i < 17; i++) {
                if (fn_80129228((Player*)enemy, (GAS_TYPE)i)) {
                    GasEvent event;
                    s32 type = i;
                    switch (type) {
                        case 10:
                            event.mMessage = sMessageSprayedWithIce;
                            break;
                        case 11:
                            event.mMessage = sMessageSprayedWithFire;
                            break;
                    }
                    current->_0->fn_800C0F08(event);
                    break;
                }
            }
        }

        current++;
    }
}

void GasBase::initEmitter(Vec* pos, Vec* baseDir, GasEmitter* emitter) {
    emitter->_30 = fn_80017ADC(*(JGeometry::TVec3f*)pos, -1);
    fn_80017EC0(emitter->_30, &emitter->mMinPos, &emitter->mMaxPos);
    emitter->mEmitRate = 0.0f;
    emitter->mIsStopped = false;
    emitter->mDefaultSpawnCount = emitter->mParam.mSpawnCount;


    if (emitter->mType >= GAS_TYPE_UNK_9 && emitter->mType <= GAS_TYPE_UNK_12) {
        emitter->mCollisionFunc = &GasBase::fn_80129880;
        emitter->mGrainUpdateFunc = &GasBase::fn_80128D58;
    } else {
        emitter->mCollisionFunc = &GasBase::fn_80129880;
        if (emitter->mParam.mFlags & 1) {
            emitter->mCollisionFunc = &GasBase::fn_8012962C;
        } else if (emitter->mParam.mFlags & 0x10) {
            emitter->mCollisionFunc = &GasBase::fn_80129770;
        }

        if (emitter->mParam.mFlags & 4) {
            emitter->mGrainUpdateFunc = &GasBase::fn_80128424;
        } else if (emitter->mParam.mFlags & 2) {
            emitter->mGrainUpdateFunc = &GasBase::fn_801288F4;
        } else if (emitter->mParam.mFlags & 8) {
            emitter->mGrainUpdateFunc = &GasBase::fn_8012867C;
        } else if (emitter->mParam.mFlags & 0x20) {
            emitter->mGrainUpdateFunc = &GasBase::fn_80128AD8;
        } else {
            emitter->mGrainUpdateFunc = &GasBase::fn_80128424;
        }
    }

    if (emitter->mType == GAS_TYPE_UNK_2 || emitter->mType == GAS_TYPE_UNK_8) {
        emitter->mConeAffectFunc = &GasBase::fn_8012A0DC;
    } else {
        emitter->mConeAffectFunc = &GasBase::suckGrain;
    }

    emitter->mEmitterUpdateFunc = &GasBase::emitDefault;
    switch (emitter->mType) {
    case LUIGI_BREATH:
        emitter->mEmitterUpdateFunc = &GasBase::emitType0;
        break;
    case GAS_TYPE_UNK_9:
        emitter->mEmitterUpdateFunc = &GasBase::emitType9;
        break;
    case GAS_TYPE_UNK_10:
        emitter->mEmitterUpdateFunc = &GasBase::emitIce;
        break;
    case GAS_TYPE_UNK_11:
        emitter->mEmitterUpdateFunc = &GasBase::emitFire;
        break;
    case GAS_TYPE_UNK_12:
        emitter->mEmitterUpdateFunc = &GasBase::emitType12and13;
        break;
    case GAS_TYPE_UNK_13:
        emitter->mEmitterUpdateFunc = &GasBase::emitType12and13;
        break;
    case GAS_TYPE_UNK_14:
        emitter->mEmitterUpdateFunc = &GasBase::fn_8012AFA4;
        break;
    case GAS_TYPE_UNK_15:
        emitter->mEmitterUpdateFunc = &GasBase::fn_8012AFA4;
        break;
    case GAS_TYPE_UNK_16:
        emitter->mEmitterUpdateFunc = &GasBase::fn_8012AFA4;
        break;
    }

    emitter->mSpawnPos = *pos;
    emitter->mBaseDir = *baseDir;
}

void GasBase::capGrainSpeed(GasGrain* grain) {
    if (VECMag(&grain->mVel) > sMaxGrainSpeed) {
        Vec tmp;
        PSVECNormalize(&grain->mVel, &tmp);
        PSVECScale(&tmp, &grain->mVel, sMaxGrainSpeed);
    }
}

void GasBase::calcForceThreshold(GasEmitter* emitter) {
    emitter->mForceLifeThreshold = emitter->mParam.mLifeTime - emitter->mParam.mForceDelay;
}

// For GasEmitter->_ptmf1B0 used in fn_8012E350 which is in GaslvlMgr
f32 fn_8012BEC8(f32 a, f32 b, f32 c) {
    f32 x = b * a;
    return c + x;
}

f32 fn_8012BED4(f32 a, f32 b, f32 c) {
    return c + 2.0f * b * a * randF();
}

void Unk450::initFromPlayerStatus(f32 height) {
    PlayerStatus* status = fn_800AD39C(0);
    mPos = status->mPos;
    mAngleY = status->_14;
    mDir.x = sinTable[(u16)mAngleY >> 4];
    mDir.y = 0.0f;
    mDir.z = cosTable[(u16)mAngleY >> 4];
    mSpeed = status->mSpeed;
    mConeStrength = status->_A4;
    _28 = status->_44->_2C;
    mOrigin = status->_98;
    mConeDir = status->_9C;
    mHeight = mPos->y + height;
    mEmitPos = status->_34;
    mEmitDir = status->_38;
    _48 = status->_718;
    _4C = status->_40;
    _50 = fn_800E9594(0);
    PSVECScale(mConeDir, &mConeEnd, mConeLength);
    PSVECAdd(mOrigin, &mConeEnd, &mConeEnd);
    mConeCosThreshold = 0.25f + 0.2f * mConeStrength;
    u16* flags = fn_8001CEAC(_50, 0);
    _5C = status->_70B;
    mCanEmit = (*flags & 1) == 0 ? false : true;
    _59 = status->_BD;
}


void Unk450::initFrom804D8BF0(f32 height) {
    Unk_804D8BF0* obj = lbl_804D8BF0->_34;
    if (obj != nullptr) {
        Vec* vel = obj->getVel();
        if (vel == nullptr) {
            _48 = 0.0f;
            return;
        }
        _48 = obj->get_14();
        mPos = obj->getPos();
        Vec tmp = *vel;
        mSpeed = VECMag(&tmp);
        mDir = *obj->getDir();
        mHeight = mPos->y + height;
    } else {
        _48 = 0.0f;
    }
}

Unk3DC::Unk3DC(): _0C(480.0), _10(40.0) {}

void Unk3DC::fn_8012C210(Unk450* _450) {
    _450->mConeLength = _450->mConeStrength * _0C;
    _450->_44 = _450->_28 * _0C;
}

void initGasSystem() {
    fn_80148144();
    lbl_803767FC._00 = 2;
    lbl_803767FC._08 = &lbl_803767E4;
    lbl_803767FC._04 = 0;
    sGas.create(1500, 15);

    Vec pos9 = {1327.0f, 0.0f, -358.0f};
    pos9.y = -550.0f + sEmitterType9OffsetY;
    Vec vel9 = {0.0f, 0.0f, 0.0f};
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec pos8a = {2164.0f, -433.0f, -6776.0f};
    Vec pos8b = {2448.0f, -433.0f, -6778.0f};
    Vec pos8c = {2847.0f, -363.0f, -6151.0f};
    Vec pos8d = {2847.0f, -363.0f, -5781.0f};

    sGas.createEmitter(LUIGI_BREATH, &gZeroVec, &gZeroVec);
    sGas.createEmitter(GAS_TYPE_UNK_10, &gZeroVec, &gZeroVec);
    sGas.createEmitter(GAS_TYPE_UNK_9, &pos9, &vel9);
    sGas.createEmitter(GAS_TYPE_UNK_11, &gZeroVec, &gZeroVec);
    sGas.createEmitter(GAS_TYPE_UNK_2, &pos9, &vel9);
    sGas.createEmitter(GAS_TYPE_UNK_8, &pos8a, &up);
    sGas.createEmitter(GAS_TYPE_UNK_8, &pos8b, &up);
    sGas.createEmitter(GAS_TYPE_UNK_8, &pos8c, &up);
    sGas.createEmitter(GAS_TYPE_UNK_8, &pos8d, &up);
}

inline void inline_8012cafc() {
    Character* actor = fn_80069130((fn_800AD39C(0))->mActorId);
    for (s32 type = 14; type <= 16; type++) {
        if (sGas.fn_80129228(actor, (GAS_TYPE) type)) {
            PlayerInteractionInfo info;
            sendPlayerInteraction(0, INTERACTION_UNK_GAS_EFFECT_30, &info);
            break;
        }
    }
}

void fn_8012CA98() {
    fn_801481CC();
    fn_8016EF10(&lbl_803DAAEC);
    fn_8016EF10(&lbl_803DAB0C);
    // Probably an inline somewhere
    if (MainGameScene::sCurMapNo == MAP_BOWSER_ARENA && MainGameScene::sCurMapNo == MAP_BOWSER_ARENA) {
        fn_8016EF10(&lbl_803DAB2C);
    }

    sGas.applyElementToEnemy();
    inline_8012cafc();
    sGas.fn_8012A658();
}

void fn_8012CB74() {
    GasEmitter* next;
    MtxPtr mtx = gCamera._18C;
    GasEmitter*& head = sGas.mActiveGasEmitter.mHead;
    if ((next = head->mNext) != head) {
        sGas.setupRender();
        do {
            if (next->mIsActive == true) {
                sGas.renderEmitter(mtx, next);
            }
            next = next->mNext;
        } while (next != head);
    }
    GXSetZCompLoc(GX_TRUE);
    GXEnableTexOffsets(GX_TEXCOORD0, GX_FALSE, GX_FALSE);
}

void fn_8012CC24() {
    sGas.free();
}

bool fn_8012CC60(Character* actor, GAS_TYPE type) {
    return sGas.fn_80129228(actor, type);
}

inline bool inline_8012CD0C(s32 unk, Vec* vec2, GAS_TYPE type) {
    if (type > GAS_TYPE_UNK_2) {
        GasEmitter* head = sGas.mActiveGasEmitter.mHead;
        GasEmitter* next = head->mNext;
        if (next != head) {
            do {
                if (next->mType == type) {
                    if (sGas.fn_801292D8(unk, vec2, next)) {
                        return true;
                    }
                    return false;
                }
                next = next->mNext;
            } while (next != head);
            return false;
        }
    }
    return false;
}

bool fn_8012CD0C(s32 unk, Vec* vec2, GAS_TYPE type) {
    return inline_8012CD0C(unk, vec2, type);
}

inline GasEmitter* inline_8012CDA0(Vec* pos, Vec* baseDir, u8 count) {
    u8 min = minU8(count, sMaxSpawnCount);
    GasEmitter* emitter = sGas.addEmitterToActiveList(sGas.takeFreeEmitter());
    if (emitter != nullptr) {
        emitter->mType = GAS_TYPE_UNK_1;
        emitter->mParam = sGrainParamTable[emitter->mType];
        sGas.calcForceThreshold(emitter);
        if (min) {
            emitter->mParam.mSpawnCount = min;
        }
        sGas.initEmitter(pos, baseDir, emitter);
    }

    return emitter;
}

GasEmitter* fn_8012CDA0(Vec* pos, Vec* baseDir, u8 count) {
    return inline_8012CDA0(pos, baseDir, count);
}

void destroyEmitter(GasEmitter* emitter) {
    stopEmitter(emitter, true);
}

void setEmitterCount(GasEmitter* emitter, u8 count) {
    emitter->mParam.mSpawnCount = minU8(count, sMaxSpawnCount);
}

GasEmitter* fn_8012CF10(GAS_TYPE type) {
    if (type - 14 <= 2) {
        return sGas.createEmitter(type, &gZeroVec, &gZeroVec);
    }

    return nullptr;
}

GasEmitter* fn_8012D024(Vec* pos) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec* vel = &up;
    GasEmitter* emitter = sGas.createEmitter(GAS_TYPE_UNK_6, pos, vel);
return emitter;
}

GasEmitter* fn_8012D144(Vec* pos) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec* vel = &up;
    GasEmitter* emitter = sGas.createEmitter(GAS_TYPE_UNK_7, pos, vel);
    return emitter; 
}

GasEmitter* fn_8012D264(Vec* pos) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec* vel = &up;
    GasEmitter* emitter = sGas.createEmitter(GAS_TYPE_UNK_3, pos, vel);
    return emitter; 
}

GasEmitter* fn_8012D384(Vec* pos) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec* vel = &up;
    GasEmitter* emitter = sGas.createEmitter(GAS_TYPE_UNK_4, pos, vel);
    return emitter; 
}

GasEmitter* fn_8012D4A4() {
    return sGas.createEmitter(GAS_TYPE_UNK_12, &gZeroVec, &gZeroVec);
}

GasEmitter* fn_8012D5A4() {
    return sGas.createEmitter(GAS_TYPE_UNK_13, &gZeroVec, &gZeroVec);
}

GasEmitter* fn_8012D6A4(Vec* pos) {
    Vec up = {0.0f, 1.0f, 0.0f};
    Vec* vel = &up;
    GasEmitter* emitter = sGas.createEmitter(GAS_TYPE_UNK_5, pos, vel);
    return emitter; 
}

void stopEmitter(GasEmitter* emitter, bool unk) {
    if (emitter == nullptr) return;

    if (unk) {
        sGas.freeEmitter(emitter);
        return;
    }

    if (!emitter->mIsStopped) {
        emitter->mParam.mSpawnCount = 0;
        emitter->mIsStopped = true;
    }
}

u8 getDefaultSpawnCount(GasEmitter* emitter) {
    return emitter->mDefaultSpawnCount;
}

void setEmitterSpawnCount(GasEmitter* emitter, u8 count) {
    if (!emitter->mIsStopped) {
        emitter->mParam.mSpawnCount = minU8(count, emitter->mDefaultSpawnCount);
    }
}

void setEmitterParams(GasEmitter* emitter, Vec* pos, Vec* dir, f32 emitRate) {
    emitter->mSpawnPos = *pos;
    emitter->mBaseDir = *dir;
    emitter->mEmitRate = emitRate;
}

void fn_8012D91C(u32 type, Vec* pos, bool unk, f32 emitRate) {
    if (emitRate) {
        GXColor color;  
        u16 radius;  
        u16 range = emitRate * lbl_804D5954;  
        u16 tmp = 80.0f * emitRate;  
        if (tmp < 1) {  
            radius = 1;  
        } else {  
            radius = tmp;  
        }

        switch (type) {
            case 1:
                color = sFireColor;
                break;
            case 0:
                color = sIceColor;
                break;
            case 2:
                color = sGasColor;
                break;
        }

        if (unk) {
            range = range * lbl_804D5958;
            radius = radius * lbl_804D5958;
            s32 r = fn_8012DB68((s32)(color.r * lbl_804D5958), 0xFF);
            s32 g = fn_8012DB68((s32)(color.g * lbl_804D5958), 0xFF);
            s32 b = fn_8012DB68((s32)(color.b * lbl_804D5958), 0xFF);
            color.r = fn_8012DB68(r, 0xFF);
            color.g = fn_8012DB68(g, 0xFF);
            color.b = fn_8012DB68(b, 0xFF);
        }
        
        fn_80016C98(1, pos, color, range, radius);
    }
}
