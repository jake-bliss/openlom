#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_restore(GameScript *vm)
{
    ((W2Res *)&g_res)->display_restore_primary();
}
