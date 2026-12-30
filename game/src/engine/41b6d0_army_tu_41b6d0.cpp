#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap19.h"

 
#include "../../include/lom/lp64.h"
 
 
struct __attribute__((aligned(8))) B10bSv {
    int tag;
    char lom_gap_0[4]; int i;
};
struct B10bVm {
    char p00[0x50];
    char lom_gap_0[80]; B10bSv *stack;
    int sp;
    char p58[0x90 - 0x58];
    char lom_gap_1[20]; int error_code;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int error_aux;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d09a0(int tag, lom_svpay payload, int net) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
inline void b10b_push(B10bVm *vm, int x)
{
    B10bSv v;
    v.tag = 1;
    v.i = x;
    if (vm->sp != 0) {
        B10bSv *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        s[n] = v;
        return;
    }
    vm->error_code = 3;
    vm->f4d4550();
    vm->error_code = 0;
    vm->error_aux = 0;
}
extern B10bVm *game_script_vm;
struct __attribute__((aligned(8))) B10bUnits {
    char p00[0x14];
    char lom_gap_0[20]; int hp[12];
    char lom_gap_1[48]; int n;
};
struct B10bObj {
    void f44bdd0(int v) __asm__("__ZN4Army12army_set_f14Ei");
};
struct __attribute__((aligned(8))) B10bSlot {
    int def;
    char lom_gap_0[4]; int n;
    char lom_gap_1[4]; int f08;
    int fc;
    char p10[0x24 - 0x10];
    char lom_gap_2[20]; unsigned flags;
    char lom_gap_3[4]; char p28[0x48 - 0x28];
    char lom_gap_4[8]; int f48;
    void unit_set_special_effect(int a, int b) __asm__("__ZN5G12Sl23unit_set_special_effectEii");
    B10bUnits *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void unit_get_attr_total(int k, int *out) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int f528320(int v) __asm__("__ZN4D2Sy13sl_distributeEi");
    B10bObj *f529180() __asm__("__ZN5G12Sl7f529180Ev");
    void unit_remove_effects(int a, int b) __asm__("__ZN5G12Sl19unit_remove_effectsEji");
    void f4285d0(int id, int i) __asm__("__ZN4Self18army_helper_4285d0Eii");
};
struct __attribute__((aligned(8))) B10bDef {
    char p00[0x14];
    char lom_gap_0[20]; unsigned flags;
    char lom_gap_1[4]; char p18[1000 - 0x18];
char lom_gap_2[80]; };
extern int g_5cd2f0;
extern B10bDef *g_5cd2f4;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/player.h"
struct __attribute__((aligned(8))) B10bPl : Player {
    void f4bfd40(int *buf) __asm__("__ZN1T12tsprite_add5EPi");
};
extern B10bPl player_table[16];
struct B10bRec {
    int state;
    char p04[0x400 - 4];
    int f52d160() __asm__("__ZN5G12Z57f52d160Ev");
};
extern B10bRec g_5a7d90[];
extern int local_player_record_index;
extern int reset_unit_modifiers_proc, g_5a7cf8, new_location_proc, g_5a7be8, g_5a7d2c, g_5a7d30;
struct B10bArmy;
extern B10bArmy *g_5ae950;
struct B10bHook {
    void champion_brain_run(B10bVm *vm, B10bArmy *a, int k) __asm__("__ZN8G1CNodeC18champion_brain_runEP10GameScriptP6Entityi");
};
struct __attribute__((aligned(8))) B10bEnt {
    char p00[0x1c];
    char lom_gap_0[28]; int loc;
    char lom_gap_1[4]; char p20[0x30 - 0x20];
    char lom_gap_2[16]; unsigned flags;
    char lom_gap_3[4]; char p34[0x48 - 0x34];
    char lom_gap_4[20]; int owner;
};
struct B10bGS {
    B10bEnt *f485080(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
};
extern B10bGS g_5aa12c;
struct B10bTab {
    B10bEnt *f4f6000(int id) __asm__("__ZN11EntityTable3getEi");
};
extern B10bTab map_entity_table;
struct B10bOrd {
    void path_pool_release_path(int *p) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
extern B10bOrd path_step_pool;
void __cdecl f526300(B10bArmy *a) __asm__("__Z18army_helper_526300P7InfArmy");
struct B10bArmy {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int player();
    virtual int income(int *buf);
    char p04[0x28 - 4];
    char lom_gap_0[36]; int id;
    char lom_gap_1[4]; char p2c[0x30 - 0x2c];
    char lom_gap_2[4]; unsigned flags;
    char lom_gap_3[4]; char p34[0x48 - 0x34];
    char lom_gap_4[20]; int owner;
    char lom_gap_5[4]; int nslots;
    char lom_gap_6[4]; char p50[0xc4 - 0x50];
    char lom_gap_7[108]; B10bSlot slots[15];
    int f538;
    char lom_gap_8[4]; char p53c[0x548 - 0x53c];
    int f548;
    int f54c;
    int f550;
    int army_tu_41b6d0();
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    void f4c24e0() __asm__("__ZN7T4c24e023army_tick_prisoner_turnEv");
    void f4c2a70() __asm__("__ZN4Self25army_roll_prisoner_escapeEv");
    B10bHook *army_find_champion_with_brain(int *out) __asm__("__ZN8G1CArmyC29army_find_champion_with_brainEPi");
    void f4176d0(int v) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    void f41dc40() __asm__("__ZN4Self14army_tu_41dc40Ev");
    int f415610(B10bEnt *t) __asm__("__ZN5ArmyH19army_can_merge_withEPS_");
    int f41b670() __asm__("__ZN5ArmyH14army_tu_41b670Ev");
    void f420b80(int loc, unsigned fl, int a, int b, int c, int d) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
};
static inline B10bPl *b10b_pl(int o)
{
    return (o >= 0 && o < 16) ? &player_table[o] : 0;
}
int B10bArmy::army_tu_41b6d0()
{
    int i;
    for (i = 0; i < nslots; i++) {
        slots[i].unit_set_special_effect(5, 0);
        B10bUnits *u = slots[i].unit_get_figure_group();
        if (u != 0) {
            for (int j = 0; j < u->n; j++)
                if (u->hp[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(j) * 4) - 40) / 4)] < 1)
                    lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u->hp[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(j) * 4) - 40) / 4)]) - (char *)(u->hp) + 40), &(u->hp[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(j) * 4) - 40) / 4)]),  (1));
        } else if (slots[i].n < 1)
            slots[i].n = 1;
    }
    for (i = 0; i < nslots; i++) {
        int d = slots[i].def;
        B10bDef *df;
        if (d < 0 || d >= g_5cd2f0 || g_5cd2f4 == 0)
            df = 0;
        else
            df = &g_5cd2f4[d];
        if (df->flags & 0x400)
            slots[i].flags |= 0x200000;
        if (df->flags & 0x400000)
            slots[i].flags |= 0x400000;
        if (df->flags & 0x800000)
            slots[i].flags |= 0x800000;
        slots[i].flags |= 8;
        slots[i].f48 = -1;
        int k = 0;
        slots[i].unit_get_attr_total(0x2e, &k);
        int pts = 0;
        int extra = 0;
        if (slots[i].fc == k) {
            slots[i].unit_get_attr_total(0x3d, &pts);
            if (flags & 0x1c00000)
                slots[i].unit_get_attr_total(0x3f, &extra);
            pts += extra;
        } else
            slots[i].unit_get_attr_total(0x3e, &pts);
        if (pts > 0 && slots[i].f528320(pts)) {
            b10b_push(game_script_vm, id);
            b10b_push(game_script_vm, i);
            game_script_vm->f4d09a0(reset_unit_modifiers_proc, LOM_GPAY(g_5a7cf8), -2);
        }
        slots[i].fc = k;
        B10bObj *o = slots[i].f529180();
        if (o != 0) {
            int v = 0;
            slots[i].unit_get_attr_total(0x48, &v);
            if (v < 0)
                v = 0;
            o->f44bdd0(v);
        }
        slots[i].unit_remove_effects(0x20000, -1);
    }
    if (f420560() && (flags & 0x20) && owner == g_5a7d90[local_player_record_index].state && id == g_5a7d90[local_player_record_index].f52d160())
        game_script_vm->f4d09a0(new_location_proc, LOM_GPAY(g_5a7be8), 0);
    f526300(this);
    for (i = 0; i < nslots; i++)
        slots[i].f4285d0(id, i);
    unsigned f = flags;
    if (!(f & 0x1c00000)) {
        B10bPl *p = b10b_pl(player());
        if (p == 0)
            goto tail;
        int buf[5];
        if (income(buf))
            p->f4bfd40(buf);
        if (p->field_15d8 & 2) {
            f = lom_cld(8, &(flags));
            goto clr;
        }
        if (f538 < 0)
            goto tail;
        f = flags | 8;
        goto store;
    }
clr:
    f &= ~8;
store:
    lom_cst(8, &(flags),  (f));
tail:
    f4c24e0();
    if (!f420580())
        f4c2a70();
    g_5ae950 = this;
    game_script_vm->f4d09a0(g_5a7d2c, LOM_GPAY(g_5a7d30), 0);
    B10bHook *h = army_find_champion_with_brain(&i);
    if (h != 0)
        h->champion_brain_run(game_script_vm, this, i);
    if (!(flags & 2) && f54c >= 0) {
        B10bEnt *t = g_5aa12c.f485080(f54c, 0x2f);
        if (t == 0) {
            B10bEnt *e = map_entity_table.f4f6000(f54c);
            if (e == 0 || e->loc != f548) {
                f4176d0(0);
                f41dc40();
                return 1;
            }
        } else {
            if (t->owner == owner && !f415610(t)) {
                f4176d0(0);
                f41dc40();
                return 1;
            }
            if (t->loc != f548 && (flags & 0x40) && !(flags & 0x100000)) {
                if (f538 >= 0)
                    path_step_pool.path_pool_release_path(&f538);
                if (f41b670()) {
                    B10bPl *p = b10b_pl(player());
                    if (p == 0 || (p->field_15d8 & 2)) {
                        f420b80(t->loc, flags & 0x3bc0c8, -1, f54c, f550, 0);
                        f41dc40();
                        return 1;
                    }
                } else
                    t->flags |= 2;
            }
        }
    }
    f41dc40();
    return 1;
}
