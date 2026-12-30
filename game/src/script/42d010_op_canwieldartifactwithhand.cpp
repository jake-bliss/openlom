#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
#define W4C1_PUSH_OR_ERR(g, val) \
    do { \
        if ((g)->sp != 0) { \
            int _n = (g)->sp - 1; \
            (g)->sp = _n; \
            ScriptValue *_s = (g)->stack; \
            _s[_n].tag = 1; \
            _s[_n].i = (val); \
            return; \
        } \
    } while (0)
void __cdecl op_canwieldartifactwithhand(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int mask, fa, fb, x, y, hand;
    EngUnit *u;
    int idx;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    float ff, fg;
    if (!script_value_decode(&v, &mask, &fa, &ff)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fb, &fg)) {
        g->raise_error(0xe);
        return;
    }
    if (fetch_unit2(g, &u, &idx)) {
        int *a = ((W4c1C429560 *)u)->army_find_artifact_in_units(LOM_SLOT(vm), &x);
        if (a == 0) {
            a = ((W4c1C4298a0 *)g_5aa12c)->f4298a0(LOM_SLOT(vm), &y, &x);
            if (a == 0) {
                g->set_error_message(g_555de4);
                do { if ((g)->sp != 0) { int _n = (g)->sp - 1; (g)->sp = _n; ScriptValue *_s = (g)->stack; lom_cst(8, &(_s[_n].tag),  (1)); lom_cst(8, &(_s[_n].i),  ((0))); return; } } while (0);
                g->raise_error(3);
                return;
            }
        }
        int *t = f427b80(*a);
        if (t == 0) {
            do { if ((g)->sp != 0) { int _n = (g)->sp - 1; (g)->sp = _n; ScriptValue *_s = (g)->stack; lom_cst(8, &(_s[_n].tag),  (1)); lom_cst(8, &(_s[_n].i),  ((0))); return; } } while (0);
        } else if ((mask & t[(8)]) == 0) {
            do { if ((g)->sp != 0) { int _n = (g)->sp - 1; (g)->sp = _n; ScriptValue *_s = (g)->stack; lom_cst(8, &(_s[_n].tag),  (1)); lom_cst(8, &(_s[_n].i),  ((0))); return; } } while (0);
        } else {
            int r = ((W4c1C42c460 *)a)->art_unit_can_wield(LOM_UREALID(u), idx);
            do { if ((g)->sp != 0) { int _n = (g)->sp - 1; (g)->sp = _n; ScriptValue *_s = (g)->stack; lom_cst(8, &(_s[_n].tag),  (1)); lom_cst(8, &(_s[_n].i),  ((-(int)(r != 0)))); return; } } while (0);
        }
        g->throw_error(3);
    }
}
