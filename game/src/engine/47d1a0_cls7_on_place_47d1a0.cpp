#define LOM_BIND_0 __asm__("__ZN7T47e99020follower_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4Cls76vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN4Cls76vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls76vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls76vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls76vslot6Ei")
#define LOM_BIND_8 __asm__("__ZN4Cls76vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls76vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN4Cls77vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls77vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls77vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN4Cls77vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN4Cls77vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/units/unit_classes.h"
struct Fx47d1a0 {
    void f4f6760(float *out) __asm__("__lom_abi_b167dd2d05");
};
struct Pj47d1a0 {
    void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern Pj47d1a0 g_5876d0;
extern unsigned char g_583100;
extern float g_54d9b8;
extern int g_55b090[];
extern int g_55b0b0[];
struct F47 { float tmp[2]; float h[4]; float out[11]; };
struct C7p : Entity {
    float f47ced0(int) __asm__("__ZN5Ob47c14cls7_tu_47ced0Ei");
};
struct Cls7 : C7p {
    virtual void vslot7();
};
#ifdef __clang__
static inline float RF(float v) { volatile float t = v; return t; }
static inline double RD(double v) { volatile double t = v; return t; }
void Cls7::vslot7()
{LOM_UNSHIFTED("src/eng/47d1a0_cls7_on_place_47d1a0.cpp: view parted base: T:C7p@src/eng/47d1a0_cls7_on_place_47d1a0.cpp + 0x0 as T:Entity@src/eng/47d1a0_cls7_on_place_47d1a0.cpp");
    if (lom_cld(8, &(EF(int, 88))) == 0)
        return;
    Map *m = (Map *)&g_state.map;
    int loc = location;
    int ix = loc % m->lw;
    int iy = loc / m->lw;
    F47 F;
    ((Fx47d1a0 *)this)->f4f6760(F.tmp);
    float fx, fy;
    if (EF(int, 196) < EF(int, 200)) {
        int k = EF(int, 192) * 4;
        fx = RF((float)(*(int *)((char *)g_55b090 + (lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615760 + lom_ix(k)) - 5618204)) + ix) - g_54d9b8);
        fy = RF((float)(*(int *)((char *)g_55b0b0 + (lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5615792 + lom_ix(k)) - 5618236)) + iy) - g_54d9b8);
        float cx = (float)ix - g_54d9b8;
        float cy = (float)iy - g_54d9b8;
        float fb = (float)EF(int, 200);
        float fa = (float)EF(int, 196);
        fx = RF(((cx - fx) * fa) / fb + EF(float, 184) + fx);
        fy = RF(((cy - fy) * fa) / fb + EF(float, 188) + fy);
    } else {
        fx = RF(((float)ix + EF(float, 184)) - g_54d9b8);
        fy = RF(((float)iy + EF(float, 188)) - g_54d9b8);
    }
    int jy = (int)fy;
    int jx = (int)fx;
    F.h[0] = m->f4a5210_call(jx, jy);
    F.h[1] = m->f4a5210_call(jx + 1, jy);
    F.h[2] = m->f4a5210_call(jx, jy + 1);
    F.h[3] = m->f4a5210_call(jx + 1, jy + 1);
    int mw = m->cw;
    int mh = m->ch;
    float tx = fx;
    if (fx < 0.0f)
        tx = RF((float)mw + fx);
    int ipx = (int)tx;
    float ty = fy;
    if (fy < 0.0f)
        ty = (float)mh + fy;
    float fracx = RF(tx - (float)ipx);
    int ipy = (int)ty;
    double ofx = RD(1.0 - fracx);
    float fracy_u = ty - (float)ipy;
    float fracy = RF(fracy_u);
    F.out[0] = fx - (float)(mw / 2);
    F.out[1] = fy - (float)(mh / 2);
    F.out[2] = (F.h[0] * ofx + fracx * F.h[1]) * (1.0 - fracy_u) + (F.h[2] * ofx + fracx * F.h[3]) * fracy;
    g_5876d0.f469ae0(F.out);
    lom_cst(8, &((*(int *)((char *)this + (24)))),  ((int)F.out[3]));
    lom_cst(8, &((*(int *)((char *)this + (32)))),  ((int)F.out[4]));
    EF(float, 16) = F.out[5];
    if (g_583100 == 2) {
        int sel = PF(&g_state, int, 29552);
        if (sel != -1 && PF(&g_state, unsigned char, 29569) == 7) {
            Entity *t = m->table.get(sel);
            if (t != 0)
                EF(float, 16) = f47ced0(t->location);
        }
    }
}
#else
void Cls7::vslot7()
{
    if (EF(int, 0x2c) == 0)
        return;
    Map *m = (Map *)&g_state.map;
    int loc = location;
    int ix = loc % m->lw;
    int iy = loc / m->lw;
    F47 F;
    ((Fx47d1a0 *)this)->f4f6760(F.tmp);
    float fx, fy;
    if (EF(int, 0x78) < EF(int, 0x7c)) {
        int k = EF(int, 0x74) * 4;
        fx = (float)(*(int *)((char *)g_55b090 + k) + ix) - g_54d9b8;
        fy = (float)(*(int *)((char *)g_55b0b0 + k) + iy) - g_54d9b8;
        float cx = (float)ix - g_54d9b8;
        float cy = (float)iy - g_54d9b8;
        float fb = (float)EF(int, 0x7c);
        float fa = (float)EF(int, 0x78);
        fx = ((cx - fx) * fa) / fb + EF(float, 0x6c) + fx;
        fy = ((cy - fy) * fa) / fb + EF(float, 0x70) + fy;
    } else {
        fx = ((float)ix + EF(float, 0x6c)) - g_54d9b8;
        fy = ((float)iy + EF(float, 0x70)) - g_54d9b8;
    }
    int jy = (int)fy;
    int jx = (int)fx;
    F.h[0] = m->f4a5210_call(jx, jy);
    F.h[1] = m->f4a5210_call(jx + 1, jy);
    F.h[2] = m->f4a5210_call(jx, jy + 1);
    F.h[3] = m->f4a5210_call(jx + 1, jy + 1);
    int mw = m->cw;
    int mh = m->ch;
    float tx = fx;
    if (fx < 0.0f)
        tx = (float)mw + fx;
    int ipx = (int)tx;
    float ty = fy;
    if (fy < 0.0f)
        ty = (float)mh + fy;
    float fracx = tx - (float)ipx;
    int ipy = (int)ty;
    double ofx = 1.0 - fracx;
    float fracy = ty - (float)ipy;
    F.out[0] = fx - (float)(mw / 2);
    F.out[1] = fy - (float)(mh / 2);
    F.out[2] = (F.h[0] * ofx + fracx * F.h[1]) * (1.0 - fracy) + (F.h[2] * ofx + fracx * F.h[3]) * fracy;
    g_5876d0.f469ae0(F.out);
    EF(int, 0xc) = (int)F.out[3];
    EF(int, 0x10) = (int)F.out[4];
    EF(float, 8) = F.out[5];
    if (g_583100 == 2) {
        int sel = PF(&g_state, int, 0x4800);
        if (sel != -1 && PF(&g_state, unsigned char, 0x4809) == 7) {
            Entity *t = m->table.get(sel);
            if (t != 0)
                EF(float, 8) = f47ced0(t->location);
        }
    }
}
#endif

__asm__(".weak_definition __ZTV4Cls7");
