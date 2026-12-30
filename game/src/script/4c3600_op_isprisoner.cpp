#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_isprisoner(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int r = (((W2U *)u)->army_is_prisoner() ? -1 : 0);
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
