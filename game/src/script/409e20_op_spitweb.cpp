#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
void __cdecl op_spitweb(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *un;
    char *a;
    if (!fetch_unit(g, (EngUnit **)&a)) {
        VM_PUSH_LOCALVAL(g, 1, 0);
        return;
    }
    if (!fetch_unit(g, (EngUnit **)&un)) {
        VM_PUSH_LOCALVAL(g, 1, 0);
        return;
    }
    if (((B52b1f0 *)((char *)un + (384)))->unit_can_spit_web()) {
        if (((W4b1_47c9e0 *)g_5aa12c)->f47c9e0(*(int *)((char *)un + (144)))) {
            if (*(unsigned char *)(a + (232)) & 0x10) {
                VM_PUSH_LOCALVAL(g, 1, 0);
                return;
            }
            ((W4b1_409c50 *)g_5aa12c)->f409c50((char *)un, a);
        } else {
            ((W4b1_409c50 *)g_5aa12c)->f409c50((char *)un, a);
        }
        VM_PUSH_LOCALVAL(g, 1, -1);
        return;
    }
    VM_PUSH_LOCALVAL(g, 1, 0);
}
