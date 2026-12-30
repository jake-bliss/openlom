#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/types/army_unit.h"

extern int local_player_record_index;
int G1CArmyC::army_exit_site()
{
    Entity *a = g_state.find(id, 2);
    Entity *b = g_state.find(id, 3);
    Entity *c = g_state.find(id, 1);
    int saved;
    if (owner == g_5a7d90[local_player_record_index].f0 && (flags & 0x20) != 0)
        saved = lom_cld(8, &(id));
    else
        saved = -1;
    int loc = f413180(g_state.map.neighbours[((army().facing() - 4) & 7) + location * 8]);
    unsigned fl;
    if (a != 0) {
        lom_cst(8, &(a->owner),  (0));
        fl = flags & 0xff7fffff;
    } else if (b != 0) {
        b->city_army = 0;
        fl = flags & 0xffbfffff;
    } else {
        if (c == 0)
            return 0;
        lom_cst(8, &(PF(c, int, 176)),  (0));
        fl = flags & 0xfeffffff;
    }
    lom_cst(8, &(flags),  (fl));
    int r = ((G1CMapX &)g_state.map).f4a7d50(this, loc);
    if (PF(this, int, 2376) != -1) {
        Entity *p = g_state.lookup_army(PF(this, int, 2376), 0x2f);
        if (p != 0)
            lom_cst(8, &(PF(p, int, 2368)),  (r));
    }
    vslot11();
    if (saved >= 0) {
        int x;
        if (unit_count < 1)
            x = -1;
        else
            x = lom_cld(8, &(id));
        ((G1CRecB &)g_5a7d90[local_player_record_index]).f52bb10(saved, x);
    }
    return 1;
}
