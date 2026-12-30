#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
int __stdcall netsession_enum_games_callback(void *sd, void *timeout, unsigned flags, void *ctx)
{
    char buf[0x34];
    if (!(flags & 1)) {
        g_584ae8.f505f30(buf, *(int *)((char *)sd + (68)), *(int *)((char *)sd + (72)));
        G2cApp *g = network_session;
        const char *nm = *(const char **)((char *)sd + 0x30);
        if (g != 0)
            return g->a11(nm, (char *)sd + 8, buf);
        return 0;
    }
    OutputDebugStringA("EnumGamesProc returning FALSE\r\n");
    return 0;
}
