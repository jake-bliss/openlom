#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_findlightlevelrange(GameScript *vm)
{
    int b[2];
    ((B51b020 *)g_5876d0)->map_view_get_light_level_range(&b[0], &b[1]);
    VM_PUSH_LOCALVAL(vm, 1, b[0]);
    VM_PUSH_LOCALVAL(vm, 1, b[1]);
}
