#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_findarmywithchampiontype(GameScript *vm)
{
    int t, pl;
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &t, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &pl, &fx, &ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    for (char *e = ((W4b2_4fbe60 *)map_entity_table)->f4fbe60(0, 0); e != 0;
         e = ((W4b2_4fbe60 *)map_entity_table)->f4fbe60(e, 0)) {
        if (*(int *)(e + (144)) == pl && ((W4b2_421940 *)e)->f421940(t)) {
            VM_PUSH_LOCALVAL(vm, 1, *(int *)(e + ( 80 )));
            return;
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, -1);
}
