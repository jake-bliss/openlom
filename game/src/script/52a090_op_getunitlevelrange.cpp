#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunitlevelrange(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    EngUnit *u;
    int a, b;
    if (fetch_unit2(vm, &u, LOM_SLOT_ADDR(vm))) {
        ((W4a4B529e40 *)(USLOT(u, LOM_SLOT(vm))))->f529e40(((W4a4B4852e0 *)&g_state)->f4852e0(u), LOM_SLOT(vm), &a, &b);
        GameScript *s = g_vm_5a7b78;
        VM_PUSH_LOCALVAL(s, 1, a);
        s = g_vm_5a7b78;
        VM_PUSH_LOCALVAL(s, 1, b);
    }
}
