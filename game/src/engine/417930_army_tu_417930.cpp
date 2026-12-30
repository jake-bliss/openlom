#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_value.h"
#include "../../include/lom/types/script.h"
extern GameScript *game_script_vm;
extern int g_5aeef4;
extern int local_player_record_index;
extern int g_5a7d90[];
extern unsigned g_579078;
extern int g_57907c;
extern unsigned g_5a7c54;
extern int g_5a7c58;
extern unsigned g_5a7cfc;
extern int g_5a7d00;
extern unsigned g_5a7cd4;
extern int g_5a7cd8;
extern unsigned g_5a7c04;
extern int g_5a7c08;
extern unsigned g_5a7c0c;
extern int g_5a7c10;
extern unsigned g_5a7c14;
extern int g_5a7c18;
extern unsigned g_5a7c1c;
extern int g_5a7c20;
extern unsigned g_5a7c24;
extern int g_5a7c28;
extern unsigned g_5a7c2c;
extern int g_5a7c30;
extern unsigned g_5a7c34;
extern int g_5a7c38;
inline void pr(int x)
{
    GameScript *vm = game_script_vm;
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    int n = vm->sp;
    if (n != 0) {
        n--;
        vm->sp = n;
        vm->stack[n] = v;
    } else {
        vm->raise_error(3);
    }
}
inline void pt(int x)
{
    GameScript *vm = game_script_vm;
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    if (vm->sp != 0) {
        ScriptValue *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        s[n] = v;
    } else {
        vm->error_code = 3;
        vm->script_report_current_error();
        vm->error_code = 0;
        vm->error_aux = 0;
    }
}
inline void ex(unsigned tag, lom_svpay payload, int n)
{
    game_script_vm->exec_checked(tag, payload, n);
}
inline int cur_side()
{
    return g_5a7d90[local_player_record_index << 8];
}
struct E7 {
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
    virtual int owner();
    char p04[0x28 - 4];
    char lom_gap_0[36]; int id;
    char lom_gap_1[4]; char p2c[0x30 - 0x2c];
    char lom_gap_2[4]; unsigned flags;
    char lom_gap_3[4]; char p34[0x44 - 0x34];
    char lom_gap_4[16]; int f44;
    char lom_gap_5[4]; int f48;
    char lom_gap_6[4]; char p4c[0x58 - 0x4c];
    char lom_gap_7[12]; E7 *f58;
    char p5c[LOM_SZ(0x548 - 0x5c, 2020)];
    int f548;
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    int f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int f5071c0(int o) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int f50c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
    void f4ecd20(E7 *e, int id) __asm__("__lom_abi_781d473f86");
    int f4225a0(E7 *t, int k) __asm__("__ZN2Ar15army_enter_siteEPS_i");
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    int f451bc0() __asm__("__ZN4City11city_get_6cEv");
    void f451bd0() __asm__("__ZN4City13city_clear_6cEv");
    int f446610() __asm__("__ZN4Self14bldg_tu_446610Ev");
};
struct __attribute__((aligned(8))) P7 {
    char p00[0x15d8];
    char lom_gap_0[328]; unsigned char f15d8;
    void f4bb100(E7 *e) __asm__("__ZN7T4bb10018army_helper_4bb100El");
};
struct A7 {
    int f4a8300(int id, int k) __asm__("__ZN3Map20loc_find_id_of_classEii");
};
struct L7 {
    E7 *f4fbe60(E7 *prev, int kind) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
struct __attribute__((aligned(8))) G7 {
    char p00[0x84];
    char lom_gap_0[92]; unsigned f84;
    char lom_gap_1[4]; int f88;
    char lom_gap_2[4]; char p8c[0x482c - 0x8c];
    char lom_gap_3[11040]; A7 a482c;
    char p482d[0x4848 - 0x482d];
    char lom_gap_4[12]; L7 l4848;
    char p4849[0x228a8 - 0x4849];
    char lom_gap_5[13768]; int cur;
    int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv");
    E7 *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    P7 *pl(int o)
    {
        return (o >= 0 && o < 16) ? (P7 *)((char *)this + ((lom_ix(o * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256)) : 0;
    }
    void army_tu_417930();
};
void G7::army_tu_417930()
{LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN2G714army_tu_417930Ev:t~10:15437@src/eng/417930_army_tu_417930.cpp"); LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted flow: V:__ZN2G714army_tu_417930Ev:t~10:15437@src/eng/417930_army_tu_417930.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted flow: V:__ZN2G714army_tu_417930Ev:t~4:15437@src/eng/417930_army_tu_417930.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted type: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:E7@src/eng/417930_army_tu_417930.cpp"); LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted type: V:__ZN2G714army_tu_417930Ev:t~3:15437@src/eng/417930_army_tu_417930.cpp + 0x0 as T:E7@src/eng/417930_army_tu_417930.cpp"); LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted type: V:__ZN2G714army_tu_417930Ev:t~4:15437@src/eng/417930_army_tu_417930.cpp + 0x0 as T:E7@src/eng/417930_army_tu_417930.cpp");
    E7 *e, *t, *u;
    P7 *p;
    if (f484e10())
        return;
    for (e = l4848.f4fbe60(0, 0); e; e = l4848.f4fbe60(e, 0))
        if ((e->flags & 0x40000) && e->f48 == cur)
            break;
    if (!e) {
        P7 *me = pl(cur);
        for (e = l4848.f4fbe60(0, 3); e; e = l4848.f4fbe60(e, 3)) {
            if (e->f451bc0() > 0) {
                int c = cur;
                if (e->owner() == c) {
                    if (!(me->f15d8 & 2)) {
                        pr(e->id);
                        ex(g_5a7c54, LOM_GPAY(g_5a7c58), -1);
                        g_5aeef4 = 1;
                        return;
                    }
                    e->f451bd0();
                }
            }
        }
        for (e = l4848.f4fbe60(0, 2); e; e = l4848.f4fbe60(e, 2)) {
            if (e->f446610()) {
                pr(e->id);
                ex(g_579078, LOM_GPAY(g_57907c), -1);
                g_5aeef4 = 1;
                return;
            }
        }
        return;
    }
    e->flags &= ~0x40000;
    g_5aeef4 = 1;
    if (e->army_is_prisoner())
        return;
    t = f482ac0(a482c.f4a8300(e->f548, 0), 0);
    if (t) {
        if (t->army_is_prisoner() || t->f48 == e->f48) {
            if (!(e->flags & 0x20000))
                return;
            goto tail_e;
        }
        if (e->f48 == cur_side())
            ex(g_5a7cfc, LOM_GPAY(g_5a7d00), 0);
        if (!e->f506100()) {
            if (e->flags & 0x10000) {
                pr(e->id);
                pr(t->id);
                ex(f84, LOM_SVSTORED(f88), -2);
                return;
            }
            if (!(e->flags & 0x20000)) {
                if (e->f48 == cur_side())
                    ex(g_5a7cfc, LOM_GPAY(g_5a7d00), 0);
                pr(e->id);
                pr(t->id);
                ex(g_5a7c1c, LOM_GPAY(g_5a7c20), -2);
                return;
            }
            goto tail_e;
        }
        if (e->f5071c0(t->f48)) {
            pr(1);
            pr(e->id);
            pr(t->id);
            ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
            return;
        }
        pr(0);
        pr(e->id);
        pr(t->id);
        ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
        if (!(e->flags & 0x20000))
            return;
        goto tail_e;
    }
    {
        int id1 = a482c.f4a8300(e->f548, 1);
        t = f482ac0(id1, 1);
        if (t) {
            if (e->f48 == cur_side())
                ex(g_5a7cfc, LOM_GPAY(g_5a7d00), 0);
            if (!t->f50c7f0()) {
                *(unsigned char *)&t->f44 |= 1 << e->f48;
                t->f4ecd20(e, id1);
                if (!(e->flags & 0x20000))
                    return;
                goto tail_e;
            }
            if (t->owner() < 0) {
                if (!e->f4225a0(t, 1))
                    goto unplace;
                *(unsigned char *)&t->f44 |= 1 << e->f48;
                u = t->f58;
                if (!(u->flags & 0x20000))
                    return;
                goto tail_u;
            }
            if (e->owner() == t->owner()) {
                if (!e->f4225a0(t, 1))
                    goto unplace;
                u = t->f58;
                if (!u || !(u->flags & 0x20000))
                    return;
                goto tail_u;
            }
            if (t->f58) {
                if (e->flags & 0x10000) {
                    pr(e->id);
                    pr(t->id);
                    ex(f84, LOM_SVSTORED(f88), -2);
                    return;
                }
                if (!(e->flags & 0x20000)) {
                    if (!g_5a7c34)
                        return;
                    pr(e->id);
                    pr(t->id);
                    ex(g_5a7c34, LOM_GPAY(g_5a7c38), -2);
                    return;
                }
                goto tail_e;
            }
            if (g_5a7c14) {
                pr(e->id);
                pr(t->id);
                ex(g_5a7c14, LOM_GPAY(g_5a7c18), -2);
            }
            if (!e->f4225a0(t, 0))
                goto unplace;
            *(unsigned char *)&t->f44 |= 1 << e->f48;
            u = t->f58;
            if (!u || !(u->flags & 0x20000))
                return;
            goto tail_u;
        unplace:
            if (e->flags & 0x20000) {
                p = pl(e->f48);
                if (p) {
                    p->f4bb100(e);
                    e->f4176d0(0);
                    return;
                }
            }
            goto unplace2;
        }
    }
    t = f482ac0(a482c.f4a8300(e->f548, 3), 3);
    if (t) {
        if (e->flags & 0x20000)
            goto tail_e;
        if (e->f48 == cur_side())
            ex(g_5a7cfc, LOM_GPAY(g_5a7d00), 0);
        if (t->owner() == -1 && g_5a7c0c) {
            pt(t->id);
            pt(e->id);
            ex(g_5a7c0c, LOM_GPAY(g_5a7c10), -2);
            return;
        }
        if (lom_cld(8, &(t->f44)) == 0) {
            if (g_5a7c0c) {
                pt(t->id);
                pr(e->id);
                ex(g_5a7c0c, LOM_GPAY(g_5a7c10), -2);
                return;
            }
            goto kind2;
        }
        if (t->owner() != e->f48) {
            if (!e->f506100()) {
                if (e->flags & 0x10000) {
                    pr(e->id);
                    pr(t->id);
                    ex(f84, LOM_SVSTORED(f88), -2);
                    return;
                }
                if (!(e->flags & 0x20000)) {
                    if (cur != cur_side())
                        return;
                    if (g_5a7c24) {
                        pt(e->id);
                        pt(t->id);
                        ex(g_5a7c24, LOM_GPAY(g_5a7c28), -2);
                        return;
                    }
                    goto kind2;
                }
                goto tail_e;
            }
            if (e->f5071c0(t->owner())) {
                pt(1);
                pt(e->id);
                pr(t->id);
                ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
                return;
            }
            pr(0);
            pr(e->id);
            pr(t->id);
            ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
            if (!(e->flags & 0x20000))
                return;
            goto tail_e;
        }
        if (t->owner() == e->f48) {
            if (e->f4225a0(t, 1))
                return;
        unplace2:
            e->f4176d0(0);
            return;
        }
    }
kind2:
    t = f482ac0(a482c.f4a8300(e->f548, 2), 2);
    if (!t)
        return;
    if (e->flags & 0x20000)
        goto tail_e;
    if (e->f48 == cur_side())
        ex(g_5a7cfc, LOM_GPAY(g_5a7d00), 0);
    if (t->owner() != -1 && t->owner() != e->f48) {
        if (lom_cld(8, &(t->f48)) != 0) {
            if (e->f506100()) {
                if (e->f5071c0(t->owner())) {
                    pt(1);
                    pt(e->id);
                    pt(t->id);
                    ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
                    return;
                }
                pt(0);
                pt(e->id);
                pt(t->id);
                ex(g_5a7cd4, LOM_GPAY(g_5a7cd8), -3);
                if (!(e->flags & 0x20000))
                    return;
                goto tail_e;
            }
            if (e->flags & 0x10000) {
                pt(e->id);
                pt(t->id);
                ex(f84, LOM_SVSTORED(f88), -2);
                return;
            }
            if (!(e->flags & 0x20000)) {
                if (!g_5a7c2c)
                    return;
                pt(e->id);
                pt(t->id);
                ex(g_5a7c2c, LOM_GPAY(g_5a7c30), -2);
                return;
            }
            goto tail_e;
        }
    }
    pt(t->id);
    pt(e->id);
    ex(g_5a7c04, LOM_GPAY(g_5a7c08), -2);
    return;
tail_u:
    p = pl(u->f48);
    if (p)
        p->f4bb100(u);
    return;
tail_e:
    p = pl(e->f48);
    if (p)
        p->f4bb100(e);
}
