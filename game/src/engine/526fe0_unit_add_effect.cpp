#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_add_effect(G12Eff *e)
{
    f48 = -1;
    flags |= 8;
    G12Un *u = unit_get_figure_group();
    if (u == 0 || g_rec_5a8078[local_player_record_index].state == 3) {
        if (e->unit_effect_merge(eff) == 0) {
            G12Eff *c = g_5d2f50.unit_modifier_pool_alloc_node();
            if (c == 0)
                return 0;
            *c = *e;
            c->next = eff;
            eff = c;
        }
    } else {
        for (int i = 0; i < u->count; i++) {
            if (e->unit_effect_merge(u->lists[i]) == 0) {
                G12Eff *c = g_5d2f50.unit_modifier_pool_alloc_node();
                if (c == 0)
                    return 0;
                *c = *e;
                c->next = u->lists[i];
                u->lists[i] = c;
            }
        }
    }
    return 1;
}
