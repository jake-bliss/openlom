extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap231.h"

#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g12bt.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#ifdef __LP64__
#define LOM_SLOTID(a, j) (*(int *)((char *)(a) + LOM_USLOTF(j, 0xe4)))
#else
#define LOM_SLOTID(a, j) ((a)[((j) + 3) * 0x13])
#endif
struct Ent4f2470 {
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
    char p04[0x18];
    char lom_gap_0[24]; int f1c;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; unsigned f30;
    char lom_gap_5[4]; char p34[0x14];
    char lom_gap_6[20]; int f48;
    char lom_gap_7[4]; int f4c;
    char lom_gap_8[4]; int f50;
    char lom_gap_9[4]; char p54[0x10];
    char lom_gap_10[8]; int f64;
    char lom_gap_11[4]; int f68;
    char lom_gap_12[4]; int f6c;
    char lom_gap_13[4]; int f70;
    char lom_gap_14[4]; int f74;
    char lom_gap_15[4]; unsigned char f78;
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    int f506110(Ent4f2470 *) __asm__("__ZN5G11Ah24army_flag29_clear_506110EP5G11Ag");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
};
struct Sub4f2470 {
    void f4010d0(Ent4f2470 *) __asm__("__ZN9Obj4010d024army_reset_order_to_idleEP6Entity");
};
struct __attribute__((aligned(8))) A4f2470 {
    char p00[0x20];
    char lom_gap_0[32]; int f20;
    char lom_gap_1[4]; char p24[0x28];
    char lom_gap_2[8]; int f4c;
    char lom_gap_3[4]; int f50;
};
struct Pool4f2470 {
    A4f2470 *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct Cmb4f2470 {
    Ent4f2470 *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
    Ent4f2470 *f44c0c0(int, int *) __asm__("__lom_abi_b4127da079");
    int f47c9e0(int) __asm__("__ZN1S1fEi$75dd1d66");
};
struct __attribute__((aligned(8))) P4f2470 {
    int f00; char lom_gap_0[4]; int  f04; char lom_gap_1[4]; int  f08; char lom_gap_2[4]; int  f0c; char lom_gap_3[4]; int  f10; char lom_gap_4[4]; int  f14; char lom_gap_5[4]; int  f18; char lom_gap_6[4]; int  f1c; char lom_gap_7[4]; int  f20; char lom_gap_8[4]; int  f24; char lom_gap_9[4]; int  f28; char lom_gap_10[4]; int  f2c; char lom_gap_11[4]; int  f30; char lom_gap_12[4]; int  f34; char lom_gap_13[4]; int  f38;
    int army_helper_4f2470();
};
extern Pool4f2470 spell_table;
extern Cmb4f2470 g_5aa12c;
extern GameScript *game_script_vm;
extern P4f2470 spell_cast_data;
extern int g_584ca0;
extern Rec400 g_5a8078[];
extern int army_changed_proc, g_5a7bf8, new_location_proc, g_5a7be8, g_5a7d6c, g_5a7d70;
int P4f2470::army_helper_4f2470()
{
    int o1, o2;
    A4f2470 *a = spell_table.f4efe80(f00);
    Ent4f2470 *b = g_5aa12c.f485080(f24, 0x2f);
    if (g_5a8078[local_player_record_index].f0 != 3) {
        int v = f34;
        if (v >= 0) {
            if (b != 0) {
                if (f28 < 0 || f28 >= b->f4c || LOM_SLOTID((int *)(ArmyA *)b, f14) != v)
                    b = 0;
            }
            if (b == 0) {
                b = g_5aa12c.f44c0c0(v, &o1);
                if (b != 0) {
                    lom_cst(8, &(f24),  (lom_cld(8, &(b->f28))));
                    lom_cst(8, &(f28),  (o1));
                }
            }
        }
        Ent4f2470 *c = g_5aa12c.f485080(f0c, 0x2f);
        int w = f18;
        if (w >= 0) {
            if (c != 0) {
                int x = f14;
                if (x < 0 || x >= c->f4c || LOM_SLOTID((int *)(ArmyA *)c, x) != w)
                    c = 0;
            }
            if (c == 0) {
                c = g_5aa12c.f44c0c0(w, &o2);
                if (c != 0) {
                    lom_cst(8, &(f0c),  (lom_cld(8, &(c->f28))));
                    lom_cst(8, &(f14),  (o2));
                }
            }
        }
    }
    if (b == 0 || a == 0)
        return 0;
    spell_cast_data = *this;
    game_script_vm->exec_checked(a->f4c, LOM_SVSTORED(a->f50), 0);
    if (b->f48 == g_5a7d90[local_player_record_index].f0 && (b->f30 & 0x20) != 0 && g_584ca0 == 0) {
        if (*(int *)((char *)&g_584ae8 + local_player_record_index * 0x400 + (146212)) != 3)
            ((G12Bt *)&g_5a7d90[local_player_record_index])->f52bd30(0);
        g_584ae8.ui_state(1);
        g_584ae8.ui_state(0);
        if (g_5a8078[local_player_record_index].f0 != 3)
            game_script_vm->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    }
    b->f64 = lom_cld(8, &(a->f20));
    int *pt = &b->f68;
    int t = *pt;
    if (t != 0x16 && t != 4 && t != 0x18) {
        if (t != 0x19)
            goto join;
        Ent4f2470 *d = g_5aa12c.f485080(f0c, 0x2f);
        if (d != 0) {
            d->f78 &= 0xef;
            if (g_5aa12c.f47c9e0(b->f48) != 0 && d->f407d50() == 0 && b->f506110(d) != 0) {
                lom_cst(8, &(b->f6c),  (lom_cld(8, &(d->f28))));
                lom_cst(8, &(b->f74),  (lom_cld(8, &(d->f28))));
                lom_cst(8, &(b->f70),  (lom_cld(8, &(d->f1c))));
                lom_cst(8, &(*pt),  (2));
                goto join;
            }
        }
    }
    ((Sub4f2470 *)pt)->f4010d0(b);
join:
    if (b->f420560() != 0) {
        b->f41efa0(2);
        b->v11();
        return 1;
    }
    if (g_5577c8 == b->f48) {
        if (*pt == 0x18 || *pt == 0x19)
            game_script_vm->exec_checked(new_location_proc, LOM_GPAY(g_5a7be8), 0);
        GameScript *vm = (GameScript *)game_script_vm;
        int bv = b->f28;
        VM_PUSH_LOCALVAL(vm, 1, bv);
        game_script_vm->exec_checked(g_5a7d6c, LOM_GPAY(g_5a7d70), -1);
    }
    return 1;
}
