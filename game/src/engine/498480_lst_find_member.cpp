#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Lst::lst_find_member(G6It *key, int *pb, int *pp, char *p5, char *p4)
{
    for (int i = 0; i < 10; i++) {
        int j = 0;
        for (G6Nd *n = bk[i].head; n != 0; n = n->next) {
            if (n->it == key) {
                *pb = i;
                *pp = j;
                *p5 = bk[i].a5;
                *p4 = bk[i].a4;
                return;
            }
            j++;
        }
    }
    *pb = -1;
    *pp = -1;
}
