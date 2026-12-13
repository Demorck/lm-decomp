#ifndef PLAYER_STATUS_HPP
#define PLAYER_STATUS_HPP

#include "Sato/EnThought.hpp"
#include "Unsorted/MoveObj.hpp"
#include <dolphin/mtx.h>
#include <dolphin/types.h>

class MoveObj;

struct PlayerStatusUnk44 {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ f32 _20;
    /* 0x24 */ u8 _24[0x2C - 0x24];
    /* 0x2C */ f32 _2C;
};

// Lives inside Player at 0x80C, fn_800B1B34 is probably the Player getter for it
struct PlayerStatus {
    /* 0x00 */ Vec* mPos;
    /* 0x04 */ Vec* mVel;
    /* 0x08 */ f32 mSpeed;
    /* 0x0C */ void* _0C;
    /* 0x10 */ void* _10;
    /* 0x14 */ u16 _14;
    /* 0x18 */ u32 mActorId;
    /* 0x1C */ u32 _1C;
    /* 0x20 */ u32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u8 _28;
    /* 0x2C */ u32 _2C;
    /* 0x30 */ EnThought* _30;
    /* 0x34 */ Vec* _34;
    /* 0x38 */ Vec* _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ f32 _40;
    /* 0x44 */ PlayerStatusUnk44* _44;
    /* 0x48 */ s16 _48;
    /* 0x4A */ s16 _4A;
    /* 0x4C */ s16 _4C;
    /* 0x4E */ s16 _4E;
    /* 0x50 */ s16 _50;
    /* 0x52 */ s16 _52;
    /* 0x54 */ u8 _54;
    /* 0x55 */ u8 _55;
    /* 0x56 */ u8 _56;
    /* 0x57 */ u8 _57;
    /* 0x58 */ u8 _58[0x94 - 0x58];
    /* 0x94 */ s32 _94;
    /* 0x98 */ Vec* _98;
    /* 0x98 */ Vec* _9C;
    /* 0xA0 */ void* _A0;
    /* 0xA4 */ f32 _A4;
    /* 0xA8 */ void* _A8;
    /* 0xAC */ u8 _AC[0xBD - 0xAC];
    /* 0xBD */ u8 _BD;
    /* 0xBE */ u8 _BE[0x709 - 0xBE];
    /* 0x709 */ u8 _709; 
    /* 0x70A */ u8 _70A;
    /* 0x70B */ u8 _70B; 
    /* 0x70C */ u8 _70C[0x718 - 0x70C];
    /* 0x718 */ f32 _718;
    /* 0x718 */ void* _71C;
    /* 0x720 */ void* _720;
    /* 0x724 */ void* _724;

    Vec* getVel() { return mVel; }
};

PlayerStatus* fn_800AD39C(s32 playerID);

#endif
