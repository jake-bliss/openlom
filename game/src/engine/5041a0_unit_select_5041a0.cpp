#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
void E4Cu::f5041a0(int a, int b)
{
    int id;
    E4Ent *cur, *e;
    E4Ent *s;
    int *kp = (int *)((char *)this + sel * 0x400 + (146212));
    if (*kp == 3) {
        id = mp.f4a8470(a, b, 0);
        if (id < 0)
            id = mp.f4a6e60(a, b);
    } else {
        id = mp.f4a6e60(a, b);
    }
    cur = tb.f4f6000(id);
    s = gs.f482ac0(id, 7);
    if (s != 0)
        ui.f473870(s->f44);
    else
        ui.f473870(id);
    e = tb.f4f6000(prev);
    prev = id;
    if (e != 0) {
        if (e->f38 >= 0) {
            lom_cst(8, &(e->f38),  (-1));
            e->fl |= 2;
        }
        if (e->kind == 7)
            map_entity_table.f5040d0(e);
        if (e->kind == 0)
            map_entity_table.f504140(e);
    }
    if (cur != 0) {
        if (*(int *)((char *)this + sel * 0x400 + (146212)) == 3) {
            if (cur->kind == 0) {
                if (cur->f407d50() != 0 && ((E4Rz *)&g_584ae8)->f502bd0() == 0)
                    return;
            } else if (cur->kind == 7)
                return;
        }
        id = ((E4Ck *)((char *)this + sel * 0x400 + (145468)))->f52d710(id);
        if (cur->f38 != id) {
            lom_cst(8, &(cur->f38),  (id));
            cur->fl |= 2;
        }
        if (cur->kind == 7)
            map_entity_table.f5040d0(cur);
        if (cur->kind == 0)
            map_entity_table.f504140(cur);
    }
}
