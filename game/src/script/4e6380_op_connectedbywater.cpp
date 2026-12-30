#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_connectedbywater(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int b, r;
    float fc;
    int fx;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->throw_error(0xe);
    }
    v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        g->throw_error(0xe);
    }
    int a = LOM_SLOT(vm);
    if (region_map.ready == 0)
        region_map.region_map_label_connectivity();
    if (b >= 0 && a >= 0 && b < region_map.n && a < region_map.n)
        r = region_map.eqc(b, a);
    else
        r = 0;
    VM_PUSH_LOCALVAL(g, 1, r ? -1 : 0);
}
