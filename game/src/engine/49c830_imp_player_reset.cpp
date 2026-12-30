#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Sw::imp_player_reset()
{
    sk.src = 0;
    lom_cst(8, &(a4),  (0));
    lom_cst(8, &(a8),  (0));
    lom_cst(8, &(ac),  (0));
    lom_cst(8, &(a10),  (0));
    lom_cst(8, &(a14),  (8));
    lom_cst(8, &(a28),  (0));
    lom_cst(8, &(a18),  (0));
    a1c = 0;
    a20 = 0;
    a24 = 0;
    if (imp_surface_desc_ready == 0) {
        memset(&g_583660, 0, sizeof g_583660);
        g_583660.sz = 0x6c;
        imp_surface_desc_ready = 1;
    }
    a2c = 0;
    sk.a8 = 0;
}
