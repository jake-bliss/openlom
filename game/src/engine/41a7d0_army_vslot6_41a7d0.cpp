#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g1dimp.h"
#include "../../include/lom/types/c_g6sw.h"
extern int g_5af134;
extern int g_5aeef4;
extern int local_player_record_index;
extern int g_5a8078[];
extern const float g_54d430;
struct __attribute__((aligned(8))) A6Spr : G6Sw {
    char p00[0xc];
    char lom_gap_0[12]; int frame;
    void f49d880() __asm__("__Z19render_thunk_49d880v");
};
struct A6Q {
    int mount_sprites_any() __asm__("__ZN5G7Tr317mount_sprites_anyEv");
    void f4b0960(int a) __asm__("__ZN7T4b096018cls7_helper_4b0960Ei");
    void mount_sprites_set_action(int a) __asm__("__ZN6G7Tr3b24mount_sprites_set_actionEj");
};
struct A6S {
    void f401fd0(void *a) __asm__("__ZN5ArmyH22army_face_order_targetEP6Entity");
};
struct A6P {
    void f4f2470() __asm__("__ZN7P4f247018army_helper_4f2470Ev");
};
struct A6;
struct A6G {
    A6 *f482ac0(int id, int z) __asm__("__ZN9GameState4findEii");
};
extern A6G g_5aa12c;
struct A6 {
    virtual void v0() __asm__("__ZN4Self16army_dtor_419cd0Ej");
    virtual void v1() __asm__("__ZN5ArmyC6vslot1Eii");
    virtual void v2() __asm__("__ZN5ArmyC6vslot2Eii");
    virtual void v3() __asm__("__ZN5ArmyC6vslot3EPi");
    virtual void v4() __asm__("__ZN7Holder66vslot4Elii");
    virtual void v5() __asm__("__ZN5ArmyC6vslot5Eiii");
    virtual void v6();
    virtual void v7() __asm__("__ZN5ArmyC6vslot7Ev");
    char p04[0x1c - 4];
    char lom_gap_0[24]; int loc;
    char lom_gap_1[4]; int f20;
    char lom_gap_2[4]; char p24[0x28 - 0x24];
    char lom_gap_3[4]; int id;
    A6Spr *spr;
    unsigned flags;
    char lom_gap_4[4]; unsigned char b34;
    char p35[0x58 - 0x35];
    char lom_gap_5[36]; int f58; char lom_gap_6[4]; int  f5c; int  f60; int  f64;
    char lom_gap_7[4]; A6S s68;
    char p69[0x84 - 0x69];
    char lom_gap_8[28]; A6P p84;
    char p85[0xc8 - 0x85];
    char lom_gap_9[68]; int fc8;
    char lom_gap_10[4]; char pcc[0x544 - 0xcc];
    char lom_gap_11[656]; int f544;
    char p548[0x558 - 0x548];
    int f558;
    A6Q q55c;
    char p55d[0x568 - 0x55d];
    char lom_gap_12[12]; G1DImp t568;
    char p569[0x56c - 0x569];
    char lom_gap_13[4]; int f56c;
    char lom_gap_14[4]; char p570[0x588 - 0x570];
    char lom_gap_15[24]; unsigned f588;
    A6Spr *spr58c;
    char p590[0x59c - 0x590];
    char lom_gap_16[4]; float f59c;
    char p5a0[0x5a8 - 0x5a0];
    float f5a8;
    char p5ac[0x5b4 - 0x5ac];
    char lom_gap_17[8]; int f5b4;
    char p5b8[0x5d4 - 0x5b8];
    int f5d4;
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f506190() __asm__("__ZN5G11Qa27army_stealth_cooldown_ticksEv");
    int f419440() __asm__("__ZN5ArmyS21army_slot_flag_419440Ev");
    void f419490(int a) __asm__("__ZN4Self14army_tu_419490Ei");
    void f41efa0(int a) __asm__("__ZN5Ent4114army_set_stateEi");
    int f4209e0(int loc) __asm__("__ZN5ArmyH15army_best_scoreEi");
    int f4f6830(int a) __asm__("__ZN7Holder66vslot6Ei");
    void f401120() __asm__("__ZN5ArmyH18army_helper_401120Ev");
    void f401100() __asm__("__ZN5ArmyH18army_helper_401100Ev");
    void f41dc10(int a) __asm__("__ZN4Self14army_tu_41dc10Ei");
    void f41dc40() __asm__("__ZN4Self14army_tu_41dc40Ev");
    void f41ebb0(int a) __asm__("__ZN5ArmyT24army_start_state_effectsEi");
    int f419f30(int a) __asm__("__ZN6ArmyMv14army_move_tickEi");
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
    void f419af0(int a, int l) __asm__("__ZN4Self14army_tu_419af0Eii");
    int f47d680(int a) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f411b50(int a) __asm__("__ZN5ArmyH14army_tu_411b50Ei");
};
struct ArmyC : A6 {
    virtual int vslot6(int arg);
};
int ArmyC::vslot6(int arg)
{
    f558 = -1;
    b34 |= 2;
    if (flags & 0x40000)
        return 0;
    if (f420580()) {
        if (f5d4 > 0) {
            if (f5d4 > f506190())
                f5d4 = 1;
            f5d4--;
        }
    } else {
        f5d4 = 0;
    }
    if (f419440()) {
        if (f5a8 > f59c) {
            float x = f5a8 - g_54d430;
            f5a8 = x;
            if (x < f59c)
                f5a8 = f59c;
            v7();
        }
        t568.cls7_helper_42dbb0(arg);
        return 1;
    }
    if (!(~flags & 0x100)) {
        f419490(arg);
        return 0;
    }
    if (f420580() && fc8 <= 0 && f544 != 8 && f544 != 9) {
        f41efa0(8);
        return 1;
    }
    if ((g_5af134 + id) % (f4209e0(loc) + 1) != 0) {
        if ((flags & 0x10) && !((flags & 0x1000) && f420560()) || f58 > 0 || f60 > 0 || f64 > 0 || f20 > 0)
            g_5aeef4 = 1;
        return 0;
    }
    if (f58 > 0) {
        g_5aeef4 = 1;
        if (g_5a8078[local_player_record_index << 8] == 3) {
            if (--f58 <= 1) {
                if (f5c > 0) {
                    lom_cst(8, &(f58),  (1));
                    s68.f401fd0(this);
                    f5c--;
                    if (q55c.mount_sprites_any()) {
                        q55c.f4b0960(arg);
                        if (spr58c)
                            spr58c->f49d880();
                    }
                    t568.cls7_helper_42dbb0(arg);
                    return 1;
                }
                lom_cst(8, &(f58),  (0));
                f401120();
            }
            q55c.f4b0960(arg);
            if (spr58c)
                spr58c->f49d880();
            t568.cls7_helper_42dbb0(arg);
            f4f6830(arg);
            return 1;
        }
        lom_cst(8, &(f58),  (0));
    }
    if (f64 > 0) {
        g_5aeef4 = 1;
        f64--;
        q55c.f4b0960(arg);
        goto adv;
    }
    if ((flags & 0x1000) && f420560()) {
        q55c.f4b0960(arg);
        if (spr58c)
            spr58c->f49d880();
        t568.cls7_helper_42dbb0(arg);
        f4f6830(arg);
        return 0;
    }
    if (f60 > 0) {
        g_5aeef4 = 1;
        if (--f60 == 0) {
            int r = f4f6830(arg);
            f41dc10(1);
            f544 = 2;
            f41ebb0(2);
            p84.f4f2470();
            return r;
        }
    }
    if (f20 > 0 || f60 > 0) {
        q55c.f4b0960(arg);
        if (spr58c)
            spr58c->f49d880();
        t568.cls7_helper_42dbb0(arg);
        if (!spr || f60 < 1)
            return f4f6830(arg);
        int n = spr->imp_player_frame_count();
        int cur = spr->frame;
        int a, b;
        int was = spr->f49cb20(&b, &a, 2, -1);
        was |= spr->f49cb20(&b, &a, 4, -1);
        if (cur < n - 1)
            arg = f4f6830(arg);
        else
            arg = 0;
        if (f60 > 1) {
            int now = spr->f49cb20(&b, &a, 2, -1);
            now |= spr->f49cb20(&b, &a, 4, -1);
            if (was && !now) {
                for (int i = 0; i < n; i++) {
                    if (spr->f49cb20(&b, &a, 2, i) || spr->f49cb20(&b, &a, 4, i)) {
                        spr->frame = (LOM_UNSHIFTED("src/eng/41a7d0_army_vslot6_41a7d0.cpp:213: st: access through a polymorphic slot"), i - 1);
                        spr->imp_player_step_frame();
                        lom_cst(8, &(f20),  (n - i));
                        return arg;
                    }
                }
            } else if (spr->frame == n - 1) {
                int k = n - 2 > 0 ? n - 2 : 0;
                spr->frame = (LOM_UNSHIFTED("src/eng/41a7d0_army_vslot6_41a7d0.cpp:221: st: access through a polymorphic slot"), k - 1);
                spr->imp_player_step_frame();
                lom_cst(8, &(f20),  (n - k));
                if (!now)
                    lom_cst(8, &(f56c),  (0));
            }
        }
        return arg;
    }
    if (*(unsigned char *)&f588 & 2) {
        f588 &= ~3;
        f41dc40();
    }
    if (flags & 0x10) {
        int l = loc;
        int i = id;
        int k = f419f30(arg);
        if (!g_5aa12c.f482ac0(i, 0))
            return 1;
        if (k == 1) {
            if (l != loc && army_has_prisoners() == 1) {
                A6 *p = g_5aa12c.f482ac0(f5b4, 0);
                if (p)
                    p->f419af0(arg, l);
            }
            return 1;
        }
        if (l != loc && army_has_prisoners() == 1) {
            A6 *p = g_5aa12c.f482ac0(f5b4, 0);
            if (p)
                p->f419af0(arg, l);
        }
    }
    if (g_5a8078[local_player_record_index << 8] == 3) {
        f401100();
    } else {
        q55c.mount_sprites_set_action(f47d680(2));
        f411b50(2);
        f41ebb0(2);
    }
    q55c.f4b0960(arg);
adv:
    if (spr58c)
        spr58c->f49d880();
    t568.cls7_helper_42dbb0(arg);
    return f4f6830(arg);
}

__asm__(".weak_definition __ZTV5ArmyC");
