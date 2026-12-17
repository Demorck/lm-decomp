#ifndef GAS_EFFECT_HPP
#define GAS_EFFECT_HPP

#include "Sato/saGrainControl.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "Unsorted/Character.hpp"
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>

enum GAS_TYPE {
    LUIGI_BREATH,
    GAS_TYPE_UNK_1,
    GAS_TYPE_UNK_2,
    GAS_TYPE_UNK_3,
    GAS_TYPE_UNK_4,
    GAS_TYPE_UNK_5,
    GAS_TYPE_UNK_6,
    GAS_TYPE_UNK_7,
    GAS_TYPE_UNK_8,
    GAS_TYPE_UNK_9,
    GAS_TYPE_UNK_10,
    GAS_TYPE_UNK_11,
    GAS_TYPE_UNK_12,
    GAS_TYPE_UNK_13,
    GAS_TYPE_UNK_14,
    GAS_TYPE_UNK_15,
    GAS_TYPE_UNK_16,
    GAS_TYPE_MAX
};

enum GAS_STATE {
    GAS_INACTIVE,
    GAS_ACTIVE
};

enum GAS_ELEMENT {
    GAS_ELEMENT_FIRE,
    GAS_ELEMENT_UNK,
    GAS_ELEMENT_ICE
};

// Poltergust stuff ?
struct Unk450 {
    /* 0x00 */ Vec* mPos;
    /* 0x04 */ Vec mDir;
    /* 0x10 */ f32 mAngleY;
    /* 0x14 */ f32 mHeight;
    /* 0x18 */ f32 mSpeed;
    /* 0x1C */ Vec* mOrigin;
    /* 0x20 */ Vec* mConeDir;
    /* 0x24 */ f32 mConeStrength;
    /* 0x28 */ f32 _28;
    /* 0x2C */ Vec mConeEnd;
    /* 0x38 */ Vec* mEmitPos;
    /* 0x3C */ Vec* mEmitDir;
    /* 0x40 */ f32 mConeLength;
    /* 0x44 */ f32 _44;
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 _4C;
    /* 0x50 */ u32 _50;
    /* 0x54 */ f32 mConeCosThreshold;
    /* 0x58 */ u8 mCanEmit;
    /* 0x59 */ u8 _59;
    /* 0x5A */ bool _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ u8 _5C;

    Vec* getOrigin() { return mOrigin; }
    void initFromPlayerStatus(f32);
    void initFrom804D8BF0(f32);
};

struct GasGrain {
    /* 0x00 */ Vec mPos;
    /* 0x0C */ Vec mAccel;
    /* 0x18 */ Vec mVel;
    /* 0x24 */ s16 mLifeTime;
    /* 0x26 */ u16 mSinAngle;
    /* 0x28 */ f32 mAngularVel;
    /* 0x2C */ f32 mAngle;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 mScale;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ bool _40;
    /* 0x44 */ s32 _44;
    /* 0x48 */ GAS_STATE mState;
    /* 0x4C */ GasGrain* mNext;
    /* 0x50 */ GasGrain* mPrev;
};

struct GrainParam {
    /* 0x00 */ Vec mVelRange;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ s16 mLifeTime;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 mGravity;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ s16 mFadeIn;
    /* 0x2A */ s16 mFadeOut;
    /* 0x2C */ f32 mAlpha;
    /* 0x30 */ u8 mSpawnInterval;
    /* 0x31 */ u8 mSpawnCount;
    /* 0x34 */ Vec _34;
    /* 0x40 */ f32 mAngularVelRange;
    /* 0x44 */ f32 _44;
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 _4C;
    /* 0x50 */ f32 _50;
    /* 0x54 */ f32 _54;
    /* 0x58 */ f32 _58;
    /* 0x5C */ u8 _5C;
    /* 0x5D */ u8 _5D;
    /* 0x5E */ GXColor mColor;
    /* 0x64 */ f32 mRadius;
    /* 0x68 */ f32 mOrbitAccel;
    /* 0x6C */ f32 mSuckSpeed;
    /* 0x70 */ u8 mFlags;
    /* 0x71 */ u8 mForceDelay;
    /* 0x72 */ u8 _72;
    /* 0x74 */ f32 mMinScale;
    /* 0x78 */ u8 _78;
    /* 0x7C */ Vec mCurrentVelRange;
    /* 0x88 */ f32 _88;
    /* 0x8C */ f32 _8C;
    /* 0x90 */ f32 _90;
    /* 0x94 */ f32 _94;
    /* 0x98 */ f32 mCurrentMinScale;
    /* 0x9C */ f32 mCurrentScale;
    /* 0xA0 */ f32 _A0;
    /* 0xA4 */ f32 _A4;
};

struct Unk3DC {
    Unk3DC();

    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ Mtx mTextureCenterToOriginMtx;
    /* 0x44 */ Mtx mTextureOriginToCenterMtx;

    void fn_8012C210(Unk450*);
};

class GasBase;
struct GasEmitter;
typedef BOOL (GasBase::*ConeForceFunc)(GasGrain*, GasEmitter*, Vec*, Vec*, f32, f32, f32);
typedef BOOL (GasBase::*GrainUpdateFunc)(GasEmitter*, GasGrain*);
typedef void (GasBase::*CollisionFunc)(GasEmitter*, GasGrain*);
typedef void (GasBase::*EmitterUpdateFunc)(GasEmitter*);
typedef BOOL (GasBase::*ConeAffectFunc)(GasEmitter*, GasGrain*, Vec*, Vec*, Vec*, f32, f32);
typedef void (*GasPTMFPlaceholder2)(f32 a, f32 b, f32 c);

struct GasEmitter {
    /* 0x000 */ u8 _000[0x0C];
    /* 0x00C */ Vec mBaseDir;
    /* 0x018 */ Vec mInitVel;
    /* 0x024 */ f32 _24;
    /* 0x028 */ f32 mEmitRate;
    /* 0x02C */ s16 mForceLifeThreshold;
    /* 0x02E */ u8 mSpawnTimer;
    /* 0x030 */ u32 _30;
    /* 0x034 */ u8 _034[0x38 - 0x34];
    /* 0x038 */ u32 _038;
    /* 0x03C */ bool mIsStopped;
    /* 0x03D */ bool mIsActive;
    /* 0x03E */ bool _3E;
    /* 0x040 */ saGrainList<GasGrain> mGrainList;
    /* 0x098 */ GrainParam mParam;
    /* 0x140 */ GasEmitter* mNext;
    /* 0x144 */ GasEmitter* mPrev;
    /* 0x148 */ Unk450* _148;
    /* 0x14C */ ConeForceFunc mConeForceFunc;
    /* 0x158 */ GrainUpdateFunc mGrainUpdateFunc;
    /* 0x164 */ CollisionFunc mCollisionFunc;
    /* 0x170 */ EmitterUpdateFunc mEmitterUpdateFunc;
    /* 0x17C */ ConeAffectFunc mConeAffectFunc;
    /* 0x188 */ Vec mMinPos;
    /* 0x194 */ Vec mMaxPos;
    /* 0x1A0 */ Vec mSpawnPos;
    /* 0x1AC */ GAS_TYPE mType;
    /* 0x1B0 */ GasPTMFPlaceholder2 _ptmf1B0;
    /* 0x1B4 */ u8 mDefaultSpawnCount;
};

class GasBase {
public: 
    GasBase();
    // no dtor ?

    void init(u16, u16);
    GasGrain* takeFreeGrain();
    bool addGrainToEmitter(GasEmitter*, GasGrain*);
    void freeGrain(GasGrain*);
    GasEmitter* takeFreeEmitter();
    GasEmitter* addEmitterToActiveList(GasEmitter*);
    void freeEmitter(GasEmitter*);
    void sortActiveEmitter();
    void swapAdjacentEmitter(GasEmitter*, GasEmitter*);
    bool fn_80127CDC(GasEmitter*, GrainParam*);
    bool spawnGrainFromEmitter(GasEmitter*, GrainParam*);
    void fn_801282D8(GasEmitter*);
    BOOL fn_80128424(GasEmitter*, GasGrain*);
    BOOL fn_8012867C(GasEmitter*, GasGrain*);
    BOOL fn_801288F4(GasEmitter*, GasGrain*);
    BOOL fn_80128AD8(GasEmitter*, GasGrain*);
    BOOL fn_80128D58(GasEmitter*, GasGrain*);
    void fn_80128FCC(GasGrain*);    
    void keepGrainPosInEmitterRange(GasEmitter*, GasGrain*);
    bool fn_80129228(Character*, GAS_TYPE);
    bool fn_801292D8(s32, Vec*, GasEmitter*);
    void fn_80129374(GrainParam*, GasGrain*);
    void fn_801294D0(GrainParam*, GasGrain*);
    void fn_8012962C(GasEmitter*, GasGrain*);
    void fn_80129770(GasEmitter*, GasGrain*);
    void fn_80129880(GasEmitter*, GasGrain*);


    // ptmf Unk2 functions
    // 14c
    BOOL fn_8012989C(GasGrain*, GasEmitter*, Vec*, Vec*, f32, f32, f32);
    BOOL fn_80129A98(GasGrain*, GasEmitter*, Vec*, Vec*, f32, f32, f32);
    BOOL fn_80129BC0(GasGrain*, GasEmitter*, Vec*, Vec*, f32, f32, f32);

    BOOL fn_80129C50(GasEmitter*, GasGrain*, Vec*, Vec*, Vec*, f32, f32);
    BOOL suckGrain(GasEmitter*, GasGrain*, Vec*, Vec*, Vec*, f32, f32);
    BOOL fn_8012A0DC(GasEmitter*, GasGrain*, Vec*, Vec*, Vec*, f32, f32);

    void blowGrain(GrainParam*, GasGrain*, Vec*, Vec*, Vec*, f32, f32);
    void create(u16, u16);
    void fn_8012A658();
    bool hasGrains(GasEmitter*);
    JGeometry::TVec3f fn_8012A7FC(GasGrain*, Vec*, Vec*, Vec*);

    // ptmf 170
    void emitType0(GasEmitter*);
    void emitDefault(GasEmitter*);
    void emitIce(GasEmitter*);
    void emitFire(GasEmitter*);
    void emitType9(GasEmitter*);
    void emitType12and13(GasEmitter*);
    void fn_8012AFA4(GasEmitter*);

    void fn_8012AFDC(s32, GAS_ELEMENT, f32);

    void spawnEmitterGrainsWithVel(GasEmitter*, PlayerStatus*, Vec*, Vec*, f32);

    void spawnEmitterGrains(GasEmitter*, Vec*, Vec*, f32);
    void clampMinY(GasEmitter*, GasGrain*);
    void free();
    void resetSpawnTimer(GasEmitter*);
    void setupRender();
    void setRenderState(GasEmitter*);
    void renderEmitter(Mtx, GasEmitter*);
    void applyElementToEnemy();
    
    void initEmitter(Vec*, Vec*, GasEmitter*);
    void capGrainSpeed(GasGrain*);
    void calcForceThreshold(GasEmitter*);
    bool fn_8012F9C8(GasEmitter*);

    GasEmitter* createEmitter(GAS_TYPE, Vec*, Vec*);

    /* 0x000 */ GasEmitter* mGasEmitter;
    /* 0x004 */ GasGrain* mGasGrain;
    /* 0x008 */ u8 mIsPaused;
    /* 0x00C */ saGrainList<GasGrain> mFreeGasGrain;
    /* 0x064 */ saGrainList<GasEmitter> mFreeGasEmitter;
    /* 0x220 */ saGrainList<GasEmitter> mActiveGasEmitter;
    /* 0x3DC */ Unk3DC _3DC;
    /* 0x450 */ Unk450* _450;
    /* 0x454 */ Unk450* _454;
};

#endif
