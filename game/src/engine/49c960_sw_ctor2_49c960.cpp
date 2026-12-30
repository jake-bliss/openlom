#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
G6Sw::G6Sw(G6Ho *h)
{
    g_58372c += 0x40;
    sk.surf = 0;
#ifdef __LP64__
    *(lom_iptr *)&sk.a0 = 0;
#endif
    imp_player_set_imp(h);
}
