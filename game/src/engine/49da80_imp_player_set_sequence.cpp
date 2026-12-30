#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Sw::imp_player_set_sequence(int v)
{
    lom_cst(8, &(a4),  (v));
    G6Mp *m = (G6Mp *)sk.src;
    if (m && m->o) {
        a24 = LOM_P2I(m->imp_seq_get_record(v));
        a20 = LOM_P2I(((G6Mp *)sk.src)->imp_seq_get_direction(a4, f49dcf0(a10, a14), &a28));
        ac--;
        return imp_player_step_frame();
    }
    return 0;
}
