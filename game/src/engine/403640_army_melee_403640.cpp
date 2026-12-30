#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/types/army_order.h"
struct Q {
    int friendly(int) __asm__("__ZN5G11Ia25army_is_visible_to_playerEi");
    int dead() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    void turn(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void state(int) __asm__("__ZN5Ent4114army_set_stateEi");
    int move(Entity *, Entity *, int, int, int, int) __asm__("__ZN6ArmyAi16army_step_towardEP4Ent7P6Entityijii");
    void idle(Entity *) __asm__("__ZN5ArmyH18army_helper_401730EP6Entity");
    void init(Entity *) __asm__("__ZN9Obj4010d024army_reset_order_to_idleEP6Entity");
    int p403390(Entity *, Entity *) __asm__("__lom_abi_acf184a63b");
};
struct Qs {
    void f(Entity *, Entity *) __asm__("__lom_abi_8fcc0efec9");
};
struct ArmyH : ArmyA {
    void army_melee_403640(Entity *a);
};
void ArmyH::army_melee_403640(Entity *a)
{
    Q *qt = (Q *)this;
    Entity *t = g_state.find(((ArmyOrder *)this)->target, 0);
    if (t != 0) {
        if (((Q *)t)->dead() || t->owner == a->owner || !((Q *)t)->friendly(a->owner)) {
            qt->init(a);
            qt->idle(a);
            return;
        }
    }
    int d = g_state.map.chebyshev(a->location, t->location);
    int dir = g_state.map.direction(a->location, t->location);
    if (dir == 8) {
        OutputDebugStringA("two armies in same location!!\r\n");
        dir = (PF(t, int, 136) - 4) & 7;
    }
    if (LOM_PFU(this, char, 33) == 0 && d == 4) {
        if (((Q *)a)->friendly(t->owner))
            LOM_PFU(this, char, 33) = 1;
    }
    if (d < 2) {
        if (PF(a, int, 136) != dir) {
            ((Q *)a)->turn(dir);
            return;
        }
        PF(a, int, 2400) = 0;
        a->flags &= 0xdfffffff;
        if (LOM_PFU(this, char, 33) == 0 && qt->p403390(a, t) != 0) {
            ((Q *)a)->state(5);
            return;
        }
        ((Qs *)&g_state)->f(a, t);
        return;
    }
    qt->move(a, t, d, dir, 1, t->location);
}
