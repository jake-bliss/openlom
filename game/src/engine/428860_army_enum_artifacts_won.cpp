#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DS6 : GameState {
    void army_enum_artifacts_won(G1DVm *vm, unsigned a, int *b);
};
void G1DS6::army_enum_artifacts_won(G1DVm *vm, unsigned a, int *b)
{
    int i = 0;
    g_555d70 = 0;
    g_555d74 = this->field_22c40;
    if (0 < this->field_22c3c) {
        int *p = (int *)((char *)this + (167092));
        do {
            *(long *)&g_5788c4 = (long)(p - 3);
            current_artifact_id = *p;
            vm->f4d05e0(a, b);
            int t = vm->f6c;
            vm->f6c = vm->f70;
            if (t != 0)
                return;
            i++;
            p += (8);
        } while (i < this->field_22c3c);
    }
}
