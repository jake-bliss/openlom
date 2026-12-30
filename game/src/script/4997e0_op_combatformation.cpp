#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_combatformation(GameScript *vm)
{
    struct { ScriptValue v3; int n; ScriptValue v1; ScriptValue v2; float fa, fb, fd; int arr[40]; } T;
    float *fc = (float *)&T.v1;
    T.v1 = ((W2c1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v1, &T.n, (int *)&T.fa, &T.fb)) {
        vm->throw_error(0xe);
        return;
    }
    for (int i = T.n - 1; i >= 0; i--) {
        T.v2 = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&T.v2, &T.arr[i * 2 + 1], (int *)&T.fb, &T.fa)) {
            vm->throw_error(0xe);
            return;
        }
        T.v3 = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&T.v3, &T.arr[i * 2], (int *)fc, &T.fd)) {
            vm->throw_error(0xe);
            return;
        }
    }
    int r = ((B498cb0_d2 *)g_5ae958)->formation_add(T.arr, T.n);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
