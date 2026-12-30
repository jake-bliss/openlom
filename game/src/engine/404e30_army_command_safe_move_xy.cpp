#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
struct G1AHx : ArmyA {
    void army_command_safe_move_xy(int id, int x, int y);
};
void G1AHx::army_command_safe_move_xy(int id, int x, int y)
{
    int loc = g_state.map.loc_index(x, y);
    ((GameState *)this)->army_cmd_attack_msg_404e60(id, loc);
}
