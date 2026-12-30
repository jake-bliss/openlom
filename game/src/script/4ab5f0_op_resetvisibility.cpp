#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
void __cdecl op_resetvisibility(GameScript *vm)
{
    OgMap *m = (OgMap *)&g_state.map;
    int s = local_player_record_index;
    m->f4a90b0(g_5a7d90[s].f0);
}
