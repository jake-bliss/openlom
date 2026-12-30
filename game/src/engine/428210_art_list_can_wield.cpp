#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DSelf::art_list_can_wield(int *p)
{
    if (PF(h427b80(*p), unsigned char, 32) & 0x10)
        return 1;
    unsigned f = PF(h427b80(*p), unsigned, 32) & 0x1f;
    unsigned m = 0;
    for (G1DNode *n = head; n; n = n->next)
        m |= n->f10 & 3;
    if (m == 3)
        return 0;
    if ((f & 4) && m)
        return 0;
    if (f & 8)
        return 1;
    return (m & f) == 0;
}
