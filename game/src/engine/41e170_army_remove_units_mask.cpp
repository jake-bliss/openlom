#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Self : ArmyA {
    int army_remove_units_mask(int mask);
    void a(int, int) __asm__("__ZN5ArmyH16army_remove_slotEii");
};
int Self::army_remove_units_mask(int mask)
{
    int i = 0, bit = 1, n;
    for (n = lom_cld(8, &(unit_count)); n > 0; n--, bit += bit) {
        if (mask & bit)
            a(i, 1);
        else
            i++;
    }
    return 1;
}
