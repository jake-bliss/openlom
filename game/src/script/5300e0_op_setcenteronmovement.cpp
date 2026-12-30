#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_setcenteronmovement(GameScript *vm)
{
    Rec400 *r = &g_5a8080[local_player_record_index];
    ScriptValue v = vm->pop_inline();
    switch (v.tag & 0xff) {
    case 1: r->f0 = v.i; break;
    case 2: r->f0 = v.i >> 8; break;
    case 4: r->f0 = (int)v.f; break;
    default: vm->throw_error(0xe);
    }
    g_5aa254 = g_5a8080[local_player_record_index].f0;
}
