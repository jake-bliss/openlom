#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
int G8Tn::player_net_income(int k)
{
    int sum = 0;
    int buf[5];
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbf80(G2C(int, 5872), 0); e != 0; e = t->f4fbf80(G2C(int, 5872), e)) {
        if (e->v16(buf) != 0)
            sum += buf[k];
    }
    sum = sum - (player_unit_upkeep(k) << 8);
    if (sum < 0)
        sum = 0;
    return sum >> 8;
}
