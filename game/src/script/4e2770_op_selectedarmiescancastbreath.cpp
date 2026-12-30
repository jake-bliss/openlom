#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
void __cdecl op_selectedarmiescancastbreath(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int i;
        for (i = 0; i < 0x168; i += 12) {
            char *w = (char *)g_registry.lookup_unit(*(int *)((char *)g_5a7d90 + (*(int *)((char *)u + (144)) << 10) + i + 0x18), 0x2f);
            if (w != 0 && w[(2360)] == ((char *)u)[(2360)] && ((B52b1d0 *)(w + (384)))->unit_can_cast_breath()) {
                VM_PUSH_LOCALVAL(vm, 1, -1);
                return;
            }
        }
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
