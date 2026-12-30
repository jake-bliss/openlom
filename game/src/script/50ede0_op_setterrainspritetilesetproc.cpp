#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritetilesetproc(GameScript *vm)
{
    terrain_sprite_tileset_proc = vm->pop_inline();
}
