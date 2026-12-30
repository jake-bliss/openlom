#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
void __cdecl op_autoregions(GameScript *vm)
{
    ((W4a3B4c6ad0 *)&region_map)->region_map_auto_assign_regions();
}
