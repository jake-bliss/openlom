#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_enternetgameselscreen(GameScript *vm)
{
    net_current_screen = 2;
}
