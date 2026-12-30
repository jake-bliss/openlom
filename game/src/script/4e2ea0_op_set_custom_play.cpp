#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_set_custom_play(GameScript *vm)
{
    custom_play_proc = vm->pop_inline();
}
