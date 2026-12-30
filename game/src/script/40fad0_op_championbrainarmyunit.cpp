#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_championbrainarmyunit(GameScript *vm)
{
    int a = champion_brain_army_id;
    VM_PUSH_LOCALVAL(vm, 1, a);
    int b = g_555734;
    VM_PUSH_LOCALVAL(vm, 1, b);
}
