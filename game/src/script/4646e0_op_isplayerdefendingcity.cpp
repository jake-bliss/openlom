#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_isplayerdefendingcity(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int x;
    switch (v.tag & 0xff) {
    case 1: x = v.i; break;
    case 2: x = v.i >> 8; break;
    case 4: x = (int)v.f; break;
    default: vm->raise_error(0xe); return;
    }
    if (combat_defender_player == x && g_583100 == 2) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
