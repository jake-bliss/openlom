#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_c.h"
void __cdecl op_whathappenedtoattackerunit(GameScript *vm)
{
    ScriptValue v = vm_pop_raise(vm);
    int idx, fx;
    float f;
    if (!script_value_decode(&v, &idx, &fx, &f)) {
        vm->throw_error(0xe);
        return;
    }
    if (idx >= 0 && idx < 15 && combat_attacker_unit_outcomes[idx].b >= 0) {
        ScriptValue r1;
        r1.tag = 1;
        r1.i = combat_attacker_unit_outcomes[idx].a;
        vm_push_valarg(vm, r1);
        ScriptValue r2;
        r2.tag = 1;
        r2.i = combat_attacker_unit_outcomes[idx].b;
        vm_push_valarg(vm, r2);
        ScriptValue r3;
        r3.tag = 1;
        r3.i = combat_attacker_unit_outcomes[idx].c;
        if (vm->sp != 0) {
            ScriptValue *s = vm->stack;
            int n = vm->sp - 1;
            vm->sp = n;
            s[n] = r3;
            return;
        }
        vm->throw_error(3);
        return;
    }
    vm->set_error_message(g_555968);
}
