extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/pooled_records.h"
int G2dK3::f44ba50(G2dNode *src, int slot)
{
    for (G2dNode *n = g_5d2f50.free; n; n = n->next) {
        for (G2dNode *p = head[slot]; p; p = p->next)
            ;
    }
    G2dNode *nn = g_5d2f50.unit_modifier_pool_alloc_node();
    if (!nn)
        return 0;
    for (G2dNode *p = head[slot]; p; p = p->next)
        ;
    *nn = *src;
    nn->next = head[slot];
    head[slot] = nn;
    return 1;
}
