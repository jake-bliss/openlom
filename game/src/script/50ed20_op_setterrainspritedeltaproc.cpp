#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritedeltaproc(GameScript *vm)
{
    map_terrain_sprite_delta_proc = vm->pop_inline();
}
