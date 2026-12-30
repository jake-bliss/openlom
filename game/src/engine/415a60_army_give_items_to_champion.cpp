#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g12sl.h"
struct __attribute__((aligned(8))) Info {
    char p[0x18];
    char lom_gap_0[8]; unsigned char flags;
};
struct Node {
    int kind;
    char p[8];
    int f0c;
};
Info *__cdecl helper427b80(int) __asm__("__Z12art_type_defi");
struct ArmyH : ArmyA {
    void army_give_items_to_champion();
};
void ArmyH::army_give_items_to_champion()
{
    int found = -1;
    for (int i = 0; i < unit_count; i++) {
        if (((G12Sl *)&slots[i])->f525fc0() >= 0) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        for (int b = 0; b < unit_count; b++) {
            if (((G12Sl *)&slots[b])->f525fc0() < 0) {
                for (Node *n = PF(&slots[b], Node *, 48); n != 0; n = PF(&slots[b], Node *, 48)) {
                    if (helper427b80(n->kind)->flags & 0x10)
                        break;
                    g_state.army_transfer_artifact(id, b, id, found, n->f0c);
                }
            }
        }
    }
}
