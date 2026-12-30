#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
void __stdcall unit_type_eval_level_range(int idx, int val, int *out, unsigned *aux)
{
    char *rec;
    if (idx < 0 || idx >= g_5cd2f0 || g_5cd2f4 == 0)
        rec = 0;
    else
        rec = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    GameScript *vm = g_vm_5a7b78;
    ScriptValue p1;
    p1.tag = 1;
    p1.i = val;
    vm_push_valarg(vm, p1);
    vm = g_vm_5a7b78;
#ifdef __LP64__
    ScriptValue p2 = *(ScriptValue *)(rec + (424));
#else
    int f0 = *(int *)(rec + 0x14c);
    int f1 = *(int *)(rec + 0x150);
    ScriptValue p2;
    p2.tag = f0;
    p2.i = f1;
#endif
    vm_push_valarg(vm, p2);
#ifdef __LP64__
    g_vm_5a7b78->exec_value(unit_level_range_proc, LOM_GPAY(unit_level_range_proc_payload));
#else
    g_vm_5a7b78->exec_value(unit_level_range_proc, LOM_GPAY(unit_level_range_proc_payload));
#endif
    *out = 0;
    *aux = 0;
    vm = g_vm_5a7b78;
    ScriptValue v = vm->pop_inline();
    if (!script_value_decode(&v, (int *)aux, &val, (float *)&idx))
        vm->throw_error(0xe);
    vm = g_vm_5a7b78;
    ScriptValue w = vm->pop_inline();
    LOM_SVW(v, LOM_SVV(w));
    unsigned t = w.tag;
    switch (t & 0xff) {
    case 1:
        *out = v.i;
        return;
    case 2:
        *out = v.i >> 8;
        return;
    case 4:
        *out = (int)v.f;
        return;
    default:
        goto err;
    }
err:
    vm->raise_error(0xe);
}
