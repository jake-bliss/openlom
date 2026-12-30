#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#ifdef __LP64__
extern "C" lom_iptr lom_42aec0(void *, int) __asm__("__ZN6G1DS2021art_find_by_id_42aec0Ei");
#endif
void __cdecl op_artifacttypegetuniqueid(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        char *u;
        int a; int  fx;
        float ff;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    f.v = ((W2d1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.a, (int *)&f.ff, (float *)&f.fx)) {
        g->throw_error(0xe);
        return;
    }
    f.v = ((W2d1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), &f.fx, &f.ff)) {
        g->throw_error(0xe);
        return;
    }
    int id = LOM_SLOT(vm);
    if (!fetch_unit(g, (EngUnit **)&f.u))
        return;
    if (id >= 0 && id < LOM_UCOUNT(f.u)) {
#ifdef __LP64__
        lom_iptr o = lom_42aec0(USLOT(f.u, id), f.a);
#else
        int o = ((B42aec0 *)(USLOT(f.u, id)))->f42aec0(f.a);
#endif
        if (o == 0) {
            VM_PUSH_LOCALVAL(g, 1, -1);
            return;
        }
        VM_PUSH_LOCALVAL(g, 1, *(int *)(o + 0xc));
        return;
    }
    VM_PUSH_LOCALVAL(g, 1, -1);
}
