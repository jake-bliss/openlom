#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/game/script/ops_d.h"
void __cdecl op_disablehotkeys(GameScript *vm)
{
    ui_hotkeys_enabled = 0;
}
