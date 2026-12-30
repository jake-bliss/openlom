#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern int local_player_record_index;
struct Self : ArmyUnit {
    int army_tu_420560();
};
int Self::army_tu_420560()
{
    if (g_rec_5a8078[local_player_record_index].state == 4)
        return 0;
    return !army_player_420580();
}
