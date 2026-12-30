#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DS8 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    void art_list_enum_wielded(G1DVm *vm, unsigned a, int *b);
};
void G1DS8::art_list_enum_wielded(G1DVm *vm, unsigned a, int *b)
{
    G1DNode *cur, *nx;
    for (cur = ((G1DSelf *)this)->head; cur; cur = nx) {
        nx = cur->next;
        if ((cur->f10 & 0x1f) == 0 || (PF(h427b80(cur->id), unsigned char, 32) & 0x10) != 0)
            continue;
        *(long *)&g_5788c4 = (long)cur;
        current_artifact_id = cur->fc;
        vm->f4d05e0(a, b);
        int t = vm->f6c;
        vm->f6c = vm->f70;
        if (t != 0)
            return;
    }
}
