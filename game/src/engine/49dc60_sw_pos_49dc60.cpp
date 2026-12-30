#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Sw::f49dc60(int x, int y)
{
    lom_cst(8, &(a10),  (x));
    lom_cst(8, &(a14),  (y));
    if (sk.src && ((G6Mp *)sk.src)->o) {
        a20 = LOM_P2I(((G6Mp *)sk.src)->imp_seq_get_direction(a4, f49dcf0(x, y), &a28));
        ac--;
        return imp_player_step_frame();
    }
    return 0;
}
