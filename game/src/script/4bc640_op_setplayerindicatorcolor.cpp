#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_setplayerindicatorcolor(GameScript *vm)
{
    float fc, f10;
    int a, b, c;
    if (!vmc_dec_int_v(vm->pop_inline(), &a)) {
        vm->raise_error(0xe);
        return;
    }
    ScriptValue v = vm->pop_inline();
    if (!script_value_decode(&v, &b, (int *)&f10, &fc)) {
        vm->throw_error(0xe);
        return;
    }
    if (!vmc_dec_int_v(vm->pop_inline(), &c)) {
        vm->raise_error(0xe);
        return;
    }
    EngPlayer *e;
    if (fetch_player(vm, &e))
        lom_cst(8, &(*(int *)((char *)e + (72))),  (((B474ee0_d2 *)&g_dialog_reg)->rgb_to_pixel16(c, b, a)));
}
