#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
extern char g_5791c8[][40];
int __stdcall netsession_enum_players_callback(int dpid, int type, void *name, int flags, int ctx)
{
    G2cApp *g = network_session;
    strcpy(g_5791c8[g->f08], *(const char **)((char *)name + 8));
    if (g != 0)
        return g->f4b80f0(dpid);
    return 0;
}
