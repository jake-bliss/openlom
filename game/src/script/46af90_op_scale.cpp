#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_scale(GameScript *vm)
{
    ScriptValue v;
    W4B2_POP(vm, v, raise_error);
    int ix, fx;
    float f;
    if (!script_value_decode(&v, &ix, &fx, &f)) {
        vm->throw_error(0xe);
        return;
    }
    int w = map_grid_width;
    int h = g_5ae9b8;
    int idx = w > 0 ? ((B4a61e0 *)g_5ae958)->f4a61e0(0x140, 0xc0) : -1;
    int x, y;
    if (idx < 0) {
        x = w >> 1;
        y = h >> 1;
    } else {
        x = idx % map_grid_width;
        y = idx / map_grid_width;
    }
    ((W4b2_469f00 *)g_5876d0)->f469f00(f);
    g_5ae968 = f;
    if (w > 0) {
        ((B519b30 *)g_5876d0)->f519b30(1);
        ((B51ab30 *)g_5876d0)->f51ab30(x, y, 0x140, 0xc0);
        ((W4b2_4a6470 *)g_5ae958)->f4a6470();
    }
}
