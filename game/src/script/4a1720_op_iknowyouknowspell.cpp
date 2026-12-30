#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
void __cdecl op_iknowyouknowspell(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int a, b;
    int f1;
    float f2;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &f1, &f2)) {
        g->throw_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, &f1, &f2)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f1, &f2)) {
        g->raise_error(0xe);
        return;
    }
    char *rec = ((vm_slot) >= 0 && (vm_slot) < 16) ? player_table + ((lom_ix((vm_slot) * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(g_55c958);
        return;
    }
    char *r2 = (b >= 0 && b < 16) ? rec + (3440) + ((lom_ix(b * 136) - 0) / 136 * 152 + 0) : 0;
    if (r2 == 0) {
        g->set_error_message(g_55c948);
        return;
    }
    int r = ((B4beef0 *)(r2 + (128)))->f4beef0(a);
    VM_PUSH_LOCALVAL(g, 1, r != 0 ? -1 : 0);
}
