#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_getarmycombatdisplayoptions(GameScript *vm)
{
    int x = army_combat_display_options;
    VM_PUSH_LOCALVAL(vm, 1, x);
}
