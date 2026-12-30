#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_clearregions(GameScript *vm)
{
    int w = g_5ae9c4;
    ((W2Loc *)&g_locobs)->region_map_alloc(w, map_height);
}
