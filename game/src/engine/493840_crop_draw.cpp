#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sc::crop_draw(G6Pl *src, int px, int py, int a4, int a5)
{
    G6Imp *s = imp_table.graphic_slot_at(id);
    if (s != 0) {
        int rc[4];
        if (crop_clipped_bounds(rc, px, py) != 0) {
            if (rc[0] < 0) rc[0] = 0;
            if (rc[1] < 0) rc[1] = 0;
            if (rc[2] <= rc[0])
                return 0;
            if (rc[3] <= rc[1])
                return 0;
            G6Pl loc;
            loc.surface_set_sub_rect(src, rc);
            return s->graphic_draw(&loc, px - rc[0], py - rc[1], a4, a5);
        }
    }
    return 0;
}
