#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
void __cdecl op_font(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, b, c, d, r;
    volatile int room[3];
    room[0] = 0;
    GameScript *g = vm;
    r = -1;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if ((char)v.tag != 0) {
        if (script_value_decode(&v, &d, (int *)&fc, (float *)&fx)) {
            r = ((W4c5B493110 *)imp_table)->graphic_new_font_from_page(d, c, b, LOM_SLOT(vm));
        } else if ((~-(unsigned)((char)v.tag != 8) & v.u) == 0) {
            g->set_error_message(msg_invalid_parameters);
        } else {
            r = ((W4c5B493200 *)imp_table)->graphic_new_font(v.s, c, b, LOM_SLOT(vm));
        }
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r)); } else { (g)->throw_error(3); } } while (0);
    }
}
#else
void __cdecl op_font(GameScript *vm)
{
    float fc;
    int fx, b, c, d, r;
    volatile int room[3];
    room[0] = 0;
    GameScript *g = vm;
    r = -1;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, (int *)&vm, &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if ((char)v.tag != 0) {
        if (script_value_decode(&v, &d, (int *)&fc, (float *)&fx)) {
            r = ((W4c5B493110 *)imp_table)->graphic_new_font_from_page(d, c, b, (int)vm);
        } else if ((~-(unsigned)((char)v.tag != 8) & v.u) == 0) {
            g->set_error_message(msg_invalid_parameters);
        } else {
            r = ((W4c5B493200 *)imp_table)->graphic_new_font(v.i, c, b, (int)vm);
        }
        VM_PUSH_FIELDS(g, 1, r);
    }
}
#endif
