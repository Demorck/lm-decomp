#ifndef MATH_UTILS_H_
#define MATH_UTILS_H_

#include "dolphin/mtx.h"
#include "macros.h"
#include <types.h>

extern u32 lbl_80218210[2][4];
extern f32 lbl_80218230[];
extern f32 sinTable[1024];
extern f32 cosTable[4096];
extern u16 atanTable[1025];
extern BOOL sFlipCullMode;

void randomReset();
u32 randomInt();
u16 atan2BAM(f32 firstAxis, f32 secondAxis);
Vec lineIntersectWithPlane(Vec* f2, Vec* f3, Vec* f4, Vec* f5);
s32 getClosestPointOnLine(Vec* f1, Vec* f2, Vec* f3, f32* f4, Vec* f5);

inline s32 randomIntModulate(s32 val) {
    return randomInt() % val;
}

#define PI_OVER_180 0.017453292f

#define RANDF() (randomInt() / MAX_U32_IN_FLOAT)
static inline f32 randS() { return 1.0f - 2.0f * RANDF(); }
static inline f32 randF() { return RANDF(); }

static inline f32 maxF(f32 a, f32 b) { return a > b ? a : b; }
static inline u16 maxU16(u16 a, u16 b) { return a < b ? b : a; }

static inline f32 minF(f32 a, f32 b) { return a > b ? b : a; }
static inline s16 minS16(s16 a, s16 b) { return a > b ? b : a; }
static inline u8 minU8(u8 a, u8 b) { return a > b ? b : a; }

// TODO determine if this TU owns this, if ResetGX owns this, whatever the case may be.
// TODO declared here for now though, defined in ResetGX.cpp
extern Mtx sDefaultMtx;
extern Vec gZeroVec;

#endif
