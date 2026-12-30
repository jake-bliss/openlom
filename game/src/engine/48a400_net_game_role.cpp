#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsAW : GameState { int net_game_role(); };
int G5GsAW::net_game_role()
{
    switch (*(int *)((char *)this + *(int *)((char *)this + (145464)) * 0x400 + (146212))) {
    case 2:
    case 5:
    case 6:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}
