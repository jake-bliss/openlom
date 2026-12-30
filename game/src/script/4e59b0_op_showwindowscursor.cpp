#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_showwindowscursor(GameScript *vm)
{
    ((W2Tip *)g_5a9e04)->cursor_show_system();
}
