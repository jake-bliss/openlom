#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_filldoodad(GameScript *vm)
{
    int a, b;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int_v(v, &a)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int_v(v, &b)) {
            vm->throw_error(0xe);
            return;
        }
    }
    W4b3Dood2 *d = (W4b3Dood2 *)W4B3_DOODS->graphic_get_doodad(a);
    W4b3Dood2 *s = (W4b3Dood2 *)W4B3_DOODS->graphic_get_doodad(b);
    if (d == 0 || s == 0) {
        vm->set_error_message(g_5727fc);
        return;
    }
    if (!d->doodad_is_valid() || !s->doodad_is_valid()) {
        vm->set_error_message(g_57280c);
        return;
    }
    if (s->s == 0) {
        vm->set_error_message(msg_no_page);
        return;
    }
    s->s->f496250(d, s->a, s->b, s->c, s->d);
}
