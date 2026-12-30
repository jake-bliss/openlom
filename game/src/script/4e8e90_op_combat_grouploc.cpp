#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/game/script/ops_w4c5_b.h"
void __cdecl op_combat_grouploc(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    int grp, fx, i;
    float ff;
    EngUnit *u;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &grp, &fx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    if (!fetch_unit(g, &u))
        return;
    int cap = ((B4e7300 *)u)->army_layout_unit_groups();
    if (grp < 0 || cap < grp) {
        if (g->sp != 0) {
            do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (-1)); } else { (g)->throw_error(3); } } while (0);
            return;
        }
    } else {
        int base = grp * 5;
        int hi = map_entity_high_index;
        i = g_5ae998;
        for (; i <= hi; i++) {
            char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
            if (o != 0 && W4C5F(o, 8) == 0 && W4C5F(u, 144) == W4C5F(o, 144) && (~W4C5F(o, 96) & 0x100) != 0 &&
                ((B407d50 *)o)->f407d50() == 0 && ((E7Army *)o)->f420620() == 0 && base < base + 5) {
                int *p = g_584690 + grp * 5;
                for (int k = base; k < base + 5; k++, p++) {
                    if ((int)(signed char)o[(2360)] == *p) {
                        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (PF(o, int, 56))); } else { (g)->throw_error(3); } } while (0);
                        return;
                    }
                }
            }
        }
        if (g->sp != 0) {
            do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (-1)); } else { (g)->throw_error(3); } } while (0);
            return;
        }
    }
    g->throw_error(3);
}
