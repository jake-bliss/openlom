#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
struct D3Ent481020 {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    int kind;
    char lom_gap_0[4]; char p08[0x1c - 8];
    char lom_gap_1[20]; int f1c;
    char lom_gap_2[4]; char p20[0x28 - 0x20];
    char lom_gap_3[8]; int f28;
    char lom_gap_4[4]; char p2c[0x3c - 0x2c];
    char lom_gap_5[16]; D3Ent481020 *next;
    int f40;
    char lom_gap_6[4]; int f44;
    D3Ent481020 *f48;
    char p4c[0x54 - 0x4c];
    char lom_gap_7[8]; int f54;
    D3Ent481020 *f58;
    char p5c[LOM_SZ(0x538 - 0x5c, 2000)];
    int f538;
    int f50c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
    int f415610(D3Ent481020 *o) __asm__("__ZN5ArmyH14army_tu_415610EPS_");
    void f415fd0(D3Ent481020 *o) __asm__("__ZN5ArmyW14army_tu_415fd0EPS_");
    void f4225a0(D3Ent481020 *o, int k) __asm__("__ZN2Ar22army_enter_site_4225a0EPS_i");
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
struct D3Cm2481020 {
    int f427880(int *p, int k) __asm__("__ZN7G1CRuns7f427880EPii");
};
extern Map g_5ae958;
extern D3Cm2481020 g_5aeefc;
struct D3Pl481020 {
    char p00[0x64];
    char lom_gap_0[84]; D3Ent481020 **tab;
    void time_place_unit_481020(D3Ent481020 *e);
};
void D3Pl481020::time_place_unit_481020(D3Ent481020 *e)
{LOM_UNSHIFTED("src/eng/481020_time_place_unit_481020.cpp: view parted type: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:D3Ent481020@src/eng/481020_time_place_unit_481020.cpp");
    int slot = e->f1c;
    int bVar3 = 0;
    if (tab != 0) {
        D3Ent481020 *n = ((D3Ent481020 **)tab)[slot * 2];
        while (n != 0) {
            if (bVar3)
                goto L183;
            D3Ent481020 *t = 0;
            int bVar2 = 0;
            switch (n->kind) {
            case 3:
                bVar2 = 1;
                t = (D3Ent481020 *)lom_cld(8, &(n->f44));
                break;
            case 2:
                bVar2 = 1;
                t = n->f48;
                break;
            case 1:
                if (n->v15() == e->v15() && n->f54 >= 0 && n->f50c7f0()) {
                    bVar2 = 1;
                    t = n->f58;
                } else
                    bVar3 = 1;
                break;
            case 0:
                t = n;
                if (n == e)
                    t = 0;
            }
            if (!bVar3) {
                if (t == 0) {
                    if (bVar2) {
                    L215:
                        e->f4225a0(n, 1);
                        return;
                    }
                } else {
                    if (((Entity *)(void *)t)->owner == ((Entity *)(void *)e)->owner && e->f415610(t) && e->f538 < 0 && t->f538 < 0) {
                        if (n->kind == 0) {
                            t->f415fd0(e);
                            return;
                        }
                        goto L215;
                    }
                    if (n->kind == 0 && t->f538 >= 0 && e->f538 < 0 && t->f28 > e->f28)
                        return;
                    bVar3 = 1;
                }
                n = n->next;
            }
        }
    }
    if (!bVar3) {
        unsigned m = g_5ae958.loc_flags(e->f1c);
        if ((e->f54 & m) == 0 && e->f54 != 0)
            bVar3 = 1;
        if (!bVar3)
            return;
    }
L183:
    int iv = e->f44;
    if (e->f538 >= 0)
        iv = g_5aeefc.f427880(&e->f538, 1);
    iv = g_5ae958.loc_step(e->f1c, iv, e->f54);
    if (iv == e->f1c) {
        e->f4176d0(0);
        iv = g_5ae958.map_nearest_free_loc(e->f1c, e->f54);
    }
    if (iv != e->f1c) {
        g_5ae958.move_entity_2(e, e->f1c, iv);
        e->v7();
    }
}
