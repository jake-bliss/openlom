#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_sethighlightcolor(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int c; int  b; int  a;
        float fc; float  f10;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.a, (int *)&f.f10, &f.fc)) {
        g->throw_error(0xe);
        return;
    }
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.b, (int *)&f.fc, &f.f10)) {
        g->throw_error(0xe);
        return;
    }
    f.v = g->pop_inline();
    if (!script_value_decode(&f.v, &f.c, (int *)&f.fc, &f.f10)) {
        g->throw_error(0xe);
        return;
    }
    f.v = g->pop_inline();
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.fc, &f.f10)) {
        g->throw_error(0xe);
        return;
    }
    int d = LOM_SLOT(vm);
    if (d < 0 || d >= 3) {
        g->set_error_message(g_5743b8);
        return;
    }
    if (f.c < 0 || f.b < 0 || f.a < 0) {
        highlight_colors[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5938640 + lom_ix(d) * 4) - 5972820) / 4)] = -1;
        return;
    }
    highlight_colors[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5938640 + lom_ix(d) * 4) - 5972820) / 4)] = ((B474ee0_d2 *)&g_dialog_reg)->rgb_to_pixel16(f.c, f.b, f.a);
}
