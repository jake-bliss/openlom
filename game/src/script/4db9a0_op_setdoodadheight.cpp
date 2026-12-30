#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_setdoodadheight(GameScript *vm)
{
    int w, id;
    {
        ScriptValue a = vm->pop_inline();
        if (!vmc_dec_int_v(a, &w)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue b = vm->pop_inline();
        if (!vmc_dec_int_v(b, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    W4b3Dood *d = W4B3_DOODS->graphic_get_doodad(id);
    if (d == 0) {
        vm->set_error_message(msg_no_doodad);
        return;
    }
    d->h = w;
    d->doodad_clamp_rect();
}
