#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
void __cdecl op_getchampiontarget(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *un;
    int s10, s14, s18, s20, s1c;
    float fc;
    ScriptValue v;
    W4C2_POPV(g, v, v);
    if (!script_value_decode(&v, &s10, &s1c, &fc)) {
        g->raise_error(0xe);
        return;
    }
    W4C2_POPV(g, v, v);
    if (!script_value_decode(&v, &s14, &s1c, &fc)) {
        g->raise_error(0xe);
        return;
    }
    W4C2_POPV(g, v, v);
    if (script_value_decode(&v, &s18, &s1c, &fc)) {
        W4C2_POPV(g, v, v);
        if (!script_value_decode(&v, &s20, &s1c, &fc)) {
            g->raise_error(0xe);
            return;
        }
        if (fetch_unit(g, (EngUnit **)&un)) {
            char *u = (char *)un;
            int best = -1;
            s1c = -1;
            int hi = map_entity_high_index;
            int i = g_5ae998;
            if (i <= hi) {
                do {
                    char *e = (char *)((W4c2CF *)map_entity_table)->f4f6000(i);
                    if (e && *(int *)(e + (8)) == 0 && *(int *)(u + (144)) != *(int *)(e + (144)) &&
                        ((W4c2Sc *)(e + (384)))->f525e80() && !((W4c2Cu *)e)->f407d50() &&
                        ((W4c2Cu *)e)->f5071c0(*(int *)(e + (144)))) {
                        int d = ((W4c2Ch *)&g_5ae958)->f4a8960(*(int *)(u + (56)), *(int *)(e + (56)));
                        if (d < s20) {
                            s20 = d;
                            if (i != s18 && i != s14 && i != s10)
                                best = i;
                            else
                                s1c = i;
                        }
                    }
                    i++;
                } while (i <= hi);
            }
            if (best == -1 && s1c != -1)
                best = s1c;
            if (g->sp != 0)
                W4C2_PUSH_V(g, best);
            else
                g->throw_error(3);
        }
        return;
    } else {
        g->raise_error(0xe);
    }
}
