#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_gschecksumon(GameScript *vm)
{
    gs_checksum_enabled = 1;
}
