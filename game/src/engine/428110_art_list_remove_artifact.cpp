#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
int G1DSelf::art_list_remove_artifact(int key)
{
    f24 |= 8;
    f48 = -1;
    G1DNode *prev = 0;
    for (G1DNode *n = head; n != 0; n = n->next) {
        if (n->fc == key) {
            if (prev == 0)
                head = n->next;
            else
                prev->next = n->next;
            n->next = (G1DNode *)g_578818;
            g_578818 = (G1CNodeT *)n;
            return 1;
        }
        prev = n;
    }
    return 0;
}
