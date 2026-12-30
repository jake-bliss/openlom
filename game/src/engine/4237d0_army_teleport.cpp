#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/types/army_unit.h"

extern int local_player_record_index;
void G1CArmyC::army_teleport(int loc)
{
    if (loc < 0)
        return;
    if ((flags & 0x1c00000) != 0) {
        Entity *a = g_state.find(id, 2);
        Entity *b = g_state.find(id, 3);
        Entity *c = g_state.find(id, 1);
        int saved;
        if (owner == g_5a7d90[local_player_record_index].f0 && (flags & 0x20) != 0)
            saved = lom_cld(8, &(id));
        else
            saved = -1;
        int nb = f413180(g_state.map.neighbours[((army().facing() - 4) & 7) + loc * 8]);
        int r;
        unsigned fl;
        if (a != 0) {
            lom_cst(8, &(a->owner),  (0));
            fl = flags & 0xff7fffff;
            lom_cst(8, &(flags),  (fl));
            r = ((G1CMapX &)g_state.map).f4a7d50(this, nb);
        } else if (b != 0) {
            b->city_army = 0;
            fl = flags & 0xffbfffff;
            lom_cst(8, &(flags),  (fl));
            r = ((G1CMapX &)g_state.map).f4a7d50(this, nb);
        } else if (c != 0) {
            lom_cst(8, &(PF(c, int, 176)),  (0));
            fl = flags & 0xfeffffff;
            lom_cst(8, &(flags),  (fl));
            r = ((G1CMapX &)g_state.map).f4a7d50(this, nb);
        } else {
            r = loc;
        }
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
    }
    Entity *o = g_state.map.locs[loc].head;
    if (o == 0) {
        g_state.map.move_entity(this, location, loc);
        if (unit_count > 1) {
            int last = g_state.map.table.max_used;
            for (int i = g_state.map.table.first_dynamic; i <= last; i++) {
                Entity *x = g_state.map.table.get(i);
                if (i != id && x != 0 && x->class_id == 7 && PF(x, int, 136) == id) {
                    g_state.map.move_entity(x, x->location, loc);
                    x->vslot11();
                }
            }
        }
    } else {
        int hit = 0;
        Entity *l1 = o->get_link();
        Entity *l2 = get_link();
        if (l1 == l2) {
            int cls = o->class_id;
            if (cls == 1) {
                if (PF(o, int, 168) < 0 || g_state.lookup_army(o->id, 0x2f) != 0)
                    hit = 0;
                else
                    hit = 1;
            } else if (cls > 1 && cls < 4) {
                hit = g_state.lookup_army(o->id, 0x2f) == 0;
            }
        }
        if (hit != 0) {
            f4225a0(o, 1);
            return;
        }
        int nl = ((G1CMapX &)g_state.map).f4a6f60(loc, 0x40000);
        g_state.map.move_entity(this, location, nl);
        vslot11();
        if (unit_count > 1) {
            int last = g_state.map.table.max_used;
            for (int i = g_state.map.table.first_dynamic; i <= last; i++) {
                Entity *x = g_state.map.table.get(i);
                if (i != id && x != 0 && x->class_id == 7 && PF(x, int, 136) == id) {
                    lom_cst(8, &(x->location),  (nl));
                    x->vslot11();
                }
            }
        }
    }
}
