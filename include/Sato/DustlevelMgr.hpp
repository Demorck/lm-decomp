#ifndef DUST_LEVEL_MGR
#define DUST_LEVEL_MGR

#include <dolphin/mtx.h>

#include "Koga/Message.hpp"
#include "Sato/GasEffect.hpp"
#include "Sato/saGrainControl.hpp"
#include "System/MathUtils.hpp"

class Dust : public GasBase {
public:
    Dust();

    void fn_8012E350();
    void fn_8012E614(GasEmitter*, u8, u8);

    GasEmitter* fn_8012F25C();
    bool spawnGrainAt(GasEmitter*, GrainParam*, Vec*);
    void update();

    // 1 = Mansion dust (luigi step, dust sucked by the poltergust, etc)
    static GrainParam sGrainParams[5];

    /* 0x458 */ bool mIsDisabled;
    /* 0x459 */ bool _459;
    /* 0x45c */ f32 _45C;
    /* 0x460 */ f32 _460;
    /* 0x464 */ GrainParam* _464;
    /* 0x468 */ Vec* _468;
    /* 0x46C */ Vec* _46C;
    /* 0x470 */ f32 _470;
    /* 0x474 */ u32 mBaseType;
};

struct DustlevelParam {
    /* 0x00 */ DustlevelParam* mNext;
    /* 0x04 */ DustlevelParam* mPrev;

    /* 0x08 */ u8 _08 [0x4];
    /* 0x0C */ Vec mPos;
    /* 0x18 */ u32 mRadius;
    /* 0x1C */ u32 mLevel;
};

struct DustlevelControl {
    /* 0x00 */ saGrainList<DustlevelParam> mParams;
    /* 0x24 */ DustlevelControl* mPrev;
    /* 0x28 */ DustlevelControl* mNext;
};

class DustlevelMgr : public MessageReceiver, public saGrainControl<DustlevelControl, DustlevelParam>  {
public:
    DustlevelMgr();
    virtual ~DustlevelMgr() {};

    // From MessageReceiver
    virtual BOOL vt_0C(ToolDataRef*);
    virtual BOOL vt_10(ToolDataRef*);

    u32 calcCurrentLevel();
    void setup();
    
    /* 0x00 vtable */
    /* 0x04 saGrainControl */
    /* 0x90 */ Dust* _90;
};

#endif
