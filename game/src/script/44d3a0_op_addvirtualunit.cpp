#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_w4b1.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
void __cdecl op_addvirtualunit(GameScript *vm)
{
    W4b1_Slot slot;
    int n = 0;
    float f;
    struct { int b; int a; int fx; ScriptValue v; } T;
    W4B1_POPR(vm, T.v);
    if (!script_value_decode(&T.v, &T.a, &T.fx, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    W4B1_POPR(vm, T.v);
    if (!script_value_decode(&T.v, &T.b, &T.fx, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    {
        slot.unit_slot_init(T.b, 0x200);
        for (int i = 0; i < T.a; i++)
            if (g_5869f8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5794296 + lom_ix(i) * 4) - 5827808) / 4)] > -1)
                n++;
        W4b1_416 *army = *(W4b1_416 **)g_5869f4;
        int r;
        if (n < *(int *)((char *)army + (152)))
            r = army->f416450(&slot, n);
        else
            r = army->f4163a0(&slot);
#ifdef __LP64__
        *lom_uref(&slot, 0x14) = 0;
        *lom_uref(&slot, 0x18) = 0;
        *lom_uref(&slot, 0x1c) = 0;
#else
        slot.x18 = 0;
        slot.x1c = 0;
        slot.x14 = 0;
#endif
        ScriptValue o;
        o.tag = 1;
        o.i = r;
        int k = vm->sp;
        if (k != 0) {
            k--;
            vm->sp = k;
            vm->stack[k] = o;
            return;
        }
        vm->error_code = 3;
    }
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
