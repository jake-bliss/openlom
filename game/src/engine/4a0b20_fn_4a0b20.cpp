#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T4a0b20 : Map {
    void fn_4a0b20(int a, int b);
};
void T4a0b20::fn_4a0b20(int a, int b)
{
    int i;
    for (i = 0; i < loc_count; i++) {
        if (map_loc_in_player_sight(i, a) != 0 && map_loc_in_player_sight(i, b) == 0)
            core_helper_4a9220(i, 2, 0, b);
    }
}
