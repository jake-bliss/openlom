#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void __fastcall net_mask_4b4ba0(G7Bb *b)
{
    unsigned m = 0;
    int i = 1;
    for (;;) {
        G7Nw2 *n = b->n;
        int hi;
        if (n == 0 || (hi = n->f100) < 1)
            hi = 1;
        if (i > hi)
            break;
        int c = n ? n->net_local_computer_id() : 1;
        if (i != c) {
            int *e = b->n ? b->n->net_computer_slot_by_id(i) : 0;
            if (e != 0 && e[1] != 0)
                m |= 1 << (char)i;
        }
        i++;
    }
    b->w4bcc = m;
}
