#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int __stdcall snet_callback_create_game(int, int, int, int, int, int)
{
    if (network_session)
        return network_session->create_game("Callback");
    return 0;
}
