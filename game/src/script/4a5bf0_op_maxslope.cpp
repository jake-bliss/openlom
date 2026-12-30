#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_maxslope(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    switch (v.tag & 0xff) {
    case 1: max_slope = (float)v.i; break;
    case 2: max_slope = (float)(v.i * (1.0 / 256.0)); break;
    case 4: max_slope = v.f; break;
    default: vm->throw_error(0xe);
    }
}
