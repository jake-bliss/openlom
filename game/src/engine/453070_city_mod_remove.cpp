#include "../../include/lom/unit.h"
#include "../../include/lom/game/city/city_records.h"
int __cdecl city_mod_remove(G2dCity *c, int id)
{
    int n = 0;
    if (c == 0)
        return 0;
    G2dMod *prev = 0;
    G2dMod *cur = c->f348;
    while (cur != 0) {
        if (cur->d[7] == id) {
            G2dMod *nx = cur->next;
            if (prev == 0)
                c->f348 = nx;
            else
                prev->next = nx;
            cur->next = 0;
            cur->next = city_mod_pool.head;
            n++;
            city_mod_pool.head = cur;
            if (prev == 0)
                cur = c->f348;
            else
                cur = prev->next;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return n;
}
