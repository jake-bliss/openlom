#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p3.h"
#include "../../include/lom/direct.h"
void __cdecl op_showmaplocation(GameScript *vm)
{
    W4a3Pt pt;
    GetCursorPos(&pt);
    int r = ((W4a3B4a61e0 *)g_5ae958)->f4a61e0(pt.x, pt.y);
    c3_sprintf(shared_string_buffer, g_5575ac, r % map_grid_width, r / map_grid_width);
    MessageBoxA(g_584d54, shared_string_buffer, g_5575a8, 0);
}
