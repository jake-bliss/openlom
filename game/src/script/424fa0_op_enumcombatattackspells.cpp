#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumcombatattackspells(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (e == 0) {
        if ((char)v.tag != 6 || (v.tag & 0x100)) {
            vm->throw_error(0x12);
            v.tag = 0;
        }
    } else {
        v.tag = 0;
    }
    if ((char)v.tag == 6 && !(v.tag & 0x100)) {
        void *o;
        int idx;
        if (((W4a1B530200 *)&g_584ae8)->sel_get_army_and_unit(&o, &idx))
            ((W4a1Spell *)o)->army_unit_enum_combat_attack_spells(vm, v.tag, LOM_SVV(v), idx);
    }
}
