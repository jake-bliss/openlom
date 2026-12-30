#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct G1AF3 {
    int f405a00() __asm__("__ZN5G1AF029army_order_is_damaging_targetEv");
};
int __stdcall army_is_damaging_target(int id)
{
    Entity *e = g_state.find(id, 0);
    if (e == 0) return 0;
    return ((G1AF3 *)((char *)e + (200)))->f405a00();
}
