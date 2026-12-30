#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
#pragma intrinsic(memset)
struct G2cDpName {
    int size, flags;
    char *shortName, *longName;
};
int G2cNet::netsession_create_player_host(const char *name)
{
    G2cDpName n;
    if (netsession_lobby_connect(1) == 0)
        return 0;
    strncpy((char *)this + (240), name, 0x1d);
    G2C(char, 269) = 0;
    memset(&n, 0, sizeof(n));
    char *host = (char *)this + (276);
    n.size = 0x10;
    n.shortName = host;
    n.longName = host;
    G2C(int, 896) = (int)CreateEventA(0, 0, 0, 0);
    int rc = ddraw_check_result(G2C(G2cDp3 *, 1216)->s6((int *)((char *)this + ( 724 )), &n, (void *)G2C(int, 896), 0, 0, 0),
                     "lpDirectPlay3A->CreatePlayer(&ThisComputerDPID,&dpName,dphEvent,NULL,0,0)");
    f4b69a0("%s: Creating player", rc, 0);
    if (rc != 1) {
        ddraw_check_result(G2C(G2cDp3 *, 1216)->s4(), "lpDirectPlay3A->Close()");
        ddraw_check_result(G2C(G2cDp3 *, 1216)->s2(), "lpDirectPlay3A->Release()");
        lom_cst(8, &((*(int *)((char *)this + (1216)))),  (0));
        OutputDebugStringA("Error Creating DirectPlay Player\r\n");
        return 0;
    }
    rc = 0;
    G2C(int, 228) = 1;
    G2C(int, 892) = rc;
    G2C(int, 304) = 1;
    G2C(int, 928) = net_local_computer_id();
    G2C(int, 16) = G2C(int, 724);
    G2C(int, 20) = 1;
    G2C(int, 49) = rc;
    G2C(int, 224) = 1;
    strncpy((char *)this + (24), host, 0x17);
    G2C(char, 47) = 0;
    G2C(int, 272) = rc;
    v6();
    f4b8b80();
    g_5cd358.f4b6520(1);
    return 1;
}
