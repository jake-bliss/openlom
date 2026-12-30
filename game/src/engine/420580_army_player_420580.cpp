#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int local_player_record_index;
extern Rec1k g_rec_5a8078[];
struct ArmyQL : ArmyA {
    int army_player_420580();
};
int ArmyQL::army_player_420580()
{
    Player *p = (owner >= 0 && owner < 16) ? &g_state.players[owner] : 0;
    if (!p)
        return 1;
    if (g_rec_5a8078[local_player_record_index].state == 4)
        return 1;
    return (*(unsigned *)(p->b + (5920)) & 0x18) != 0;
}
