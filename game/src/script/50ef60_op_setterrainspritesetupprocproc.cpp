#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritesetupprocproc(GameScript *vm)
{
    terrain_sprite_setup_proc = vm->pop_inline();
}
