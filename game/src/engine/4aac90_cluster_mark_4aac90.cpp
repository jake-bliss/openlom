#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/map_engine_clusters.h"
void G7Mc::f4aac90()
{
    int i = 0;
    int c1 = 0;
    int c2 = 0;
    int sx1 = 0, sy1 = 0, sx2 = 0, sy2 = 0;
    if (0 < n) {
        G7Ent8 *e = ents;
        do {
            if ((e->fl & 0x400) != 0) {
                sx1 += i % g_5ae9c4;
                sy1 += i / g_5ae9c4;
                c1++;
            }
            if ((e->fl & 0x800) != 0) {
                sx2 += i % g_5ae9c4;
                sy2 += i / g_5ae9c4;
                c2++;
            }
            i++;
            e++;
        } while (i < n);
    }
    int a = -1;
    int b = -1;
    if (0 < c1)
        a = ((G7Zz *)&g_state.map)->f4a51c0(sx1 / c1, sy1 / c1);
    if (0 < c2)
        b = ((G7Zz *)&g_state.map)->f4a51c0(sx2 / c2, sy2 / c2);
    if (a != b || a != -1) {
        if (a == b)
            b++;
        if (a != -1) {
            int pi;
            if (combat_attacker_player == 0xf) {
                pi = 8;
            } else {
                char *p;
                if (combat_attacker_player < 0 || combat_attacker_player >= 16)
                    p = 0;
                else
                    p = (char *)&g_state.players[combat_attacker_player];
                pi = p == 0 ? 8 : ((G7Pp2 *)p)->f15b0;
            }
            G7Ob *o = new G7Ob;
            o->f4f5960();
            lom_cst(8, &(o->loc1c),  (a));
            o->f4f5a90(g_55cb30[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622576 + lom_ix(pi) * 4) - 5625428) / 4)]);
            o->f4f5b30(0);
            o->f4f5b90(0);
            lom_cst(8, &(o->f4),  (10));
            o->v7();
            tbl.insert((Entity *)o);
        }
    }
    if (b != -1) {
        int pi;
        if (combat_defender_player == 0xf) {
            pi = 8;
        } else {
            char *p;
            if (combat_defender_player < 0 || combat_defender_player >= 16)
                p = 0;
            else
                p = (char *)&g_state.players[combat_defender_player];
            pi = p == 0 ? 8 : ((G7Pp2 *)p)->f15b0;
        }
        G7Ob *o = new G7Ob;
        o->f4f5960();
        lom_cst(8, &(o->loc1c),  (b));
        o->f4f5a90(g_55cb30[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622576 + lom_ix(pi) * 4) - 5625428) / 4)]);
        o->f4f5b30(0);
        o->f4f5b90(0);
        lom_cst(8, &(o->f4),  (10));
        o->v7();
        tbl.insert((Entity *)o);
    }
    tbl.build_sorted_b();
}
