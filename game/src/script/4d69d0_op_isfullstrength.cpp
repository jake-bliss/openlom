#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/uslot.h"
void __cdecl op_isfullstrength(GameScript *vm)
{
    EngUnit *u;
    if (!fetch_unit(vm, &u)) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    int i;
    for (i = 0; i < LOM_UCOUNT(u); i++) {
        int a, b;
        ((B522000 *)(USLOT(u, i)))->f522000(&a, &b);
        if (a < b) {
            VM_PUSH_LOCALVAL(vm, 1, 0);
            return;
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, -1);
}
