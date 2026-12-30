#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_isplayerstealingmyresource(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a;
    float fc, f10;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&fc, &f10)) {
        g->error_code = 0xe;
        goto report;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &fc)) {
        g->error_code = 0xe;
        goto report;
    }
    {
        char *rec = ((vm_slot) >= 0 && (vm_slot) < 16) ? player_table + ((lom_ix((vm_slot) * 7556) - 0) / 7556 * 8384 + 0) : 0;
        int r = 0;
        if (rec != 0)
            r = ((B508190 *)rec)->f508190(a) != 0 ? -1 : 0;
        if (g->sp != 0) {
            int n = g->sp - 1;
            g->sp = n;
            lom_cst(8, &(g->stack[n].tag),  (1));
            lom_cst(8, &(g->stack[n].i),  (r));
            return;
        }
        g->error_code = 3;
    }
report:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
