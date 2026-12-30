#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_currentuser(GameScript *vm)
{
    VM_PUSH_LOCALVAL(vm, 1, g_5a7d90[local_player_record_index].f0);
}
