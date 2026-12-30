#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getartifactwithcastablespell(GameScript *vm)
{
    ScriptValue v;
    W4B1_POPR(vm, v);
    int x, fx;
    float f;
    if (!script_value_decode(&v, &x, &fx, &f)) {
        vm->error_code = 0xe;
        goto rep;
    }
    {
        EngUnit *u;
        int idx;
        if (!fetch_unit2(vm, &u, &idx))
            return;
        for (char *p = *(char **)((char *)u + ((lom_ix(idx * 0x4c) - 0) / 76 * 120 + 0) + (432)); p != 0; p = *(char **)(p + (24))) {
            if (f427b80(*(int *)p)[(4)] == x
                && ((W4b1_42c500 *)p)->art_unit_can_use_spell(LOM_UREALID(u), idx, 1)) {
                W4B1_PUSH_RET(vm, *(int *)(p + 0xc), full);
            }
        }
        W4B1_PUSH_RET(vm, -1, full);
    }
full:
    vm->error_code = 3;
rep:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
