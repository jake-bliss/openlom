#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl op_getcontainerselectedoutlinecolor(GameScript *vm)
{
    int id;
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &id, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    char *o = ((B4927f0 *)imp_table)->graphic_get_container(id);
    if (o == 0) {
        vm->set_error_message(g_557a68);
        return;
    }
    unsigned r, g, b;
    if (*(int *)(o + (108)) == -1) {
        r = (unsigned)-1;
        g = (unsigned)-1;
        b = (unsigned)-1;
    } else {
        ((B474e70 *)&g_584ae8)->pixel16_to_rgb(&r, &g, &b, (unsigned short)*(int *)(o + (108)));
    }
    VM_PUSH_LOCALVAL(vm, 1, r);
    VM_PUSH_LOCALVAL(vm, 1, g);
    VM_PUSH_LOCALVAL(vm, 1, b);
}
