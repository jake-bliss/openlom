#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/game/script/ops_w4c5_b.h"
#include "../../include/lom/lp64.h"
void __cdecl op_combat_enumgrouparmies(GameScript *vm)
{
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    unsigned t;
    if (vmc_41da00(g) == 0) {
        t = v.tag;
        if ((char)t != 6 || (t & 0x100)) {
            g->raise_error(0x12);
            t = 0;
        }
    } else {
        t = 0;
    }
    if ((char)t == 0)
        return;
    ScriptValue w;
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        w = s[n - 1];
    } else {
        g->raise_error(6);
        w.tag = 0;
        LOM_SVW(w, LOM_SVV(v));
    }
    int grp;
    struct { int fx; int pad[2]; } T;
    float scr;
    int *q;
    EngUnit *u;
    if (!script_value_decode(&w, &grp, &T.fx, &scr)) {
        g->raise_error(0xe);
        return;
    }
    if (!fetch_unit(g, &u))
        return;
    int cap = ((B4e7300 *)u)->army_layout_unit_groups();
    if (grp < 0 || grp > cap)
        return;
    int base = grp * 5;
    int hi = map_entity_high_index;
    int i = g_5ae998;
    for (; i <= hi; i++) {
        char *o = ((W4c5T4f6000 *)map_entity_table)->f4f6000(i);
        if (o != 0 && W4C5F(o, 8) == 0 && W4C5F(u, 144) == W4C5F(o, 144) && (~W4C5F(o, 96) & 0x100) != 0 &&
            ((B407d50 *)o)->f407d50() == 0 && ((E7Army *)o)->f420620() == 0 && base < base + 5) {
            q = (int *)(g_584690 + base);
            for (int k = base + 5 - base; k != 0; k--) {
                if ((int)(signed char)o[(2360)] == *q) {
                    VM_PUSH_LOCALVAL(g, 1, W4C5F(o, 80));
                    g->exec_value(t, LOM_SVV(v));
                }
                q = q + 1;
            }
        }
    }
}
