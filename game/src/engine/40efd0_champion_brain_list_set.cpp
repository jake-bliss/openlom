extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
int G1CListC::champion_brain_list_set(G1CNodeC *src)
{
    int fresh = 0;
    G1CNodeC *n = champion_brain_list_find(src->f04);
    if (n == 0) {
        fresh = 1;
        n = champion_brain_alloc();
        if (n == 0)
            return -1;
    }
    G1CNodeC old(*n);
    *n = *src;
    if (fresh) {
        n->f4c = LOM_P2I(head);
        head = n;
    } else {
        n->f4c = old.f4c;
        n->f0c = old.f0c;
        n->f08 = old.f08;
    }
    return n->f04;
}
