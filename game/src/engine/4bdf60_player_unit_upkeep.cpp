#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char map_entity_table[];
int G8Tn::player_unit_upkeep(int k)
{
    int sum = 0;
    int buf[5];
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbed0(0); e != 0; e = t->f4fbed0(e)) {
        if (e->v15() == G2C(int, 5872) && e->army_is_prisoner() == 0) {
            int cnt = *(int *)((char *)e + (152));
            int i = 0;
            if (0 < cnt) {
                char *p = (char *)e + (384);
                do {
                    if (((G8Un *)p)->unit_is_leader() == 0 && ((G8Un *)p)->f522350(*(int *)((char *)e + (80)), i, (int *)buf) != 0)
                        sum += buf[k];
                    i++;
                    p += (120);
                } while (i < *(int *)((char *)e + (152)));
            }
        }
    }
    return sum >> 8;
}
