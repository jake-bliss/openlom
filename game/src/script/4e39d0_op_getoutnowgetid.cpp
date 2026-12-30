#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a1.h"
void __cdecl op_getoutnowgetid(GameScript *vm)
{
    EngUnit *u;
    if (!fetch_unit(vm, &u)) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    if (u->flags & 0x1c00000)
        ((B4245a0 *)u)->army_exit_site();
    VM_PUSH_LOCALVAL(vm, 1, u->real_id);
}
