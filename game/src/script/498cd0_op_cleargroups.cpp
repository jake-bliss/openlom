#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_cleargroups(GameScript *vm)
{
    int id = g_combat_none;
    EngPlayerRec *p = (id >= 0 && id < 16) ? &g_players[id] : 0;
    if (p == 0)
        return;
    char *q = (char *)p + (5928);
    if (q == 0)
        return;
    ((W2PG *)q)->lst_clear_groups();
}
