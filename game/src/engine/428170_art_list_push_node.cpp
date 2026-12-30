#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/game/items/artifacts.h"
void G1DSelf::art_list_push_node(G1DNode *n)
{
    f24 |= 8;
    f48 = -1;
    n->next = head;
    head = n;
}
