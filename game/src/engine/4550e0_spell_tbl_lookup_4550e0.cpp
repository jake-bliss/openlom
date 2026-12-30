#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

extern int free_neighbor_tiles[];
int __stdcall spell_tbl_lookup_4550e0(int i)
{
    if (i < 0)
        return -1;
    return free_neighbor_tiles[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5739376 + lom_ix(i) * 4) - 5771416) / 4)];
}
