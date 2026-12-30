#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
void __cdecl op_setslider(GameScript *vm)
{
    int id;
    int vals[6];
    ScriptValue a = vm->pop_inline();
    if (!vmc_dec_int(&a, &id)) {
        vm->raise_error(0xe);
        return;
    }
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0)
        return;
    W4b4Slider *s = ((W4b4Sliders *)imp_table)->graphic_get_slider(id);
    if (s == 0) {
        vm->set_error_message(g_573064);
        return;
    }
    for (int i = s->count; i >= 0; i--) {
        a = vm->pop_inline();
        if (!vmc_dec_int(&a, &vals[i])) {
            vm->throw_error(0xe);
            return;
        }
    }
    s->ui_slider_bar_set_segment_widths(vals);
}
