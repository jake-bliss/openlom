#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
int G8Tn::player_count_units()
{
    int n = 0;
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbed0(0); e != 0; e = t->f4fbed0(e)) {
        if (e->v15() == G2C(int, 5872))
            n += *(int *)((char *)e + (152));
    }
    return n;
}
