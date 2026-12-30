#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Sl::unit_is_polymorphed()
{
    int *e = g_5cd18c.polymorph_table_find(f20);
    if (e == 0) {
        if (g_rec_5a8078[local_player_record_index].state == 3 && (flags & 0x100) != 0)
            return 1;
        return 0;
    }
    return f00 != e[1];
}
