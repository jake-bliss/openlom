#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
extern ScriptValue unit_maintenance_proc;
extern int __cdecl f4026a0(ScriptValue *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
struct D5Pop {
    void f40adb0(ScriptValue *out) __asm__("__lom_abi_bc09d13cdd");
};
struct D5V5 {
    unsigned v[5];
    void zero()
    {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
        v[4] = 0;
    }
};
int __stdcall unit_get_maintenance_cost(unsigned a, int b, unsigned *out)
{
    unsigned *o = out;
    GameScript *vm;
    ScriptValue v;
    int k;
    ((D5V5 *)out)->zero();
    vm = game_script_vm;
    VM_PUSH_LOCALVAL(vm, 1, a);
    vm = game_script_vm;
    {
        ScriptValue w;
        w.tag = 1;
        w.i = b;
        if (vm->sp != 0) {
            int n = vm->sp - 1;
            vm->sp = n;
            vm->stack[n] = w;
        } else {
            vm->raise_error(3);
        }
    }
    game_script_vm->exec_value(unit_maintenance_proc.tag, LOM_SVV(unit_maintenance_proc));
    vm = game_script_vm;
    v = vm_pop_raise(vm);
    if (!f4026a0(&v, (int *)&a, (int *)(o + 4), (int *)&out))
        vm->raise_error(0xe);
    vm = game_script_vm;
    ((D5Pop *)vm)->f40adb0(&v);
    if (!f4026a0(&v, (int *)&a, (int *)(o + 3), (int *)&out)) {
        vm->throw_error(0xe);
    }
    vm = game_script_vm;
    ((D5Pop *)vm)->f40adb0(&v);
    if (!f4026a0(&v, (int *)&a, (int *)(o + 2), (int *)&out)) {
        vm->throw_error(0xe);
    }
    vm = game_script_vm;
    ((D5Pop *)vm)->f40adb0(&v);
    if (!f4026a0(&v, (int *)&a, (int *)(o + 1), (int *)&out)) {
        vm->throw_error(0xe);
    }
    vm = game_script_vm;
    ((D5Pop *)vm)->f40adb0(&v);
    if (!f4026a0(&v, (int *)&a, (int *)o, (int *)&out)) {
        vm->throw_error(0xe);
    }
    for (k = 0; k < 5; k++)
        o[k] = -o[k];
    return 1;
}
