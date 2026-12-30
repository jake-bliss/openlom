#include "../../include/lom/unit.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/army_unit.h"

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/sound_manager.h"
extern char missile_msg_reacquired_caster[];
extern int g_5aeef4;
struct Imp4ad430 {
    char p00[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; char p8[4];
    char lom_gap_2[4]; int fc;
    char lom_gap_3[4]; char p10[0x3c - 0x10];
    char lom_gap_4[44]; Imp4ad430 *f3c;
    unsigned imp_player_frame_count() __asm__("__ZN4G6Sw22imp_player_frame_countEv");
    void f49d880() __asm__("__Z19render_thunk_49d880v");
    void imp_player_set_sequence(int) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    void imp_player_step_frame() __asm__("__ZN4G6Sw21imp_player_step_frameEv");
    int imp_seq_is_valid(int) __asm__("__ZN4G6Mp16imp_seq_is_validEi");
    int f49cb20(int *, int *, int, int) __asm__("__ZN4G6Sw7f49cb20EPiS0_ii");
};
struct Gs4ad430 : GameState {
    Entity *f44c0c0(int, int *) __asm__("__lom_abi_b4127da079");
};
extern SoundManager g_585408;
extern int g_5867b0, g_5867a8, g_586774, g_5867a4, g_5867a0, g_5867b4;
extern EntityTable map_entity_table;
struct Tc4ad430 {
    Entity *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
extern Tc4ad430 spell_table;
extern Map g_5ae958;
struct __attribute__((aligned(8))) Ms4ad430 {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    void f4f1650(void *, int) __asm__("__ZN4Self18cls9_helper_4f1650Eli");
    void f401160(void *) __asm__("__ZN7T40116018cls9_helper_401160EPv");
};
struct Vt4ad430 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};
struct C6 {
    virtual void vp_();
    char p04[0x18];
    char lom_gap_0[24]; int f1c;
    char lom_gap_1[4]; char p20[0x2c - 0x20];
    char lom_gap_2[12]; Imp4ad430 *f2c;
    unsigned f30;
    char lom_gap_3[4]; char p34[0x4c - 0x34];
    char lom_gap_4[16]; int f4c; int  f50; int  f54; int  f58; int  f5c;
    char p60[0x70 - 0x60];
    unsigned f70;
    char p74[0x7c - 0x74];
    int f7c; int  f80; int  f84; int  f88;
    char p8c[4];
    int f90;
    char p94[0xa0 - 0x94];
    int fa0;
    char pa4[0xd8 - 0xa4];
    int fd8;
    char pdc[0xe4 - 0xdc];
    Imp4ad430 *fe4; Imp4ad430  *fe8;
    void f4aec10() __asm__("__ZN8C94aec1014cls9_tu_4aec10Ev");
    void f4adc70() __asm__("__ZN7T4adc7022missile_jitter_headingEv");
};
struct Cls9 : C6 {
    virtual int vslot6(int);
};
int Cls9::vslot6(int)
{
    int ia, ib, n;
    Entity *t, *c, *r, *p, *q, *l;
    unsigned fl;
#ifdef __LP64__
    lom_dbg_tn("c9", (long)lom_cld(8, &(f30)), 0, 0, 0);
#endif
    g_5aeef4 = 1;
    if (!(f30 & 4))
        goto l2;
    if (f2c == 0)
        goto kill;
    n = f2c->imp_player_frame_count();
    if (f2c->fc == n - 1)
        goto kill;
adv:
    f2c->f49d880();
    if (fe8 != 0)
        fe8->f49d880();
    if (fe4 == 0)
        return 1;
    fe4->f49d880();
    return 1;
small:
    if (!(f70 & 0x10000) && f7c >= 0) {
        Entity *e = g_state.find(f50, 0);
        if (e == 0)
            goto kill;
        Imp4ad430 *m = PF(e, Imp4ad430 *, 88);
        if (m == 0)
            goto kill;
        int k = m->f4;
        if (k != f7c) {
            if (k != 2 && k != 1) {
                g_state.map_delete_entity(this);
                return 1;
            }
        } else {
            if (!m->f49cb20(&ia, &ib, f80, -1))
                return 1;
        }
    }
    f4aec10();
    return 1;
kill:
    g_state.map_delete_entity(this);
    return 1;
l2:
    if (!(f30 & 2))
        goto small;
    n = fa0++;
    n++;
    if (f88 != 0 && n > f88) {
        g_state.map_delete_entity(this);
        return 1;
    }
    if ((f70 & 0x100) && f1c == f4c) {
        g_state.map_delete_entity(this);
        return 1;
    }
    ((Vt4ad430 *)this)->s7();
    t = map_entity_table.get(f5c);
    if (t != 0 && t->location == f1c) {
        if (f58 >= 0) {
            c = g_state.find(f50, 0);
            if (c != 0) {
                int i = f54;
                if (i < 0 || i >= PF(c, int, 152) || f58 != (*lom_uword(lom_urow((char *)(c), (i)), (0x20))))
                    c = 0;
                if (c != 0)
                    goto cont;
            }
            r = ((Gs4ad430 &)g_state).f44c0c0(f58, &ib);
            if (r != 0) {
                OutputDebugStringA(missile_msg_reacquired_caster);
                f50 = ( lom_cld ( 8 , & PF(r, int, 80 ) ));
                f54 = ib;
            }
        }
    cont:
        p = g_state.find(f5c, 0);
        if (p != 0) {
            ((Ms4ad430 *)p)->f401160(this);
        } else {
            q = spell_table.f4efe80(f84);
            if (q != 0)
                ((Ms4ad430 *)q)->f4f1650(this, t->id);
        }
        if (f88 == 0) {
            g_state.map_delete_entity(this);
            return 1;
        }
        if (f70 & 8)
            f4adc70();
    }
    if (f70 & 0x20) {
        l = g_5ae958.loc_find_of_class(f1c, 0);
        if (l != 0) {
            f5c = ( lom_cld ( 8 , & PF(l, int, 80 ) ));
            ((Ms4ad430 *)l)->f401160(this);
            if (f88 == 0) {
                g_state.map_delete_entity(this);
                return 1;
            }
            if (f70 & 8)
                f4adc70();
        }
    }
    fl = f70;
    if (fl & 0x100000)
        fd8 = 0;
    if (fd8 != 0) {
        if (!(fl & 4)) {
            if (f90 >= 0) {
                g_5867b0 = 0;
                g_5867a8 = g_586774;
                g_5867a4 = f90;
                g_5867a0 = -1000;
                g_5867b4 = 0;
                g_585408.f478c00(f90);
            }
            if (f2c != 0 && f2c->f3c != 0 && f2c->f3c->imp_seq_is_valid(1)) {
                f30 |= 4;
                f2c->imp_player_set_sequence(1);
                f2c->fc = (LOM_UNSHIFTED("src/eng/4ad430_cls9_vslot6_4ad430.cpp:211: st: access through a polymorphic slot"), -1);
                f2c->imp_player_step_frame();
                if (fe8 != 0)
                    fe8->imp_player_set_sequence(1);
                if (fe4 == 0)
                    return 1;
                fe4->imp_player_set_sequence(1);
                return 1;
            }
            goto kill;
        }
        if (fl & 8)
            f4adc70();
        fd8 = 0;
    }
    if (f2c == 0)
        return 0;
    goto adv;
}

__asm__(".weak_definition __ZTV4Cls9");
