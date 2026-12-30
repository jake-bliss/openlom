#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
void G2cNet::netsession_cleanup()
{
    OutputDebugStringA("Starting DPlay::Cleanup()...\n");
    f4b8b90();
    if (G2C(G2cDp3 *, 1216) != 0) {
        if (G2C(int, 724) != 0) {
            ddraw_check_result(G2C(G2cDp3 *, 1216)->s9(G2C(int, 724)), "lpDirectPlay3A->DestroyPlayer(ThisComputerDPID)");
            G2C(int, 724) = 0;
        }
        ddraw_check_result(G2C(G2cDp3 *, 1216)->s4(), "lpDirectPlay3A->Close()");
        ddraw_check_result(G2C(G2cDp3 *, 1216)->s2(), "lpDirectPlay3A->Release()");
        lom_cst(8, &((*(int *)((char *)this + (1216)))),  (0));
    }
    if (G2C(G2cDp1 *, 1072) != 0) {
        ddraw_check_result(G2C(G2cDp1 *, 1072)->s2(), "lpDirectPlay1->Release()");
        lom_cst(8, &((*(int *)((char *)this + (1072)))),  (0));
    }
    if (G2C(G2cLobby *, 1224) != 0) {
        ddraw_check_result(G2C(G2cLobby *, 1224)->s2(), "lpDirectPlayLobbyA->Release()");
        lom_cst(8, &((*(int *)((char *)this + (1224)))),  (0));
    }
    memset((char *)this + (1256), 0, 40);
    net_interface_cleanup();
    OutputDebugStringA("Exiting DPlay::Cleanup()...\n");
}
