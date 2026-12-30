#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
void __cdecl op_combat_playerdeadtarget(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    int a, b, c, d, jx, best, bestd;
    float ff;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &a, &jx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    if (!g->pop_int(&b))
        return;
    if (!g->pop_int(&c))
        return;
    if (!g->pop_int(&d))
        return;
    best = -1;
    bestd = 99;
    int hi = map_entity_high_index;
    int i = g_5ae998;
    for (; i <= hi; i++) {
        char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
        if (o != 0 && W4C5F(o, 8) == 0 && W4C5F(o, 144) == a && (~W4C5F(o, 96) & 0x100) == 0 && W4C5F(o, 80) != d &&
            W4C5F(o, 80) != c) {
            int r = ((W4c5B4e91a0 *)o)->f4e91a0();
            if (r == 0) {
                do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (PF(o, int, 80))); } else { (g)->throw_error(3); } } while (0);
                return;
            }
            if (best == -1) {
                best = ( lom_cld ( 8 , & W4C5F(o, 80 ) ));
                bestd = r;
            } else {
                r = ((W4c5B4e91a0 *)o)->f4e91a0();
                if (r < bestd) {
                    best = ( lom_cld ( 8 , & W4C5F(o, 80 ) ));
                    bestd = r;
                }
            }
        }
    }
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (best)); } else { (g)->throw_error(3); } } while (0);
}
