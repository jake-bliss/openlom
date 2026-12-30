#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_seteditboxfont(GameScript *vm)
{
    int font, id;
    {
        ScriptValue a = vm->pop_inline();
        if (!vmc_dec_int_v(a, &font)) {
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
    W4b3Edit *e = W4B3_CTLS->graphic_get_edit_box(id);
    if (e == 0) {
        vm->set_error_message(g_572904);
        return;
    }
    W4b3Pic **f = W4B3_PAGES2->f492de0(font);
    if (f == 0) {
        vm->set_error_message(g_5728e8);
        return;
    }
    e->f14 = f;
}
