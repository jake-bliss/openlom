#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_exitnetpikfaithscreen(GameScript *vm)
{
    if (net_current_screen == 3)
        net_current_screen = 0;
}
