#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_inmainview(GameScript *vm)
{
    int s = g_5a8078[local_player_record_index << 8];
    if (s == 2 || (s > 4 && s <= 6)) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
