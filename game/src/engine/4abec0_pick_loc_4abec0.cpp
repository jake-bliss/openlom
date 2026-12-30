#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Map::f4abec0(int pl, int tgt, unsigned fl)
{
    int cnt = 0;
    int best = 99999;
    int pick = -1;
    int i = 0;
    if (0 < loc_count) {
        do {
            int ok;
            if (locs[i].head != 0) ok = 0;
            else if (fl & 0x100000) ok = 1;
            else {
                int t = fl & 0x40000;
                if (t && (fl & 0x80000)) ok = 1;
                else if (t) {
                    if (region_map.ready == 0)
                        region_map.region_map_label_connectivity();
                    if (i >= 0 && tgt >= 0 && i < region_map.n && tgt < region_map.n)
                        ok = region_map.eqb(i, tgt);
                    else
                        ok = 0;
                } else if (fl & 0x80000)
                    ok = ((G7Tb *)&region_map)->map_same_region(i, tgt);
                else
                    ok = 0;
            }
            if (ok != 0) {
                int sc = 0;
                int p = 0;
                char *pp = g_state.players[0].b;
                int o = 0;
                do {
                    char *P;
                    if (o < 0 || o >= 0x1d840)
                        P = 0;
                    else
                        P = pp;
                    unsigned f = *(unsigned *)(P + (5920));
                    if ((f & 2) == 0 && (f & 1) != 0) {
                        int w = (p == pl) + 1;
                        if ((*(unsigned char *)&locs[i].flags & (1 << p)) != 0) {
                            sc += w * 0x100;
                            if (sc > best)
                                break;
                            if (map_loc_in_player_sight(i, p) != 0)
                                sc += w;
                        }
                    }
                    o += 0x1d84;
                    p++;
                    pp += LOM_PLSTRIDE;
                } while (o < 0x1d840);
                if (sc < best) {
                    cnt = 1;
                    pick = i;
                    best = sc;
                } else if (sc == best) {
                    if ((int)f53a110() % cnt == 0)
                        pick = i;
                    cnt++;
                }
            }
            i++;
        } while (i < loc_count);
    }
    return pick;
}
