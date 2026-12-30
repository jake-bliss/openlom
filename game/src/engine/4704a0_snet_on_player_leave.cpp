#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
void __stdcall snet_on_player_leave(int *a)
{
    OutputDebugStringA("OnPlayerLeave\r\n");
    ((J1Net3 *)&g_5cd358)->f4b6f50((LOM_UNSHIFTED("src/eng/4704a0_snet_on_player_leave.cpp:7: []: object of unknown layout"), a[1]) + 1);
}
