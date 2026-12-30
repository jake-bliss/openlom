#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#pragma intrinsic(memset)
extern G2cGuid g_556898;
struct __attribute__((aligned(8))) G2cSessDesc {
    int size;
    int flags;
    G2cGuid inst;
    G2cGuid app;
    int rest[10];
};
void G2cNet::netsession_enum_sessions()
{
    G2cSessDesc d;
    if (G2C(G2cDp3 *, 0x4a0) != 0 && G2C(int, 0xd4) == 0) {
        G2C(int, 0x36c) = 0;
        memset(&d, 0, sizeof(d));
        d.size = 0x50;
        d.app = g_556898;
        ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s13(&d, 0x32, (void *)netsession_enum_games_callback, 0, 1),
                "lpDirectPlay3A->EnumSessions(&dpDesc, (DWORD)50, EnumGamesProc,(LPVOID)NULL,DPENUMSESSIONS_AVAILABLE)");
    }
}
