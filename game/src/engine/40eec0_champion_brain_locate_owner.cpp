#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
int G1CNodeC::champion_brain_locate_owner(Entity **out, int *idx)
{
    if (f08 >= 0) {
        *out = 0;
        *idx = -1;
        return 0;
    }
    ArmyA *a = (ArmyA *)g_state.lookup_army(f48, 0x2f);
    *out = a;
    if (a != 0) {
        int i = 0;
        int n = a->unit_count;
        if (0 < n) {
            int k = f04;
            for (; i < n; i++) {
                if (a->slots[i].w[(14)] == k) {
                    *idx = i;
                    return 1;
                }
            }
        }
    }
    Entity *e = ((G1CGS &)g_state).f44c0c0(f04, idx);
    *out = e;
    if (e == 0)
        return 0;
    f48 = lom_cld(8, &(e->id));
    return 1;
}
