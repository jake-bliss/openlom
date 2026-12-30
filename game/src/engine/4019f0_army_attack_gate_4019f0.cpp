#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"

struct G1AQ {
    void f4193e0(int) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
int __stdcall army_attack_gate_4019f0(Entity *a, Entity *b, int dir)
{
    if (PF(a, int, 136) != dir) {
        ((G1AQ *)a)->f4193e0(dir);
        return 0;
    }
    if ((b->flags & 0x10) != 0) {
        if (b->army().f53c < b->army().f540) {
            int d = (PF(a, int, 136) - b->army().facing()) & 7;
            if (d > 4)
                d = 8 - d;
            if (d >= 2 && b->army().f53c + 1 < b->army().f540) {
                ((G1AQ *)a)->f41efa0(2);
                return 0;
            }
        }
    }
    return 1;
}
