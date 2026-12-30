#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
#ifdef __LP64__
#define LOM_SLOTID(a, j) (*(int *)((char *)(a) + LOM_USLOTF(j, 0xe4)))
#else
#define LOM_SLOTID(a, j) ((a)[((j) + 3) * 0x13])
#endif
extern char g_5aa12c[];
extern Map g_5ae958;
extern char map_entity_table[];
extern char spell_table[];
extern char spell_request_queue[];
extern char g_5ccffc[];
#ifdef __LP64__
#include "../../include/lom/types/script.h"
#include "../../include/lom/types/script_containers.h"
#include "../../include/lom/types/name_rec.h"
#include "lom_enhanced.h"
#endif
struct E3Pk {
    int id, cnt, amt;
};
struct __attribute__((aligned(8))) E3Ct {
    char p00[0x18];
    char lom_gap_0[24]; int f18; char lom_gap_1[4]; int  f1c;
    char lom_gap_2[4]; char p20[4];
    char lom_gap_3[4]; int f24;
};
struct E3Ch {
    void f44bdb0(int) __asm__("__ZN10G2dArmyF1419army_sub_f14_44bdb0Ei");
};
struct __attribute__((aligned(8))) E3It {
    char p00[0x18];
    char lom_gap_0[8]; int f18;
};
struct E3Ob {
    int p00[10];
    int f28;
};
struct __attribute__((aligned(8))) E3En {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x28 - 0x20];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; unsigned char f30;
    char p31[0x44 - 0x31];
    char lom_gap_5[20]; int f44;
    char lom_gap_6[4]; int f48;
    char lom_gap_7[4]; int f4c;
    char lom_gap_8[4]; char p50[0x60 - 0x50];
    char lom_gap_9[12]; int f60;
    char p64[0x78 - 0x64];
    char lom_gap_10[20]; unsigned char f78;
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    void f4193e0(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f41efa0(unsigned) __asm__("__ZN5Ent4114army_set_stateEi");
    void f506140() __asm__("__ZN5G11Ai26army_flag29_resolve_506140Ev");
};
struct E3Cmb {
    E3En *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
    E3Ob *f44c0c0(int, int *) __asm__("__lom_abi_b4127da079");
    Entity *f482ac0(int, int) __asm__("__ZN9GameState4findEii");
};
struct E3Ce {
    E3Ct *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct E3Ev {
    void combat_spells_used_add(int, int) __asm__("__ZN5G7Tab22combat_spells_used_addEii");
};
struct E3Ord;
struct E3Pb {
    int f4ef5b0(E3Ord *) __asm__("__ZN4G9Nl7f4ef5b0EP4G9Pk");
};
struct __attribute__((aligned(8))) E3Pr {
    int a; char lom_gap_0[4]; int  b;
};
struct E3Vm {
    char p00[0x50];
    char lom_gap_0[80]; int *st;
    int cnt;
    char p58[0x90 - 0x58];
    char lom_gap_1[20]; int f90;
    char lom_gap_2[4]; char p94[0xa4 - 0x94];
    char lom_gap_3[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d09a0(int, lom_svpay, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    void put(E3Pr e)
    {
        if (cnt != 0) {
            int n = cnt - 1;
            cnt = n;
            E3Pr *b = (E3Pr *)st;
            b[n] = e;
        } else {
            f90 = 3;
            f4d4550();
            f90 = 0;
            fa4 = 0;
        }
    }
};
struct __attribute__((aligned(8))) E3Ord {
    int id; char lom_gap_0[4]; int  f04; char lom_gap_1[4]; int  f08; char lom_gap_2[4]; int  f0c; char lom_gap_3[4]; int  f10; char lom_gap_4[4]; int  f14; char lom_gap_5[4]; int  f18; char lom_gap_6[4]; int  p1c[2]; char lom_gap_7[8]; int  f24; char lom_gap_8[4]; int  f28;
    E3Pk *f4f1df0() __asm__("__ZN4G10Q20combat_lookup_4f1df0Ev");
    int order_apply_4f20e0();
};
extern "C" E3It *__cdecl f427b80(int) __asm__("__Z12art_type_defi");
extern E3Vm *game_script_vm;
extern int start_magic_proc, g_5a7d78, g_5577c8, combat_attacker_player, combat_defender_player, g_584ca0;
#ifdef __LP64__
void lom_battle_panel_redraw(GameScript *vm);

static int lom_vm_name(GameScript *vm, const char *s)
{
    for (int i = 0; i < vm->name_next; i++)
        if (vm->names[i] && !__builtin_strcmp(vm->names[i]->name, s))
            return i;
    return -1;
}

static ScriptDictEntry *lom_vm_entry(ScriptDict *d, int name)
{
    for (int i = 0; d && i < d->count; i++)
        if ((d->entries[i].key.tag & 0xff) == 5 && d->entries[i].key.i == name)
            return &d->entries[i];
    return 0;
}

static void lom_rocks_forget_y(GameScript *vm)
{
    int table = lom_vm_name(vm, "terrainsprites"), y = lom_vm_name(vm, "y");
    for (int i = vm->dict_top; table >= 0 && y >= 0 && i >= 0; i--) {
        ScriptDictEntry *t = lom_vm_entry(vm->dict_stack[i], table);
        if (t == 0 || (t->value.tag & 0xff) != 7)
            continue;
        ScriptDictEntry *e = lom_vm_entry((ScriptDict *)t->value.p, y);
        if (e) {
            e->key.tag = 0;
            e->value.tag = 0;
        }
        return;
    }
}
#endif
int E3Ord::order_apply_4f20e0()
{LOM_UNSHIFTED("src/eng/4f20e0_order_apply_4f20e0.cpp: view unknown step: V:__ZN5E3Ord18order_apply_4f20e0Ev:t:54550@src/eng/4f20e0_order_apply_4f20e0.cpp + 0x0 as A:__ZN5G12Sl7f529140Ev:t");
    E3Ct *ct = ((E3Ce *)&spell_table)->f4efe80(id);
    E3Pk *pk = f4f1df0();
    E3En *en = ((E3Cmb *)&g_5aa12c)->f485080(f24, 0x2f);
    if (en == 0 || ct == 0)
        return 0;
#ifdef __LP64__
    if (lom_fix(FIX_CREATE_ROCKS) && ((int *)ct)[6] == 0)
        lom_rocks_forget_y((GameScript *)game_script_vm);
#endif
    int *t = (int *)(ArmyA *)en;
    int i = f28;
    if (i < 0)
        i = 0;
#ifdef __LP64__
    *(int *)((char *)t + LOM_USLOTF(i, 0xe8)) |= 8;
    *(int *)((char *)t + LOM_USLOTF(i, 0x10c)) = -1;
    E3Ch *lk = ((G12Sl *)USLOT(t, i))->f529180();
#else
    t[i * 0x13 + 0x3a] = t[i * 0x13 + 0x3a] | 8;
    t[i * 0x13 + 0x43] = -1;
    E3Ch *lk = ((G12Sl *)(t + i * 0x13 + 0x31))->f529180();
#endif
    if (pk == 0) {
        if (lk == 0)
            return 0;
        lk->f44bdb0(ct->f18);
    } else {
        if (f427b80(pk->id)->f18 & 0x80000) {
            if (pk->cnt < 1)
                return 0;
            pk->cnt = pk->cnt - 1;
        }
        if (f427b80(pk->id)->f18 & 0x60000) {
            int d = ct->f18 - pk->amt;
            if (d <= 0) {
                pk->amt = pk->amt - ct->f18;
            } else {
                if ((f427b80(pk->id)->f18 & 0x20000) == 0)
                    return 0;
                if (lk == 0)
                    return 0;
                lk->f44bdb0(d);
                pk->amt = 0;
            }
        }
    }
    if (en->f420560()) {
        E3Ob *ob = 0;
        int *mp = (int *)((E3Cmb *)&g_5aa12c)->f485080(f0c, 0x2f);
        int k = f18;
        if (k >= 0) {
            if (mp != 0) {
                int j = f14;
                if (j < 0 || j >= mp[( 38 )] || LOM_SLOTID(mp, j) != k)
                    mp = 0;
            }
            if (mp == 0) {
                int out;
                int *r = (int *)((E3Cmb *)&g_5aa12c)->f44c0c0(k, &out);
                mp = r;
                if (r != 0) {
                    lom_cst(8, &(f0c),  (lom_cld(8, &(r[(20)]))));
                    lom_cst(8, &(f14),  (out));
                }
            }
        }
        (void)ob;
        int a = f04;
        int s = en->f1c;
        if (a >= 0) {
            s = a;
        } else if (mp == 0) {
            Entity *u = ((EntityTable *)&map_entity_table)->get(f10);
            if (u == 0)
                u = ((E3Cmb *)&g_5aa12c)->f482ac0(f08, 3);
            if (u != 0)
                s = lom_cld(8, &(u->location));
        }
        if (s != en->f1c) {
            int v = g_5ae958.direction(en->f1c, f04);
            if (en->f44 != v) {
                lom_cst(8, &(en->f44),  (v));
                en->f4193e0(v);
            }
        }
    }
    en->f60 = lom_cld(8, &(ct->f1c));
    en->f41efa0(ct->f24);
    if (en->f420580()) {
        if (en->f48 == combat_attacker_player) {
            ((E3Ev *)&g_5ccffc)->combat_spells_used_add(0, id);
        } else if (en->f48 == combat_defender_player) {
            ((E3Ev *)&g_5ccffc)->combat_spells_used_add(1, id);
        }
        en->f506140();
        int *o = (int *)((E3Cmb *)&g_5aa12c)->f485080(f0c, 0x2f);
        if (o != 0 && o[(36)] != en->f48) {
            en->f78 |= 1;
            ((unsigned char *)o)[(232)] |= 0x14;
        }
        if (g_5577c8 == en->f48) {
            E3Vm *vm = game_script_vm;
            E3Pr e;
            e.a = 1;
            e.b = lom_cld(8, &(en->f28));
            vm->put(e);
            vm = game_script_vm;
            E3Pr e2;
            e2.a = 1;
            e2.b = lom_cld(8, &(id));
            vm->put(e2);
            game_script_vm->f4d09a0(start_magic_proc, LOM_GPAY(g_5a7d78), -2);
        }
    } else if (en->f60 > 0) {
        ((E3Pb *)&spell_request_queue)->f4ef5b0(this);
    }
    int mine = en->f48;
    int own = *(int *)(g_slotbase + local_player_record_index * 0x400);
    if (mine == own && (en->f30 & 0x20) && g_584ca0 == 0) {
        g_584ae8.ui_state(1);
        g_584ae8.ui_state(0);
    }
#ifdef __LP64__
    lom_battle_panel_redraw((GameScript *)game_script_vm);
#endif
    return 1;
}
