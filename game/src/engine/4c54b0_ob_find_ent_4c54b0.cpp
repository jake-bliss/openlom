#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
struct __attribute__((aligned(8))) Cv4c54b0 {
    char p00[0x68];
    char lom_gap_0[72]; int f68;
};
G8Ent *G9Ob::f4c54b0(int v, G8Ent *prev)
{LOM_UNSHIFTED("src/eng/4c54b0_ob_find_ent_4c54b0.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:Cv4c54b0@src/eng/4c54b0_ob_find_ent_4c54b0.cpp");
    G8Tab *t = (G8Tab *)(map_get() + (40));
    G8Ent *e = t->f4fbe60(prev, 3);
    while (e != 0) {
        if (((Cv4c54b0 *)e)->f68 == v) {
            int x = ((Entity *)e)->location;
            if (region_map_get()->region_map_id_at_cell(x) == (unsigned)i14)
                return e;
        }
        t = (G8Tab *)(map_get() + (40));
        e = t->f4fbe60(e, 3);
    }
    return 0;
}
