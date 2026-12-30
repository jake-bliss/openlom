#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
void __cdecl op_enternetpikfaithscreen(GameScript *vm)
{
    net_current_screen = 3;
    ((W4a4B4b6050 *)g_5cd358)->f4b6050();
}
