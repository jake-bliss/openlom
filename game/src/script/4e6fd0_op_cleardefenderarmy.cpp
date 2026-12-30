#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
void __cdecl op_cleardefenderarmy(GameScript *vm)
{
    ((OhcSim *)combat_defender_army)->f4117f0(0);
}
