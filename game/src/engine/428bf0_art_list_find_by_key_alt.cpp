#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct G1DS11 {
    char p[0x1c];
    char lom_gap_0[20]; G1DNode *head;
    G1DNode *art_list_find_by_key_alt(int key);
};
G1DNode *G1DS11::art_list_find_by_key_alt(int key)
{
    for (G1DNode *n = ((G1DSelf *)this)->head; n; n = n->next)
        if (key == n->fc)
            return n;
    return 0;
}
