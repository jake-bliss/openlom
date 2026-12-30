#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_setresetunitmodifiersproc(GameScript *vm)
{
    reset_unit_modifiers_proc = vm->pop_inline();
}
