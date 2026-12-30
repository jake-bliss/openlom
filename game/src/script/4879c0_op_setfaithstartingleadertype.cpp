#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/machine.h"
void __cdecl op_setfaithstartingleadertype(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int val;
    switch (a.tag & 0xff) {
    case 1: val = a.i; break;
    case 2: val = a.i >> 8; break;
    case 4: val = (int)a.f; break;
    default: vm->throw_error(0xe); return;
    }
    ScriptValue b = vm->pop_inline();
    int idx;
    switch (b.tag & 0xff) {
    case 1: idx = b.i; break;
    case 2: idx = b.i >> 8; break;
    case 4: idx = (int)b.f; break;
    default: vm->throw_error(0xe); return;
    }
    if (idx >= 0 && idx < 8) {
        if (val >= 0 && val <= 2)
            g_5af0f8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5959928 + lom_ix(idx) * 4) - 6006100) / 4)] = val;
        else
            vm->set_error_message(g_55b4d0);
    } else
        vm->set_error_message(g_55b4c0);
}
