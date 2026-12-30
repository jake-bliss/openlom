#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int local_player_record_index;
extern Rec1k g_rec_5a7d90[];
struct ArmyL : ArmyA {
    int army_owned_by_current_player();
};
int ArmyL::army_owned_by_current_player()
{
    Rec1k *r = &g_rec_5a7d90[local_player_record_index];
    return owner == r->state;
}
