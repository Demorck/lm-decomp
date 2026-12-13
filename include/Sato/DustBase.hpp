#ifndef DUST_BASE_HPP
#define DUST_BASE_HPP

#include "Sato/saGrainControl.hpp"
#include "Unsorted/Player.hpp"
#include "Unsorted/PlayerStatus.hpp"
#include "Unsorted/character.hpp"
#include <dolphin/gx/GXStruct.h>
#include <dolphin/mtx.h>
#include <dolphin/types.h>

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

    Vec* get1C() { return mOrigin; }
    void initFromPlayerStatus(f32);
    void initFrom804D8BF0(f32);
};

struct DustGrain {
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
    /* 0x48 */ s32 mState;
    /* 0x4C */ DustGrain* mNext;
    /* 0x50 */ DustGrain* mPrev;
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

class DustBase;
struct DustEmitter;
typedef BOOL (DustBase::*ConeForceFunc)(DustGrain*, DustEmitter*, Vec*, Vec*, f32, f32, f32);
typedef BOOL (DustBase::*GrainUpdateFunc)(DustEmitter*, DustGrain*);
typedef void (DustBase::*CollisionFunc)(DustEmitter*, DustGrain*);
typedef void (DustBase::*EmitterUpdateFunc)(DustEmitter*);
typedef BOOL (DustBase::*ConeAffectFunc)(DustEmitter*, DustGrain*, Vec*, Vec*, Vec*, f32, f32);
typedef void (*DustPTMFPlaceholder2)(f32 a, f32 b, f32 c);

struct DustEmitter {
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
    /* 0x040 */ saGrainList<DustGrain> mGrainList;
    /* 0x098 */ GrainParam mParam;
    /* 0x140 */ DustEmitter* mNext;
    /* 0x144 */ DustEmitter* mPrev;
    /* 0x148 */ Unk450* _148;
    /* 0x14C */ ConeForceFunc mConeForceFunc;
    /* 0x158 */ GrainUpdateFunc mGrainUpdateFunc;
    /* 0x164 */ CollisionFunc mCollisionFunc;
    /* 0x170 */ EmitterUpdateFunc mEmitterUpdateFunc;
    /* 0x17C */ ConeAffectFunc mConeAffectFunc;
    /* 0x188 */ Vec mMinPos;
    /* 0x194 */ Vec mMaxPos;
    /* 0x1A0 */ Vec mSpawnPos;
    /* 0x1AC */ s32 mType;
    /* 0x1B0 */ DustPTMFPlaceholder2 _ptmf1B0;
    /* 0x1B4 */ u8 mDefaultSpawnCount;
};

class DustBase {
public: 
    enum GAS_TYPE {
        LUIGI_BREATH,
        UNK_1,
        UNK_2,
        UNK_3,
        UNK_4,
        UNK_5,
        UNK_6,
        UNK_7,
        UNK_8,
        UNK_9,
        UNK_10,
        UNK_11,
        UNK_12,
        UNK_13,
        UNK_14,
        UNK_15,
        UNK_16,
    };

    DustBase();
    // no dtor ?

    void init(u16, u16);
    DustGrain* takeFreeGrain();
    bool addGrainToEmitter(DustEmitter*, DustGrain*);
    void freeGrain(DustGrain*);
    DustEmitter* takeFreeEmitter();
    DustEmitter* addEmitterToActiveList(DustEmitter*);
    void freeEmitter(DustEmitter*);
    void sortActiveEmitter();
    void swapAdjacentEmitter(DustEmitter*, DustEmitter*);
    bool fn_80127CDC(DustEmitter*, GrainParam*);
    bool spawnGrainFromEmitter(DustEmitter*, GrainParam*);
    void fn_801282D8(DustEmitter*);
    BOOL fn_80128424(DustEmitter*, DustGrain*);
    BOOL fn_8012867C(DustEmitter*, DustGrain*);
    BOOL fn_801288F4(DustEmitter*, DustGrain*);
    BOOL fn_80128AD8(DustEmitter*, DustGrain*);
    BOOL fn_80128D58(DustEmitter*, DustGrain*);
    void fn_80128FCC(DustGrain*);    
    void keepGrainPosInEmitterRange(DustEmitter*, DustGrain*);
    bool fn_80129228(Character*, s32);
    bool fn_801292D8(s32, Vec*, DustEmitter*);
    void fn_80129374(GrainParam*, DustGrain*);
    void fn_801294D0(GrainParam*, DustGrain*);
    void fn_8012962C(DustEmitter*, DustGrain*);
    void fn_80129770(DustEmitter*, DustGrain*);
    void fn_80129880(DustEmitter*, DustGrain*);


    // ptmf Unk2 functions
    // 14c
    BOOL fn_8012989C(DustGrain*, DustEmitter*, Vec*, Vec*, f32, f32, f32);
    BOOL fn_80129A98(DustGrain*, DustEmitter*, Vec*, Vec*, f32, f32, f32);
    BOOL fn_80129BC0(DustGrain*, DustEmitter*, Vec*, Vec*, f32, f32, f32);

    BOOL fn_80129C50(DustEmitter*, DustGrain*, Vec*, Vec*, Vec*, f32, f32);
    BOOL fn_80129E24(DustEmitter*, DustGrain*, Vec*, Vec*, Vec*, f32, f32);
    BOOL fn_8012A0DC(DustEmitter*, DustGrain*, Vec*, Vec*, Vec*, f32, f32);

    void fn_8012A384(GrainParam*, DustGrain*, Vec*, Vec*, Vec*, f32, f32);
    void fn_8012A598(u16, u16);
    void fn_8012A658();
    bool fn_8012A7DC(DustEmitter*);
    JGeometry::TVec3f fn_8012A7FC(DustGrain*, Vec*, Vec*, Vec*);

    // ptmf 170
    void emitType0(DustEmitter*);
    void emitDefault(DustEmitter*);
    void emitIce(DustEmitter*);
    void emitFire(DustEmitter*);
    void emitType9(DustEmitter*);
    void emitType12and13(DustEmitter*);
    void fn_8012AFA4(DustEmitter*);

    void fn_8012AFDC(s32, s32, f32);

    void fn_8012AFDC(s32, s32);

    void spawnEmitterGrainsWithVel(DustEmitter*, PlayerStatus*, Vec*, Vec*, f32);

    void spawnEmitterGrains(DustEmitter*, Vec*, Vec*, f32);
    void clampMinY(DustEmitter*, DustGrain*);
    void free();
    void resetSpawnTimer(DustEmitter*);
    void setupRender();
    void setRenderState(DustEmitter*);
    void renderEmitter(Mtx, DustEmitter*);
    void fn_8012B918();
    
    void initEmitter(Vec*, Vec*, DustEmitter*);
    void capGrainSpeed(DustGrain*);
    void calcForceThreshold(DustEmitter*);
    bool fn_8012F9C8(DustEmitter*);

    DustEmitter* createEmitter(s32, Vec*, Vec*);

    /* 0x000 */ DustEmitter* mDustEmitter;
    /* 0x004 */ DustGrain* mDustGrain;
    /* 0x008 */ u8 mIsPaused;
    /* 0x00C */ saGrainList<DustGrain> mFreeDustGrain;
    /* 0x064 */ saGrainList<DustEmitter> mFreeDustEmitter;
    /* 0x220 */ saGrainList<DustEmitter> mActiveDustEmitter;
    /* 0x3DC */ Unk3DC _3DC;
    /* 0x450 */ Unk450* _450;
    /* 0x454 */ Unk450* _454;
};

#endif
