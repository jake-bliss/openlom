#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
int J1Sigs2::snet_session_join_listed_game(int idx)
{
    f3c8 = a3b4[idx];
    f2c4 = 0;
    if (f533888(f3c8, 0, g_579274, path, "JoiningPlayer", &f2c4)) {
        f470090(idx);
        return 1;
    }
    ((J1SessBase *)this)->f4b69a0("SNetJoinGame failed: %s\r\n", GetLastError(), 0);
    f2c4 = 0xffff;
    return 0;
}
