#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
#include "../../include/lom/types/battle_figure.h"
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
#pragma intrinsic(cos, sin)
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern void(__stdcall *g_54d0f8)(char *);
#include "../../include/lom/direct.h"
extern char g_5558a8[], g_555894[], g_555874[];
extern const float g_54d3f8;
extern const double g_54d400, g_54d408;
struct __attribute__((aligned(8))) Def {
    char p00[0x4c];
    char lom_gap_0[76]; int v4c;
    int f522f00() __asm__("__ZN4Q52210obj_522f00Ev");
    int f522f20() __asm__("__ZN7C522f2018army_helper_522f20Ev");
    int f523040() __asm__("__ZN5SlotZ18army_helper_523040Ev");
    int f522b60() __asm__("__ZN4D2Rj8imp_syncEv");
    int f522c90() __asm__("__ZN5SlotZ24unit_type_get_shadow_impEv");
    int f522de0() __asm__("__ZN5SlotZ23unit_type_get_death_impEv");
};
struct SlotQL {
    int f415470() __asm__("__ZN5ArmyH17unit_slot_is_boatEv");
    int f521e70() __asm__("__ZN5G11Id10bit_521e70Ev");
    int f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    int f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
};
struct Sub {
    void f4b0400(int) __asm__("__ZN7T4b040022mount_sprites_set_typeEi");
    void mount_sprites_set_action(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_actionEj");
    void mount_sprites_set_facing(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
};
struct TM {
    void f455680(int, int *, int *) __asm__("__ZN4Army15army_turn_deltaEiPiS0_");
    int f455660(int) __asm__("__ZN9G3ASlots310slots3_getEi");
    void f455290(int, int) __asm__("__ZN5G2rSl21spell_set_idx3_455290Eii");
};
struct Pol {
    float *f41faf0(int, int) __asm__("__ZN3Tri19formation_table_getEii");
};
struct Tab {
    char p[0x54];
    char lom_gap_0[68]; float *v54;
};
struct GS {
    void f483be0(Entity *);
};
extern TM g_5ae8e8;
extern Pol g_5787b8;
Entity *__cdecl f47cbd0();
struct ArmyX : ArmyA {
    void army_tu_411ba0(int st);
    void f41da60() __asm__("__ZN5ArmyH21army_pick_leader_slotEv");
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    void f4f5a90(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void f411a90(int) __asm__("__ZN7A411a9014army_tu_411a90Ei");
    void f4119d0(int) __asm__("__ZN5A411914army_tu_4119d0Ei");
    void f41ebb0(int) __asm__("__ZN5ArmyT24army_start_state_effectsEi");
    int f47d680(int) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f411b50(int) __asm__("__ZN5ArmyH14army_tu_411b50Ei");
    void f41dc40() __asm__("__ZN4Self14army_tu_41dc40Ev");
    void f4f5b70(int) __asm__("__ZN6Holder1fEi$147de341");
    Tab *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
#ifdef __LP64__
static void army_fig_411ba0(Entity *e, int id, int slot, int kind, int st, int c1)
{
    lom_cst(8, &(e->figure().f44),  (id));
    lom_cst(8, &(e->figure().f48),  (slot));
    e->figure().f4c = kind;
    e->figure().f64 = 0;
    e->figure().f68 = 0;
    e->figure().f6c = (float)st;
    e->figure().f70 = (float)c1;
}
#endif
void ArmyX::army_tu_411ba0(int st)
{
    f41da60();
    f420630();
    if (st >= 0)
        lom_cst(8, &(f50),  (st));
    Def *def = 0;
    int di = slots[f50].w[0];
    if (di >= 0 && di < g_5cd2f0 && g_5cd2f4 != 0)
        def = (Def *)(g_5cd2f4 + ((lom_ix(di * 1000) - 0) / 1000 * 1104 + 0));
    if (def == 0) {
        g_54d0f8(g_5558a8);
        f4f5a90(-1);
        return;
    }
    Sub *sub;
    if ((flags & 0x100) && def->f522f00() != 0) {
        f4f5a90(def->f522f20());
        f411a90(def->f523040());
        f4119d0(-1);
        sub = (Sub *)&PF(this, char, 2224);
        sub->f4b0400(-1);
        f41ebb0(PF(this, int, 2200));
    } else {
        f4f5a90(def->f522b60());
        f4119d0(def->f522c90());
        f411a90(def->f522de0());
        f41ebb0(PF(this, int, 2200));
        sub = (Sub *)&PF(this, char, 2224);
        sub->f4b0400(def->v4c);
        sub->mount_sprites_set_action(f47d680(PF(this, int, 2200)));
        f411b50(PF(this, int, 2200));
    }
    f41dc40();
    f4f5b70(PF(this, int, 136));
    sub->mount_sprites_set_facing(PF(this, int, 136));
    if (PF(this, G6Sw *, 2320))
        PF(this, G6Sw *, 2320)->imp_player_set_heading(PF(this, int, 136));
    if (PF(this, G6Sw *, 2336))
        PF(this, G6Sw *, 2336)->imp_player_set_heading(PF(this, int, 136));
    if (location >= 0 && map_get() != 0) {
        int loc = location;
#ifdef __LP64__
        float v = ((Cell *)map_get()->v54)[loc].elev - g_54d3f8;
#else
        float v = *(float *)((char *)map_get()->v54 + loc * 8 + 4) - g_54d3f8;
#endif
        if (v > PF(this, float, 2356))
            PF(this, float, 2356) = v;
    }
    on_place();
    if ((flags & 0x1c00000) && unit_count > 1)
        return;
    Entity *arr[15] = {0};
    int c0 = 0;
    int c1 = 0;
    int n = 0;
    Entity **p = arr;
    for (int i1 = 0; i1 < 15; i1++) {
        Entity *e = g_state.map.table.find_transient(id, i1);
        *p = e;
        if (e != 0) {
            n++;
            p++;
        }
    }
    for (int i2 = 0; i2 < unit_count; i2++) {
        SlotQL *sq = (SlotQL *)&slots[i2];
        if (sq->f415470() != 0) {
            c0++;
            c1++;
        } else if (sq->f521e70() != 0 || sq->f521e30() != 0 || st == i2)
            c0++;
    }
    int t;
    if (c1 > 0)
        t = c0 - 1;
    else
        t = unit_count - 1;
    if (t < 0)
        t = 0;
    if (f420620() != 0)
        t = 2;
    if (n > t) {
        int k = n - t;
        Entity **q = &arr[t];
        st = 6;
        do {
            Entity *e = *q;
            if (e != 0) {
                g_state.fn_483be0(e);
                *q = 0;
            }
            q++;
        } while (--k);
    } else if (n < t) {
        st = 7;
        Entity **q = &arr[n];
        int k = t - n;
        do {
            Entity *e = f47cbd0();
            *q = e;
            g_state.map.insert_entity(e, location);
            q++;
        } while (--k);
    } else
        st = 8;
    if (st == 5)
        g_54d0f8(g_555894);
    if (f420620() != 0) {
        g_5ae8e8.f455680(2, &st, &c1);
        Entity *e = arr[0];
#ifdef __LP64__
        army_fig_411ba0(e, id, 0, g_5ae8e8.f455660(2), st, c1);
#else
        PF(e, int, 0x44) = id;
        PF(e, int, 0x48) = 0;
        PF(e, int, 0x4c) = g_5ae8e8.f455660(2);
        PF(e, int, 0x64) = 0;
        PF(e, int, 0x68) = 0;
        PF(e, float, 0x6c) = (float)st;
        PF(e, float, 0x70) = (float)c1;
#endif
        e->flags |= 0x10;
        e->vslot11();
        g_5ae8e8.f455290(2, e->id);
        g_5ae8e8.f455680(1, &st, &c1);
        e = arr[1];
#ifdef __LP64__
        army_fig_411ba0(e, id, 1, g_5ae8e8.f455660(1), st, c1);
#else
        PF(e, int, 0x44) = id;
        PF(e, int, 0x48) = 1;
        PF(e, int, 0x4c) = g_5ae8e8.f455660(1);
        PF(e, int, 0x64) = 0;
        PF(e, int, 0x68) = 0;
        PF(e, float, 0x6c) = (float)st;
        PF(e, float, 0x70) = (float)c1;
#endif
        e->flags |= 0x10;
        e->vslot11();
        g_5ae8e8.f455290(1, e->id);
        return;
    }
    if (unit_count > 0) {
        Entity **ap = arr;
        int k = 1;
        for (int i3 = 0; i3 < unit_count; i3++) {
            if (i3 != f50) {
                SlotQL *sq = (SlotQL *)&slots[i3];
                if (c1 <= 0 || sq->f521e50() == 0) {
                    float *pp = g_5787b8.f41faf0(unit_count, k);
                    Entity *e = *ap;
                    if (e == 0) {
                        g_54d0f8(g_555874);
                    } else {
                        lom_cst(8, &(e->figure().f44),  (lom_cld(8, &(id))));
                        lom_cst(8, &(e->figure().f48),  (i3));
                        e->figure().f4c = lom_cld ( 8 , & ( slots[i3].w[0]) ) ;
                        e->figure().f64 = 0;
                        e->figure().f68 = 0;
                        double a = -(g_54d408 - (double)PF(this, int, 136) * g_54d400);
                        if (pp == 0) {
                            e->figure().i6c = 0;
                            e->figure().i70 = 0;
                        } else {
                            e->figure().f6c = cos(a + pp[0]) * pp[1];
                            e->figure().f70 = sin(a + pp[0]) * pp[1];
                        }
                        e->vslot11();
                        k++;
                        ap++;
                    }
                }
            }
        }
    }
}
