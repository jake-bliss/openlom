#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DS12 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    G1DNode *art_list_find_left_hand();
};
G1DNode *G1DS12::art_list_find_left_hand()
{
    for (G1DNode *n = ((G1DSelf *)this)->head; n; n = n->next) {
        if (n->f10 & 1)
            return n;
        if ((n->f10 & 4) == 4)
            return n;
    }
    return 0;
}
