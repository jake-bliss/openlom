#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
#include "../../include/lom/lp64.h"
struct W4b2_4926e0 { int graphic_new_remap(int id, int pal) __asm__("__ZN8G6ImpArr17graphic_new_remapEii"); };
void __cdecl op_remap(GameScript *vm)
{
    int pal, id;
    {
        ScriptValue t = vm->pop_inline();
        if (!vmc_dec_int_v(t, &pal)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        int fx;
        float ff;
        if (!script_value_decode(&v, &id, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    int *o = ((B491c20 *)imp_table)->graphic_slot_at(id);
    if (o == 0) {
        vm->set_error_message(g_55c598);
        return;
    }
    lom_iptr q = ((W4b2_4b9e00 *)g_5cd34c)->sprite_ref_palette_get(pal);
    if (q == 0) {
        vm->set_error_message(g_55c5a4);
        return;
    }
    int r = ((W4b2_4926e0 *)imp_table)->graphic_new_remap(id, pal);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
