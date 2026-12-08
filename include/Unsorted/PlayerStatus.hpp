#ifndef PLAYER_STATUS_HPP
#define PLAYER_STATUS_HPP

#include "Unsorted/MoveObj.hpp"
#include <dolphin/mtx.h>
#include <dolphin/types.h>

class MoveObj;

struct PlayerStatusUnk30 {
    /* 0x000 */ u8 _000[0x808];
    /* 0x808 */ MoveObj* _808;
};

struct PlayerStatusUnk44 {
    /* 0x00 */ u8 _00[0x20];
    /* 0x20 */ f32 _20;
    /* 0x24 */ u8 _24[0x2C - 0x24];
    /* 0x2C */ f32 _2C;
};

// fn_800AD39C pisses me off so i dig into this rabbit hole a little bit. Comments are for you to double check my facts
// fn_800AD39C wraps litteraly this line: "getPlayer(index) + 0x80C"
// with a ripgrep, i've found this function: fn_800B84E4 that tells a lot about this struct
// called it PlayerStatus because it seems to be it (used in DustBase for some stuff about status)
struct PlayerStatus {
    /* 0x00 */ Vec* mPos;
    /* 0x04 */ Vec* mVel; // used in dustbase
    /* 0x08 */ f32 mSpeed;
    /* 0x0C */ void* _0C;
    /* 0x10 */ void* _10;
    /* 0x14 */ u16 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1C;
    /* 0x20 */ u32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u8 _28;
    /* 0x2C */ u32 _2C;
    /* 0x30 */ PlayerStatusUnk30* _30; // used in dustbase
    /* 0x34 */ Vec* _34;
    /* 0x38 */ Vec* _38;
    /* 0x3C */ f32 _3C; // used in dustbase
    /* 0x40 */ f32 _40; // used in dustbase
    /* 0x44 */ PlayerStatusUnk44* _44; // used in dustbase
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
    /* 0x94 */ s32 _94; // used in dustbase
    /* 0x98 */ u8 _98[0xA8 - 0x98];
    /* 0xA8 */ void* _A8; // used in dustbase
    /* 0xAC */ u8 _AC[0x709 - 0xAC];
    /* 0x709 */ u8 _709; // used in dustbase 
    /* 0x70A */ u8 _70A[0x724 - 0x70A];

    Vec* getVel() { return mVel; }
};

PlayerStatus* fn_800AD39C(s32 playerID);

#endif
