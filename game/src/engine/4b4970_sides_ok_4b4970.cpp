#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int __fastcall g7_4b4970(G7Bb *b)
{
    int r = 0;
    G7Pp *a = (combat_attacker_player < 0 || combat_attacker_player >= 16) ? 0 : (G7Pp *)&g_state.players[combat_attacker_player];
    G7Pp *c = (combat_defender_player < 0 || combat_defender_player >= 16) ? 0 : (G7Pp *)&g_state.players[combat_defender_player];
    if (a != 0 && c != 0) {
        int x = a->f15dc;
        int y = (b->n != 0) ? b->n->net_local_computer_id() : 1;
        if (x == y && (a->f15d8 & 2) == 0)
            r = 1;
        else {
            int x2 = c->f15dc;
            int y2 = (b->n != 0) ? b->n->net_local_computer_id() : 1;
            if (x2 == y2 && (c->f15d8 & 2) == 0)
                r = 1;
        }
    }
    return r;
}
