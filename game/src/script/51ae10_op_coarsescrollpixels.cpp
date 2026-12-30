#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a2.h"
void __cdecl op_coarsescrollpixels(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, b;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!vmc_dec_int(&v, &b)) {
        vm->throw_error(0xe);
        return;
    }
    if (b % g_5878ac == 0 && a % g_5878b0 == 0) {
        g_5878bc = b;
        g_5878c0 = a;
        ((B4750b0 *)&g_584ae8)->display_create_offscreen_surface(2, b * 2 + 0x280, a * 2 + 0x180, 0x10);
    } else {
        vm->set_error_message(g_573ba0);
    }
}
