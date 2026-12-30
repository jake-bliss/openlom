#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct T451820 : EntityTable {
    int entity_list_next_city_of_player(int link, int start);
};
int T451820::entity_list_next_city_of_player(int link, int start)
{
    int r = -1;
    if (slots == 0)
        return r;
    int s = start + 1;
    if (s > max_used)
        s = 0;
    int i;
    for (i = s; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0 && e->class_id == 3 && LOM_LINKIDX(e->get_link()) == link) {
            r = i;
            break;
        }
    }
    if (r == -1) {
        for (i = 0; i <= s; i++) {
            Entity *e = slots[i];
            if (e != 0 && e->class_id == 3 && LOM_LINKIDX(e->get_link()) == link) {
                r = i;
                break;
            }
        }
        return r;
    }
    return r;
}
