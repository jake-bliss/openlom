#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers_imports.h"
int G6Lst::lst_add_to_group(G6It *item, int idx)
{
    if (idx < 0 || idx >= 10)
        return 0;
    G6Bk *b = &bk[idx];
    G6Nd *t = b->head;
    if (t == 0) {
        G6Nd *n = new G6Nd;
        n->next = t;
        n->it = item;
        b->head = n;
        return 1;
    }
    while (t->next != 0)
        t = t->next;
    G6Nd *n = new G6Nd;
    n->next = 0;
    n->it = item;
    t->next = n;
    return 1;
}
