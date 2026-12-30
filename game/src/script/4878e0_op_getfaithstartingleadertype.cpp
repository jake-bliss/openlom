#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/machine.h"
void __cdecl op_getfaithstartingleadertype(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    switch (v.tag & 0xff) {
    case 1: x = v.i; break;
    case 2: x = v.i >> 8; break;
    case 4: x = (int)v.f; break;
    default: vm->throw_error(0xe); return;
    }
    if (x >= 0 && x < 8) {
        VM_PUSH_LOCALVAL(vm, 1, g_5af0f8[( ( lom_cm ( lom_offmap16146_v , lom_offmap16146_s , 16146 , 5959928 + lom_ix ( x) * 4 ) - 6006100 ) / 4 ) ]);
    } else
        vm->set_error_message(g_55b4c0);
}
