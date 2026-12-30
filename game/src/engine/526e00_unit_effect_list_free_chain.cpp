#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
void G12L::unit_effect_list_free_chain(G12Nd *n)
{
    if (n != 0) {
        for (G12Nd *a = head; a != 0; a = a->next) {
            G12Nd *b = n;
            do {
                b = b->next;
            } while (b != 0);
        }
        G12Nd *last = n;
        while (last->next != 0)
            last = last->next;
        last->next = head;
        head = n;
    }
}
