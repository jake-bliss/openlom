#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setcombatmousetrackproc(GameScript *vm)
{
    combat_mouse_track_proc = vm->pop_inline();
}
