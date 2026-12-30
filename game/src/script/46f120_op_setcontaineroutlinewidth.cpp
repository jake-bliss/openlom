#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_setcontaineroutlinewidth(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int w, id;
    if (!vmc_dec_int(&a, &w)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    if (!vmc_dec_int(&b, &id)) {
        vm->throw_error(0xe);
        return;
    }
    char *o = ((B4927f0 *)imp_table)->graphic_get_container(id);
    if (o == 0) {
        vm->set_error_message(g_557a68);
        return;
    }
    *(int *)(o + (112)) = w;
}
