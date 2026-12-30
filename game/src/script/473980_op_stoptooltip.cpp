#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_stoptooltip(GameScript *vm)
{
    ((W2Tip *)g_5a9e04)->tooltip_hide();
}
