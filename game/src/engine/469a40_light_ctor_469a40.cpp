extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g3dblk.h"
extern G3DBlk camera_preset_matrix;
extern G3DBlk g_5578a0;
struct G3GLight {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void upd();
    int f4;
    int f8; int  fc; int  f10;
    int f14; int  f18; int  f1c; int  f20; int  f24;
    int f28; int  f2c; int  f30; int  f34; int  f38; int  f3c; int  f40; int  f44;
    int pad[(0x64 - 0x48) / 4];
    G3DBlk b64; G3DBlk  ba4; G3DBlk  be4; G3DBlk  b124;
    G3GLight();
};
G3GLight::G3GLight()
{
    b64 = camera_preset_matrix;
    ba4 = g_5578a0;
    be4 = g_5578a0;
    b124 = g_5578a0;
    f8 = 0x40000000;
    fc = 0x40000000;
    f10 = 0x40000000;
    f14 = 0x3f800000;
    f18 = 0x3f800000;
    f1c = 0x3f800000;
    f20 = 0x3f800000;
    f24 = 0x3f800000;
    f28 = 0;
    f2c = 0;
    f30 = 0;
    f34 = 0;
    f38 = 0;
    f3c = 0;
    f40 = 0;
    f44 = 0;
    f4 = -1;
}
