#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_attackorder(GameScript *vm)
{
    int tid, id;
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &tid, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &id, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    char *a = ((B482ac0 *)g_5aa12c)->f482ac0(id, 0);
    if (a == 0)
        return;
    char *t = ((B482ac0 *)g_5aa12c)->f482ac0(tid, 0);
    if (t == 0)
        return;
    if (((W4b2_47c9e0 *)g_5aa12c)->f47c9e0(*(int *)(a + (144))) != 0 &&
        *(int *)(g_slotbytes + local_player_record_index * 0x400) == 3) {
        switch (*(int *)(a + (200))) {
        case 0x11:
        case 0x30:
        case 0x32:
            return;
        }
    }
    ((W4b2_404f90 *)g_5aa12c)->f404f90(a, t);
}
