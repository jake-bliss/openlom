#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
void __stdcall snet_on_player_join(int)
{
    OutputDebugStringA("OnPlayerJoin\r\n");
    if (network_session)
        network_session->v6();
}
