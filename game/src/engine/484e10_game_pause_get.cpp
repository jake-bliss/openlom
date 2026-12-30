#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5GsZ : GameState { int game_pause_get(); };
int G5GsZ::game_pause_get()
{
    return *(int *)((char *)this + (32248));
}
