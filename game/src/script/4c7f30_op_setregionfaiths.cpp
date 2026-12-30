#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setregionfaiths(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int id, fx;
    float f;
    W4b3Region *r;
    int i;
    ScriptValue b;
    {
        ScriptValue a = vm_pop_raise(g);
        if (!script_value_decode(&a, &id, &fx, &f))
            goto bad;
    }
    r = ((W4b3_4c5ec0 *)(g_5aa12c + (31536)))->region_map_get_region(id);
    b = vm_pop_raise(g);
    {
        int fx2;
        float f2;
        if (!script_value_decode(&b, LOM_SLOT_ADDR(vm), &fx2, &f2))
            goto bad;
    }
    *((char *)r + 9) = 0;
    for (i = 0; i < LOM_SLOT(vm); i++) {
        int x;
        VM_POP_INTO(g, b);
        if (!vmc_dec_int_v(b, &x))
            goto bad;
        r->map_region_set_faith(x, 1);
    }
    return;
bad:
    g->throw_error(0xe);
}
