#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_w2d_p3.h"
void __cdecl op_gethighlightcolor(GameScript *vm)
{
    int a, r1, r2, r3;
    {
        int i1;
        float f1;
        ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &a, &i1, &f1)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (a < 0 || a >= 3) {
        vm->set_error_message(g_5743b8);
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    int idx = highlight_colors[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5938640 + lom_ix(a) * 4) - 5972820) / 4)];
    if (idx < 0) {
        r1 = r2 = r3 = -1;
    } else {
        ((B474e70 *)&g_584ae8)->pixel16_to_rgb((unsigned *)&r1, (unsigned *)&r2, (unsigned *)&r3, idx);
    }
    VM_PUSH_LOCALVAL(vm, 1, r1);
    VM_PUSH_LOCALVAL(vm, 1, r2);
    VM_PUSH_LOCALVAL(vm, 1, r3);
}
