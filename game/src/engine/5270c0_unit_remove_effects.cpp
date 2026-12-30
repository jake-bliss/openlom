#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_remove_effects(unsigned fl, int id)
{
    fl |= 8;
    f48 = -1;
    int n = 0;
    G12Eff *cur = eff;
    G12Eff *prev = 0;
    while (cur != 0) {
        if (fl == 0xffffffff || ((id < 0 || id == cur->f0c) && (cur->f10 & fl) != 0)) {
            if (prev == 0)
                eff = cur->next;
            else
                prev->next = cur->next;
            cur->next = 0;
            g_5d2f50.unit_effect_list_free_node((G12Nd *)cur);
            n++;
            if (prev == 0)
                cur = eff;
            else
                cur = prev->next;
        } else {
            G12Eff *nx = cur->next;
            prev = cur;
            cur = nx;
        }
    }
    G12Un *u = unit_get_figure_group();
    if (u != 0) {
        for (int i = 0; i < u->count; i++) {
            G12Eff *c = u->lists[i];
            G12Eff *p = 0;
            while (c != 0) {
                if (fl == 0xffffffff || ((id < 0 || id == c->f0c) && (c->f10 & fl) != 0)) {
                    if (p == 0)
                        u->lists[i] = c->next;
                    else
                        p->next = c->next;
                    c->next = 0;
                    g_5d2f50.unit_effect_list_free_node((G12Nd *)c);
                    n++;
                    if (p == 0)
                        c = u->lists[i];
                    else
                        c = p->next;
                } else {
                    G12Eff *nx = c->next;
                    p = c;
                    c = nx;
                }
            }
        }
    }
    return n;
}
