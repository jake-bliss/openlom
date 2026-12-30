#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Lst::f4c5530()
{
    G9Tm *tm = (G9Tm *)&region_map;
    tm->region_map_clear_all_tallies();
    int i = first;
    if (i <= last) {
        do {
            G8Ent *e = data[i];
            if (e != 0) {
                switch (*(int *)((char *)e + (8))) {
                case 0: {
                    G9Sc *sc = tm->region_map_get_region(tm->region_map_id_at_cell(*(int *)((char *)e + (56))));
                    if (sc != 0)
                        sc->map_region_add_army_strength((char *)e);
                    break;
                }
                case 2:
                    if (*(int *)((char *)e + (176)) == 0xd) {
                        G9Sc *sc = tm->region_map_get_region(tm->region_map_id_at_cell(*(int *)((char *)e + (56))));
                        if (sc != 0)
                            sc->f4c5490(e->v15());
                    }
                    break;
                case 3: {
                    G9Sc *sc = tm->region_map_get_region(tm->region_map_id_at_cell(*(int *)((char *)e + (56))));
                    if (sc != 0) {
                        int n = 4;
                        do {
                            sc->f4c5490(e->v15());
                            n--;
                        } while (n != 0);
                    }
                    break;
                }
                }
            }
            i++;
        } while (i <= last);
    }
}
