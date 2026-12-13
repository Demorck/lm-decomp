#include "dolphin/mtx.h"
#include "types.h"

struct Unk_804D8BF0_inside {
    /* 0x00 */ u8 _00[0x44];
    /* 0x44 */ Vec mPos;
};

struct Unk_804D8BF0 {
    Vec* getVel() {
        Vec* vel = nullptr;
        if (mIsValid) {
            vel = &mVel;
        }
        return vel;
    }
    f32 get_14() {
        f32 tmp = 0.0f;
        if (mIsValid) {
            tmp = _14;
        }
        return tmp;
    }
    Vec* getPos() {
        Vec* pos = nullptr;
        if (mIsValid) {
            pos = &_00->mPos;
        }
        return pos;
    }
    Vec* getDir() {
        Vec* dir = nullptr;
        if (mIsValid) {
            dir = &mDir;
        }
        return dir;
    }

    /* 0x00 */ Unk_804D8BF0_inside* _00;
    /* 0x04 */ u8 _04[0x14 - 0x04];
    /* 0x14 */ f32 _14;
    /* 0x18 */ u8 _18[0x24 - 0x18];
    /* 0x24 */ Vec mVel;
    /* 0x30 */ Vec mDir;
    /* 0x3C */ bool mIsValid;
};

struct Unk_804D8BF0_wrapper {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ Unk_804D8BF0* _34;
};
