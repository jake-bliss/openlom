#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_startdragbox(GameScript *vm)
{
    ((W2Tip *)g_5a9e04)->drag_box_start();
}
