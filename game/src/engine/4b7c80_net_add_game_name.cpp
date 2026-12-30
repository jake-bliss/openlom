#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap5_2.h"

#include "../../include/lom/game/net/turn_sync.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
int __cdecl f53a090(char *buf, const char *fmt, ...);
extern const char net_fmt_add_game_before[], net_fmt_add_game_after[];
int G8N::net_add_game_name(const char *s)
{
    char buf[200];
    f53a090(buf, net_fmt_add_game_before, s, G2C(int, 892));
    OutputDebugStringA(buf);
    strncpy((char *)this + G2C(int, 892) * 0x1f + ( 736 ), s, 0x1d);
    (*(char *)((char *)this + (lom_cm(lom_offmap5_2_v, lom_offmap5_2_s, 5, 0 + lom_ix(((*(int *)((char *)this + (892))) * 0x1f + 0x2ed))) - 0))) = 0;
    G2C(int, 892) = G2C(int, 892) + 1;
    f53a090(buf, net_fmt_add_game_after, s, G2C(int, 892));
    OutputDebugStringA(buf);
    return G2C(int, 892) < 5;
}
