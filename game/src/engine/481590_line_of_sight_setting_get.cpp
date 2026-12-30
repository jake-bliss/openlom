#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5a7ae4[]; struct G5Gs3 : GameState { int line_of_sight_setting_get(int i); };
int G5Gs3::line_of_sight_setting_get(int i)
{
    if (i >= 0 && i < 9)
        return *(int *)((char *)g_5a7ae4 + i * 12 - 4);
    return 0;
}
