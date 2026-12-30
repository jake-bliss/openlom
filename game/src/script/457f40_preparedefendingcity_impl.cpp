#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/gsoff.h"
#endif
struct Fr457 { int b, a, cnt1, c, e, cnt2, y, x, hi; };
void W4c2Cb::f457f40()
{
    int d, f, p, q;
    Fr457 F;
    if (g_5ae918 < 1)
        return;
    switch (g_5ae91c) {
    case 0:
        p = g_5ae924;
        q = g_5ae928;
        F.c = p;
        F.e = q + 5;
        d = p - 3;
        f = q + 1;
        F.a = p + 3;
        F.b = f;
        break;
    case 2:
        F.c = g_5ae924 - 5;
        F.e = g_5ae928;
        d = g_5ae924 - 1;
        F.a = d;
        f = F.e - 3;
        F.b = F.e + 3;
        break;
    case 4:
        p = g_5ae924;
        q = g_5ae928;
        F.c = p;
        F.e = q - 5;
        d = p - 3;
        f = q - 1;
        F.a = p + 3;
        F.b = f;
        break;
    case 6:
        F.c = g_5ae924 + 5;
        F.e = g_5ae928;
        d = g_5ae924 + 1;
        F.a = d;
        f = F.e - 3;
        F.b = F.e + 3;
        break;
    default:
        d = F.hi;
        f = F.hi;
        break;
    }
    int i = g_5ae998;
    F.cnt1 = 0;
    F.cnt2 = 0;
    F.hi = map_entity_high_index;
    for (; i <= F.hi; i++) {
        char *u = (char *)((W4c2CF *)map_entity_table)->f4f6000(i);
        if (!u || *(int *)(u + (8)) != 0 || *(int *)(u + (144)) != combat_defender_player)
            continue;
        W4c2Pe *pe = (W4c2Pe *)u;
#ifdef __LP64__
#define LOM_SPR(u) ((void **)((char *)(void *)((lom_iptr)(u) | 0) + lom_gsoff(0x55c)))
        if (F.cnt1 < 2 && pe->f4205e0() && pe->f4c2330() <= 0 && !(LOM_SPR(u)[0] || LOM_SPR(u)[1] || LOM_SPR(u)[2])) {
#else
        if (F.cnt1 < 2 && pe->f4205e0() && pe->f4c2330() <= 0 && !((W4c2Pf *)(u + 0x55c))->mount_sprites_any()) {
#endif
            if (F.cnt1 == 0) {
                int r = pe->map_get()->f4a51c0(d, f);
                pe->map_get()->f4a6dd0(LOM_PARG(u), *(int *)(u + ( 56 )), r);
            } else if (F.cnt1 == 1) {
                int r = pe->map_get()->f4a51c0(F.a, F.b);
                pe->map_get()->f4a6dd0(LOM_PARG(u), *(int *)(u + ( 56 )), r);
            }
            F.cnt1++;
        } else {
            F.x = F.c; F.y = F.e;
            w4c2_f45a1c0(F.cnt2, *(int *)(u + (136)), &F.x, &F.y);
            int r = pe->map_get()->f4a51c0(F.x, F.y);
            pe->map_get()->f4a6dd0(LOM_PARG(u), *(int *)(u + ( 56 )), r);
            F.cnt2++;
        }
    }
}
