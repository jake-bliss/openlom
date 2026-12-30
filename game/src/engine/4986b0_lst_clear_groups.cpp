#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Lst::lst_clear_groups()
{
    for (int i = 0; i < 10; i++) {
        G6Nd *n = bk[i].head;
        while (n != 0) {
            G6Nd *nx = n->next;
            lom_delete(n);
            n = nx;
        }
        bk[i].head = 0;
        bk[i].a4 = -1;
        bk[i].a5 = -1;
        bk[i].a8 = -1;
        bk[i].ac = -1;
    }
}
