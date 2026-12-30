#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_netlockgame(GameScript *vm)
{
    if (network_session)
        network_session->lock_game();
}
