#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_setarmystealthticksproc(GameScript *vm)
{
    army_stealth_ticks_proc = vm->pop_inline();
}
