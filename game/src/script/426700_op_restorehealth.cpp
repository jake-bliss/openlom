#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
void __cdecl op_restorehealth(GameScript *vm)
{
    int id;
    {
        ScriptValue t = w4b1_pop(vm);
        if (!vm_conv_int(t, &id)) {
            vm->raise_error(0xe);
            return;
        }
    }
    ScriptValue v;
    W4B1_POPM(vm, v);
    int x, fx;
    float f;
    if (!script_value_decode(&v, &x, &fx, &f)) {
        w4b1_raise(vm, 0xe);
        return;
    }
    char *u;
    if (!fetch_unit(vm, (EngUnit **)&u))
        return;
    ((W4b1_426590 *)u)->army_restore_health(id, x);
    if (((W4b1_420560 *)u)->f420560() && (*(unsigned char *)(u + (96)) & 0x20)
        && *(int *)(u + (144)) == g_5a7d90[local_player_record_index].f0
        && LOM_UREALID(u) == ((W2Sel *)&g_5a7d90[local_player_record_index])->f52d160())
        g_vm_5a7b78->exec_checked(new_location_proc.tag, LOM_SVV(new_location_proc), 0);
}
