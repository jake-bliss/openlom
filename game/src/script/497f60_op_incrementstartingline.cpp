#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_incrementstartingline(GameScript *vm)
{
    EngObj498040 *u;
    if (fetch_498040(vm, &u)) {
        int r = ((W2Ln *)u)->edit_box_scroll_down();
        VM_PUSH_LOCALVAL(vm, 1, r);
    }
}
