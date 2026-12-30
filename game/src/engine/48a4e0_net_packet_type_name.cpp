#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char *g_55b898[];
extern char g_583508[];
int __cdecl f53a090(char *buf, const char *fmt, ...);
char *__cdecl net_packet_type_name(int i)
{
    if (i >= 0 && i < 0x62)
        return g_55b898[i];
    f53a090(g_583508, "Unknown: gm_type %d", i);
    return g_583508;
}
