#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_getcurrentcombatattackspell(GameScript *vm)
{
    void *o;
    int idx;
    if (((W4a1B530200 *)&g_584ae8)->sel_get_army_and_unit(&o, &idx)) {
        int r = ((W4a1Spell *)o)->army_unit_current_combat_attack_spell(idx);
        VM_PUSH_LOCALVAL(vm, 1, r);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    }
}
