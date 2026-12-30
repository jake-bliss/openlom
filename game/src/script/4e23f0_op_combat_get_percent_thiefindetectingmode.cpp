#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_combat_get_percent_thiefindetectingmode(GameScript *vm)
{
    combat_percent_thief_detecting_proc = vm->pop_inline();
}
