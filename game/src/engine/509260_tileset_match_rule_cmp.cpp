#include "../../include/lom/unit.h"
struct G11Cm {
    int *k;
    int pad;
    int v;
};
int __cdecl tileset_match_rule_cmp(G11Cm *a, G11Cm *b)
{
    int d = a->v - b->v;
    if (d == 0)
        d = *a->k - *b->k;
    return d;
}
