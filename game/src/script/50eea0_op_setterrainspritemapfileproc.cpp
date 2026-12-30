#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritemapfileproc(GameScript *vm)
{
    terrain_sprite_mapfile_proc = vm->pop_inline();
}
