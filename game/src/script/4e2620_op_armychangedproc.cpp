#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_armychangedproc(GameScript *vm)
{
    army_changed_proc = vm->pop_inline();
}
