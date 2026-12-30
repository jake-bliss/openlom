#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void __cdecl imp_player_free(G7Imp *p)
{
    p->next = g_5836f4.head;
    g_5836f4.head = p;
}
