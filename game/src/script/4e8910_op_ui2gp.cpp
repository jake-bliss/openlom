#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_ui2gp(GameScript *vm)
{
    GameScript *g = vm;
    void *u;
    int x, y, idx;
    if (fetch_unit2(g, (EngUnit **)&u, &idx)) {
        if (((B4e7400 *)u)->army_unit_index_to_group_position(idx, &x, &y, 1) != 0) {
            VM_PUSH_LOCALVAL(g, 1, x);
            VM_PUSH_LOCALVAL(g, 1, y);
        } else {
            VM_PUSH_LOCALVAL(g, 1, -1);
            VM_PUSH_LOCALVAL(g, 1, -1);
        }
    }
}
