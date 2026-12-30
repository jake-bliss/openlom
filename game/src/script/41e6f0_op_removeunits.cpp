#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
void __cdecl op_removeunits(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int n;
    if (!vmc_dec_int(&v, &n)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int b;
        int cur = *(volatile int *)&g_5a7d90[local_player_record_index].f0;
        if (W4A4_I(u, 144) == cur && (u->flags & 0x20) != 0)
            b = 1;
        else
            b = 0;
        ((W4a4B41e170 *)u)->f41e170(n);
        if (b)
            { W4a4B4d09a0 *t = (W4a4B4d09a0 *)g_vm_5a7b78; ScriptValue sv = army_changed_proc; t->f4d09a0(sv, 0); }
    }
}
