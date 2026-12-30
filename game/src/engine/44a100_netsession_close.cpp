#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
int G2cNet::netsession_close()
{
    if (G2C(G2cDp3 *, 0x4a0) != 0) {
        ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s4(), "lpDirectPlay3A->Close()");
        ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s2(), "lpDirectPlay3A->Release()");
        lom_cst(8, &((*(int *)((char *)this + (0x4a0)))),  (0));
    }
    f46f360();
    return 1;
}
