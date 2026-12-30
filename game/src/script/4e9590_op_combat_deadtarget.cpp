#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
void __cdecl op_combat_deadtarget(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    int a, b, c, jx;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &jx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, &jx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    if (!g->pop_int(&c))
        return;
    int best = -1;
    int hi = map_entity_high_index;
    int i = g_5ae998;
    for (; i <= hi; i++) {
        char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
        if (o != 0 && W4C5F(o, 8) == 0 && (~W4C5F(o, 96) & 0x100) == 0 && W4C5F(o, 80) != c && W4C5F(o, 80) != b) {
            int *r = ((W4c5S527 *)(o + (384)))->f521e00();
            if (r[(114)] != 7) {
                if (((W4c5S525 *)(o + (384)))->f525e80() != 0) {
                    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (PF(o, int, 80))); } else { (g)->throw_error(3); } } while (0);
                    return;
                }
                best = ( lom_cld ( 8 , & W4C5F(o, 80 ) ));
            }
        }
    }
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (best)); } else { (g)->throw_error(3); } } while (0);
}
