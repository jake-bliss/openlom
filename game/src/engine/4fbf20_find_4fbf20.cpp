#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G10Cq { int region_map_id_at_cell(int) __asm__("__ZN4G9Tm21region_map_id_at_cellEi"); int region_map_get_region(int) __asm__("__ZN4G9Tm21region_map_get_regionEi"); };
struct __attribute__((aligned(8))) G10Ey {
    char p[0x1c];
    char lom_gap_0[28]; int k1c;
};
struct G10Fm {
    G10Ey *f4fbe60(G10Ey *after, int key) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
    G10Ey *find_4fbf20(int target, G10Ey *cur);
};
G10Ey *G10Fm::find_4fbf20(int target, G10Ey *cur)
{
    G10Ey *e = f4fbe60(cur, 3);
    while (e != 0) {
        if (((G10Cq &)region_map).region_map_get_region(((G10Cq &)region_map).region_map_id_at_cell(e->k1c)) == target)
            return e;
        e = f4fbe60(e, 3);
    }
    return 0;
}
