#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy, strcmp)
int G2cNet::m44a840(const char *name, const G2cGuid *guid, const char *cmp)
{
    char buf[0x34];
    char *cur = g_584ae8.f505f10();
    if (strcmp(cur, cmp) != 0)
        sprintf(buf, "*%s", name);
    else
        strcpy(buf, name);
    *(G2cGuid *)((char *)this + ( ( lom_ix ( G2C(int, 892) * 16 ) - 0 ) / 16 * 32 + 0 ) + ( 968 )) = *guid;
    return net_add_game_name(buf);
}
