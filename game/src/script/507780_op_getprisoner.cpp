#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_getprisoner(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        if (((W2U *)u)->army_has_prisoners()) {
            VM_PUSH_LOCALVAL(vm, 1, *(int *)((char *)u + ( 2376 )));
        } else {
            VM_PUSH_LOCALVAL(vm, 1, -1);
        }
    }
}
