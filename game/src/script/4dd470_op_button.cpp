#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
void __cdecl op_button(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, a, b, r;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    int t = (*(int **)(imp_table + (8)))[(((lom_ix((vm_slot) * 2) * 4 - 0) / 8 * 16 + 0) / 4)];
    if (t == 2) {
        r = ((W4c5B492e10 *)imp_table)->graphic_new_button(LOM_SLOT(vm));
    } else if (t == 4) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &fx, &fc)) {
            g->throw_error(0xe);
            return;
        }
        r = ((W4c5B492ee0 *)imp_table)->graphic_new_button_with_icon(a, LOM_SLOT(vm));
    } else if (t == 5) {
        ScriptValue w = ((W2c2VM *)g)->pop_raise_inline();
        char *p = w.s;
        if (vmc_41da00(g) != 0) {
            p = 0;
        } else if ((char)w.tag != 8) {
            g->throw_error(0xe);
            p = 0;
        }
        if (p == 0)
            return;
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &b, &fx, &fc)) {
            g->throw_error(0xe);
            return;
        }
        r = ((W4c5B492fd0 *)imp_table)->f492fd0(b, p, LOM_SLOT(vm));
    } else {
        g->set_error_message(msg_bad_arguments);
        return;
    }
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r)); } else { (g)->throw_error(3); } } while (0);
}
#else
void __cdecl op_button(GameScript *vm)
{
    float fc;
    int fx, a, b, r;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, (int *)&vm, &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    int t = (*(int **)(imp_table + 4))[(int)vm * 2];
    if (t == 2) {
        r = ((W4c5B492e10 *)imp_table)->graphic_new_button((int)vm);
    } else if (t == 4) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &fx, &fc)) {
            g->throw_error(0xe);
            return;
        }
        r = ((W4c5B492ee0 *)imp_table)->graphic_new_button_with_icon(a, (int)vm);
    } else if (t == 5) {
        ScriptValue w = ((W2c2VM *)g)->pop_raise_inline();
        int p = w.i;
        if (vmc_41da00(g) != 0) {
            p = 0;
        } else if ((char)w.tag != 8) {
            g->throw_error(0xe);
            p = 0;
        }
        if (p == 0)
            return;
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (!script_value_decode(&v, &b, &fx, &fc)) {
            g->throw_error(0xe);
            return;
        }
        r = ((W4c5B492fd0 *)imp_table)->f492fd0(b, p, (int)vm);
    } else {
        g->set_error_message(msg_bad_arguments);
        return;
    }
    VM_PUSH_FIELDS(g, 1, r);
}
#endif
