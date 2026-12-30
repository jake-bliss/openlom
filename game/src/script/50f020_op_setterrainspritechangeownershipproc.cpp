#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritechangeownershipproc(GameScript *vm)
{
    terrain_sprite_owner_change_proc = vm->pop_inline();
}
