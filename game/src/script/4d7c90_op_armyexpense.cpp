#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_armyexpense(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *un;
    int r[5];
    int a = 0, b = 0, c = 0;
    if (fetch_unit(g, &un) && !((W4b3Unit *)un)->army_is_prisoner()) {
        for (int i = 0; i < ((W4b3Unit *)un)->unit_count; i++) {
            if (!((W4b3Unit *)un)->slots[i].unit_is_leader()
                && ((W4b3Unit *)un)->slots[i].f522350(((W4b3Unit *)un)->f28, i, r)) {
                a += r[3] >> 8;
                b += r[0] >> 8;
                c += r[2] >> 8;
            }
        }
    }
    VM_PUSH_LOCALVAL(g, 1, a);
    VM_PUSH_LOCALVAL(g, 1, b);
    VM_PUSH_LOCALVAL(g, 1, c);
}
