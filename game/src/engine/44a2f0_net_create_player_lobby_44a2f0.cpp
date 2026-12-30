#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
#pragma intrinsic(memset)
struct G2cDpName {
    int size, flags;
    char *shortName, *longName;
};
extern G2cGuid g_5568a8;
int G2cNet::m44a2f0(int arg)
{
    G2cDpName n;
    if (netsession_lobby_connect(0) == 0)
        return 0;
    *(G2cGuid *)((char *)this + (1048)) = g_5568a8;
    Sleep(0x64);
    memset(&n, 0, sizeof(n));
    char *host = (char *)this + (276);
    n.size = 0x10;
    n.shortName = host;
    n.longName = host;
    G2C(int, 896) = (int)CreateEventA(0, 0, 0, 0);
    int rc = ddraw_check_result(G2C(G2cDp3 *, 1216)->s6((int *)((char *)this + ( 724 )), &n, (void *)G2C(int, 896), 0, 0, 0),
                     "lpDirectPlay3A->CreatePlayer(&ThisComputerDPID,&dpName,dphEvent,NULL,0,0)");
    f4b69a0("%s: Creating Player", rc, 0);
    if (rc != 1)
        return 0;
    if (G2C(int, 724) == 0xffff) {
        f4b69a0("%s: PlayerID = %x", 1, 0xffff);
        return 0;
    }
    G2C(int, 304) = 3;
    G2C(int, 928) = 1;
    net_local_computer_id();
    G2C(int, 928) = 1;
    G2C(int, 228) = 1;
    G2C(int, 892) = 0;
    G2C(int, 224) = 1;
    v6();
    f4b7b90(arg);
    f4b8b80();
    g_5cd358.f4b6520(1);
    return 1;
}
