#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_armyturnstodestination(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int r = ((W2U *)u)->army_turns_to_destination();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
