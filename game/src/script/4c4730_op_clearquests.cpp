#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
void __cdecl op_clearquests(GameScript *vm)
{
    quest_log.clear();
}
