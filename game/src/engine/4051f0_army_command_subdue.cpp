#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g12sl.h"
#include "../../include/lom/types/army_unit.h"
struct G1AQ6 {
    int f4c2330() __asm__("__ZN1S1fEv$0add5e03");
};
int __stdcall army_command_subdue(Entity *a, Entity *b)
{
    if ((~a->flags & 0x100) != 0 && (~b->flags & 0x100) != 0 && a->owner != b->owner) {
        int n = ((G1AQ6 *)a)->f4c2330();
        if (0 < n) {
            int k = ((G12Sl *)&PF(b, int, 384))->f525fc0();
            if (k >= 0) {
                int id = b->id;
                ((ArmyUnit *)a)->command = 6;
                PF(a, char, 377) = 0;
                ((ArmyUnit *)a)->command_arg = (short)id;
                return 1;
            }
        }
    }
    return 0;
}
