#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getarmyshare(GameScript *vm)
{
    int sum = 0, i;
    float f;
    struct { int id; EngUnit *u; int mode; int b; ScriptValue v; } T;
    T.v = vm->pop();
    if (!script_value_decode(&T.v, &T.mode, &T.b, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    T.v = vm->pop();
    if (!script_value_decode(&T.v, &T.id, &T.b, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    if (vm->sp != 0) {
        int n = vm->sp - 1;
        vm->sp = n;
        lom_cst(8, &(vm->stack[n].tag),  (1));
        lom_cst(8, &(vm->stack[n].i),  (T.id));
    } else
        vm->raise_error(3);
    if (!fetch_unit(vm, &T.u))
        return;
    for (i = 0; i < LOM_UCOUNT(T.u); i++) {
        int ent = *(int *)(USLOT(T.u, i));
        if (ent == -1)
            continue;
        char *rec = 0;
        if (ent >= 0 && ent < g_5cd2f0 && g_5cd2f4 != 0)
            rec = g_5cd2f4 + ((lom_ix(ent * 1000) - 0) / 1000 * 1104 + 0);
        int val = f5221f0(T.id, i) << 8;
        if (T.mode == 0)
            sum += (*(int *)(rec + (412)) * val) >> 16;
        else if (T.mode == 2)
            sum += (*(int *)(rec + (416)) * val) >> 16;
        else if (T.mode == 3)
            sum += (*(int *)(rec + (420)) * val) >> 16;
    }
    if (vm->sp != 0) {
        int n = vm->sp - 1;
        vm->sp = n;
        lom_cst(8, &(vm->stack[n].tag),  (1));
        lom_cst(8, &(vm->stack[n].i),  (sum));
        return;
    }
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
