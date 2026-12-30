#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsF : GameState {
    int game_view_switch_if_not_combat(int a);
};
int G5GsF::game_view_switch_if_not_combat(int a)
{
    if (g_rec_5a8078[local_player_record_index].state == 3)
        return 0;
    time_set_view(a);
    g_res.scene_switch_5000f0(a);
    return 1;
}
