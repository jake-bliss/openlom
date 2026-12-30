#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl op_defensivemultitargetloc(GameScript *vm)
{
    int x;
    struct { int id; float f; int fx; ScriptValue v; } T;
    T.v = vm_pop_raise(vm);
    if (!script_value_decode(&T.v, &x, &T.fx, &T.f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    T.v = vm_pop_raise(vm);
    if (!script_value_decode(&T.v, &T.id, (int *)&T.f, (float *)&T.fx)) {
        vm->error_code = 0xe;
        goto rep;
    }
    if (((W4b1_4efe80 *)spell_table)->f4efe80(x) == 0) {
        if (vm->sp != 0) { int n = vm->sp - 1; vm->sp = n; lom_cst(8, &(vm->stack[n].tag),  (1)); lom_cst(8, &(vm->stack[n].i),  (-1)); return; }
    } else {
        int r = ((W4b1_409840 *)g_5ae958)->f409840(5, T.id);
        if (vm->sp != 0) { int n = vm->sp - 1; vm->sp = n; lom_cst(8, &(vm->stack[n].tag),  (1)); lom_cst(8, &(vm->stack[n].i),  (r)); return; }
    }
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
