#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern "C" __declspec(dllimport) unsigned __stdcall timeGetTime(void);
#include "../../include/lom/direct.h"
extern int g_58357c, g_58354c, g_583550, g_583568, g_58355c, g_583590, g_583554, g_583588, g_58358c;
void net_stats_reset(void)
{
    g_58357c = 0;
    g_58354c = 0;
    g_583550 = 0;
    g_583568 = 0;
    g_58355c = timeGetTime();
    g_583590 = 0;
    g_583554 = 0;
    g_583588 = 1;
    g_58358c = 1;
}
