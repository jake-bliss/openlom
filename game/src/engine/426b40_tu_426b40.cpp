#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
int G1CArmyC::f426b40(char *rec)
{
    if ((PF(rec, unsigned, 0x18) & 0x8000) == 0)
        return 0;
    if ((PF(rec, unsigned, 0x18) & 0x100000) != 0)
        return 0;
    if (PF(rec, int, 4) < 0)
        return 0;
    Entity *p = g_state.lookup_army(PF(rec, int, 4), 0x2f);
    if (p != 0 && p->owner != this->owner)
        p = 0;
    int bad = 0;
    if (p != 0) {
        if (PF(p, int, 2184) < 0 || PF(p, int, 2208) != id || (PF(p, int, 96) & 0x8000) == 0)
            bad = 1;
        if (p != 0 && bad == 0)
            goto found;
    }
    {
        Entity *e = map_entity_table.f4fbed0(0);
        if (e != 0) {
            do {
                if (PF(e, int, 2208) == id && e->owner == this->owner && (PF(e, int, 96) & 0x8000) != 0)
                    break;
                e = map_entity_table.f4fbed0(LOM_PARG(e));
            } while (e != 0);
            if (e != 0) {
                PF(rec, int, 4) = lom_cld ( 8 , & ( e->id) ) ;
                p = e;
            }
        }
    }
found:
    if (p == 0) {
        PF(rec, int, 0xc) = 0;
        return 0;
    }
    if (PF(this, int, 168) != PF(p, int, 168))
        return 0;
    int c = PF(p, int, 2184);
    int n = 0;
    if (c < 0)
        return 0;
    int r = path_step_pool.path_pool_next_step(&c, 0);
    int v = g_state.map.neighbours[r + p->location * 8];
    while (r != 8 && c >= 0) {
        r = path_step_pool.path_pool_next_step(&c, 0);
        n++;
        v = g_state.map.neighbours[r + v * 8];
    }
    if (v != location)
        return 0;
    PF(rec, int, 0xc) = n;
    c = ( lom_cld ( 8 , & PF(p, int, 2184 ) ));
    path_step_pool.path_pool_next_step(&c, 0);
    while (n > 0) {
        n--;
        rec[0x24 + n] = (char)((path_step_pool.path_pool_next_step(&c, 0) - 4) & 7);
    }
    return 1;
}
