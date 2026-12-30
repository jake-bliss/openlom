#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
void G8Tn::f4bde30()
{
    int tmp[5];
    if ((G2C(unsigned, 5920) & 0x40) == 0)
        return;
    G2C(unsigned, 5920) &= 0xffffffbf;
    int *d = (int *)((char *)this + (3412));
    int n = 5;
    do {
        *d = d[-5];
        d++;
        n--;
    } while (n != 0);
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbf80(G2C(int, 5872), 0); e != 0; e = t->f4fbf80(G2C(int, 5872), e)) {
        if (e->v16(tmp) != 0) {
            int *s = tmp;
            int *q = (int *)((char *)this + (3412));
            int k = 5;
            do {
                *q++ += *s++;
                k--;
            } while (k != 0);
        }
    }
}
