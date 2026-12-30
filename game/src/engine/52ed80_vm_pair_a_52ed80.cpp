#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
extern unsigned script_knockout_prisoner_proc;
extern int *script_knockout_prisoner_proc_value;
void __cdecl vm_pair_a()
{
    int id0 = ((G12Z5 *)&g_5a7d90[local_player_record_index])->f52d160();
    G12Un48 *a = ((G12Cb *)&g_5aa12c)->f485080(id0, 0x2f);
    if (a != 0 && ((G8Ent *)a)->army_is_prisoner() != 0) {
        G12Un48 *b = ((G12Cb *)&g_5aa12c)->f485080(*(int *)((char *)a + (2368)), 0x2f);
        if (b != 0 && ((G8Ent *)b)->army_has_prisoners() != 0) {
            GameScript *v;
            ScriptValue pv;
            int id = b->f28;
            v = (GameScript *)game_script_vm;
            pv.tag = 1;
            pv.i = id;
            if (v->sp != 0) {
                ScriptValue *st = v->stack;
                int n = v->sp - 1;
                v->sp = n;
                st[n] = pv;
            } else {
                v->error_code = 3;
                v->script_report_current_error();
                v->error_code = 0;
                v->error_aux = 0;
            }
            v = (GameScript *)game_script_vm;
            id = lom_cld(8, &(a->f28));
            pv.tag = 1;
            pv.i = id;
            if (v->sp != 0) {
                ScriptValue *st = v->stack;
                int n = v->sp - 1;
                v->sp = n;
                st[n] = pv;
            } else {
                v->error_code = 3;
                v->script_report_current_error();
                v->error_code = 0;
                v->error_aux = 0;
            }
            ((G12Vm *)game_script_vm)->f4d05e0(script_knockout_prisoner_proc, script_knockout_prisoner_proc_value);
        }
    }
}
