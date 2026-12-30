#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_e.h"
void __cdecl op_gschecksumoff(GameScript *vm)
{
    gs_checksum_enabled = 0;
}
