#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_setdifficultylevel(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x = -1;
    switch (v.tag & 0xff) {
    case 1: x = v.i; break;
    case 2: x = v.i >> 8; break;
    case 4: x = (int)v.f; break;
    default: vm->throw_error(0xe);
    }
    if (x >= 0 && x <= 2)
        g_5af0f4 = x;
    else
        vm->set_error_message(g_55b46c);
}
