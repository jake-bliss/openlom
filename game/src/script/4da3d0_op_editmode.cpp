#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_editmode(GameScript *vm)
{
    ((W2Res *)&g_res)->edit_mode_set(1);
}
