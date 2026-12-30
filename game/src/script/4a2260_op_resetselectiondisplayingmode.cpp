#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_resetselectiondisplayingmode(GameScript *vm)
{
    ((DispRec *)((char *)g_5a8084 + (local_player_record_index << 10)))->reset();
}
