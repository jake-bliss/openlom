#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/loccell.h"
#include "../../include/lom/types/sound_manager.h"
extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl floor(double);
#pragma intrinsic(sqrt, atan2)
extern const double g_54dba8;
extern const float const_half;
extern int g_5867b0;
extern int g_5867a8;
extern int g_586774;
extern int g_5867a4;
extern int g_5867a0;
extern int g_5867b4;
extern SoundManager g_585408;
struct C94aec10 : Cls9 {
    void cls9_tu_4aec10();
};
#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(C94aec10, flags) == 96 && __builtin_offsetof(C94aec10, radius) == 172 && __builtin_offsetof(C94aec10, mode) == 180 && __builtin_offsetof(C94aec10, t) == 228, "");
static_assert(__builtin_offsetof(C94aec10, px) == 232 && __builtin_offsetof(C94aec10, az) == 264 && __builtin_offsetof(C94aec10, h0) == 320 && __builtin_offsetof(C94aec10, h1) == 368, "");
static_assert(__builtin_offsetof(C94aec10, steps) == 404 && sizeof(C94aec10) == 408, "");
#pragma clang diagnostic pop
#endif
void C94aec10::cls9_tu_4aec10()
{LOM_UNSHIFTED("src/eng/4ad430_cls9_vslot6_4ad430.cpp: view parted flow: A:__ZN8C94aec1014cls9_tu_4aec10Ev:t + 0x0 as T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp");
    float c[3];
    ArmyUnit *b;
    float v[3];
    int ix, iy;
    ArmyUnit *a = (ArmyUnit *)g_state.find(EF(int, 148), 0);
    b = (ArmyUnit *)g_state.find(EF(int, 160), 0);
    if (a != 0) {
        a->cls9_tu_4ae7e0(&v[0], &v[1], &v[2], EF(int, 196));
        int l = ((Entity *)a)->location;
        ix = l % g_state.map.lw;
        iy = l / g_state.map.lw;
    } else {
        mode |= 0xc0;
    }
    if (EF(unsigned char, 180) & 0x40) {
        int l = EF(int, 136);
        v[0] = 0;
        v[1] = 0;
        ix = l % g_state.map.lw;
        iy = l / g_state.map.lw;
    }
    if (EF(unsigned char, 180) & 0x80)
        PF(v, int, 8) = EF(int, 140);
    int loc;
    if (b != 0) {
        b->cls9_tu_4aeb40(&c[0], &c[1], &c[2]);
        loc = lom_cld(8, &(((Entity *)b)->location));
    } else {
        loc = EF(int, 144);
        c[0] = 0;
        c[1] = 0;
        c[2] = *(float *)((char *)g_state.map.cells + loc * 8 + 4);
    }
    int ix2 = loc % g_state.map.lw;
    int iy2 = loc / g_state.map.lw;
    int dx = ix2 - ix;
    int dy = iy2 - iy;
    if (g_state.map.wrap != 0) {
        int lw = g_state.map.lw;
        int t = lw + dx;
        int s = lw;
        if (t < -dx) {
            dx = t;
            ix2 += s;
        } else if (-dx < dx - lw) {
            t = dx - lw;
            s = -lw;
            dx = t;
            ix2 += s;
        }
        t = lw + dy;
        s = lw;
        if (-dy <= lw + dy) {
            if (dy - lw <= -dy)
                goto done;
            t = dy - lw;
            s = -lw;
        }
        dy = t;
        iy2 += s;
    }
done:
    double d = floor(sqrt((double)(dx * dx + dy * dy)) / radius - g_54dba8);
    steps = (int)d;
    float *p1 = &EF(float, 312);
    if (a != 0)
        a->cls9_tu_4ae5e0(p1, 0, 1);
    else
        g_state.map.fn_4a6600_2(p1, ix, iy);
    float x1 = v[0] + p1[0];
    float y1 = v[1] + EF(float, 316);
    float z1 = v[2] + h0;
    p1[0] = x1;
    EF(float, 316) = y1;
    h0 = z1;
    float *p2 = &EF(float, 360);
    if (b != 0)
        b->cls9_tu_4ae5e0(p2, steps, 1);
    else
        g_state.map.fn_4a6600_2(p2, ix2, iy2);
    float x2 = c[0] + p2[0];
    float y2 = c[1] + EF(float, 364);
    float z2 = c[2] + h1;
    float g = EF(float, 176);
    p2[0] = x2;
    EF(float, 364) = y2;
    h1 = z2;
    pz = h0;
    px = p1[0];
    py = EF(float, 316);
    EF(int, 256) = 0;
    EF(int, 260) = 0;
    az = g;
    t = 0;
    if (steps < 1) {
        vx = x2 - p1[0];
        vy = y2 - EF(float, 316);
        vz = z2 - h0;
    } else {
        vx = (x2 - p1[0]) / d;
        vy = (y2 - EF(float, 316)) / d;
        float z;
        if ((EF(unsigned char, 180) & 4) == 0)
            z = ((z2 - h0) - g * const_half * d * d) / d;
        else
            z = (z2 - h0) / d;
        vz = z;
    }
    EF(float, 268) = (float)atan2(vy, vx);
    flags |= 2;
    if (EF(int, 208) >= 0) {
        g_5867b0 = 0;
        g_5867a8 = g_586774;
        g_5867a4 = EF(int, 208);
        g_5867a0 = -1000;
        g_5867b4 = 0;
        g_585408.f478c00(EF(int, 208));
    }
    vslot11();
}
