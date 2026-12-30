#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#ifdef __LP64__
void __stdcall army_flee_dir_402020(Entity *);
#else
void __stdcall c5(Entity *);
void __stdcall c13(Entity *);
#endif
struct ArmyH : ArmyA {
    void army_dispatch_order(Entity *a);
#ifdef __LP64__
    void army_helper_403380(Entity *a);
#endif
};
void ArmyH::army_dispatch_order(Entity *a)
{
    ArmyUnit *q = (ArmyUnit *)this;
    if (a->flags & 2) {
        q->army_attack_step_408870(a);
        return;
    }
    switch (PF(this, int, 0)) {
    case 1: q->army_helper_401a60(a); return;
    case 2: q->army_helper_402330(a); return;
    case 0x30: q->army_approach_402740(a); return;
    case 4: q->army_guard_403180(a); return;
#ifdef __LP64__
    case 5: army_helper_403380(a); return;
#else
    case 5: c5(a); return;
#endif
    case 6: q->army_melee_403640(a); return;
    case 7: q->army_dispatch_target_403c50(a); return;
    case 8:
    case 0x32: q->army_order_move_to_dest(a); return;
    case 9: q->army_helper_403eb0(a); return;
    default: q->army_helper_401730(a); return;
    case 0xb: q->army_helper_403e10(a); return;
    case 0xc: q->army_order_move_and_face(a); return;
    case 0xd: q->army_chase_401d20(a); return;
    case 0xe: q->army_order_follow_route(a); return;
    case 0xf: q->army_patrol_404410(a); return;
    case 0x10: q->army_engage_step_4046f0(a); return;
    case 0x11: q->army_arrive_4040e0(a); return;
    case 3: q->army_hold_403d30(a); return;
    case 0x12: q->army_helper_401f50(a); return;
#ifdef __LP64__
    case 0x13: army_flee_dir_402020(a); return;
#else
    case 0x13: c13(a); return;
#endif
    case 0x15: q->army_engage_4028d0(a); return;
    case 0x16: q->army_helper_402a10(a); return;
    case 0x18: q->army_helper_402da0(a); return;
    case 0x19: q->army_helper_402aa0(a); return;
    }
}
