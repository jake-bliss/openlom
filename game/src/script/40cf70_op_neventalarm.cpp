#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16.h"

#include "../../include/lom/game/script/ops_w4c1.h"
void __cdecl op_neventalarm(GameScript *vm)
{
    float scr;
    W4c1Ev ev;
    GameScript *g = vm;
    ev.n = 0;
    ScriptValue v;
    unsigned t;
    int id, b;
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &id, &b, &scr)) {
        g->raise_error(0xe);
        return;
    }
    do {
        VM_POP_INTO(g, v);
        t = v.tag & 0xff;
        if (t == 0)
            return;
        if (t != 5 || (v.tag & 0x100)) {
            if (ev.n >= 10) {
                g->set_error_message(g_555744);
                return;
            }
            int *p = &ev.args[((lom_cm(lom_offmap16_v, lom_offmap16_s, 16, 8 + lom_ix(ev.n) * 4) - 16) / 4)];
            switch (t) {
            case 1: *p = v.i; break;
            case 2: *p = v.i >> 8; break;
            case 4: *p = (int)v.f; break;
            default:
                g->set_error_message(g_555738);
                return;
            }
            ev.n++;
        }
    } while (!(t == 5 && !(v.tag & 0x100)));
    ev.tag = v.tag;
    ev.payload = v.i;
    unsigned r = ((W4c1C40c820 *)g_5aeea0)->event_alarm_list_insert(&ev, id, 0, 1, 0);
    if (g->sp == 0) {
        g->throw_error(3);
    } else {
        int n = g->sp - 1;
        g->sp = n;
        ScriptValue *s = g->stack;
        lom_cst(8, &(s[n].tag),  (1));
        lom_cst(8, &(s[n].u),  (r));
    }
}
