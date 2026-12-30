#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setterrainspritebrain(GameScript *vm)
{
    terrain_sprite_brain_proc = vm->pop_inline();
}
