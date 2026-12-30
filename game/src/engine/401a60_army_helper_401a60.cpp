#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct ArmyH : ArmyUnit {
    void army_helper_401a60(Entity *a);
};
struct Q {
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f506100() __asm__("__ZN5G11Af25army_is_moving_stealthilyEv");
    int f4205e0() __asm__("__ZN6ArmySl27army_current_unit_is_rangedEv");
    int f420600() __asm__("__ZN6ArmySl23army_current_unit_rangeEv");
    int f401020(int) __asm__("__ZN5ArmyH18army_helper_401020EPc");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
    int f5071c0(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    Entity *f401760(Entity *, int, int) __asm__("__lom_abi_908e08bde7");
    int f407fd0(Entity *, Entity *, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
    int f4019f0(Entity *, Entity *, int) __asm__("__lom_abi_cd91729c9a");
    void f4193e0(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
    void f407900() __asm__("__ZN4G1BT25combat_rally_group_407900Ev");
    int f409bc0(Entity *, int) __asm__("__lom_abi_f5e1042a94");
    int f4094d0(Entity *, Entity *) __asm__("__ZN5ArmyH18army_helper_4094d0EP6EntityS1_");
    int f408a60(Entity *, Entity *) __asm__("__ZN5ArmyH21army_try_shoot_408a60EP6EntityS1_");
    void f401730(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
    Q *map_get(int, int, int, int, int);
    int f532820();
#ifdef __LP64__
    Q *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f532820(int, int, int, int, int) __asm__("__lom_abi_cc8a00dc36");
#endif
};
extern int g_555148;
extern unsigned char g_583100;
extern int g_5ae918;
void ArmyH::army_helper_401a60(Entity *a0)
{
    Entity *a = a0;
    Q *qt = (Q *)this;
    int lim;
    Entity *t;
    if (((Q *)a)->f420620() != 0)
        return;
    if (((Q *)a)->f506100() != 0)
        return;
    int r;
    if (((Q *)a)->f4205e0() != 0) {
        lim = ((Q *)a)->f420600();
        r = lim;
    } else {
        lim = 1;
        r = g_555148;
    }
    int rng = ((Q *)a)->f401020(r);
    lom_cst(8, &(((ArmyOrder *)this)->dest),  (lom_cld(8, &(a->location))));
    t = g_state.find(((ArmyOrder *)this)->f0c, 0);
    if (t != 0) {
        if (((Q *)t)->f407d50() || t->owner == a->owner || (((Q *)t)->f420620() && ((Q *)t)->f458170()) || !((Q *)t)->f5071c0(a->owner) || g_state.map.chebyshev(((ArmyOrder *)this)->dest, t->location) > rng)
            t = 0;
    }
    if (t == 0) {
        t = qt->f401760(a, ((ArmyOrder *)this)->dest, rng);
        if (t == 0)
            goto fail;
    }
    if ((!((Q *)t)->f420620() || !((Q *)t)->f458170()) && ((Q *)t)->f5071c0(a->owner)) {
        lom_cst(8, &(((ArmyOrder *)this)->f0c),  (lom_cld(8, &(t->id))));
        int d = g_state.map.chebyshev(a->location, t->location);
        int dir = g_state.map.direction(a->location, t->location);
        if (dir != 8) {
            if (lim < d) {
                qt->f407fd0(a, t, d, dir, lim, t->location);
                return;
            }
            if (((Q *)a)->f4205e0() == 0) {
                if (qt->f4019f0(a, t, dir) == 0)
                    return;
            } else {
                if (PF(a, int, 136) != dir) {
                    ((Q *)a)->f4193e0(dir);
                    return;
                }
                if (1 < d) {
                    if (g_state.f47c9e0_call(a->owner) == 0) {
                        if (g_583100 == 2 && g_5ae918 > 0) {
#ifdef __LP64__
                            if (((Q *)a)->map_get()->f532820(a->location, PF(a, int, 2356), t->location, PF(t, int, 2356), 0x3f000000) == 0)
#else
                            if (((Q *)a)->map_get(a->location, PF(a, int, 0x5a8), t->location, PF(t, int, 0x5a8), 0x3f000000)->f532820() == 0)
#endif
                                goto fail;
                        }
                    } else {
                        if (qt->f409bc0(a, d)) {
                            lom_cst(8, &(((ArmyOrder *)this)->kind),  (0x30));
                            return;
                        }
#ifdef __LP64__
                        if (((Q *)a)->map_get()->f532820(a->location, PF(a, int, 2356), t->location, PF(t, int, 2356), 0x3f000000) == 0) {
#else
                        if (((Q *)a)->map_get(a->location, PF(a, int, 0x5a8), t->location, PF(t, int, 0x5a8), 0x3f000000)->f532820() == 0) {
#endif
                            if ((PF(this, int, 40) & 0x100) == 0)
                                goto fail;
                            if (qt->f408a60(a, t) == 0)
                                return;
                        } else {
                            if (qt->f4094d0(a, t))
                                return;
                        }
                    }
                    ((Q *)a)->f41efa0(4);
                    ((Q *)a)->f407900();
                    return;
                }
            }
            ((Q *)a)->f41efa0(3);
            ((Q *)a)->f407900();
            return;
        }
    }
fail:
    qt->f401730(a);
}
