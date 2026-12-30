#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_exitnetspscreen(GameScript *vm)
{
    if (net_current_screen == 1)
        net_current_screen = 0;
}
