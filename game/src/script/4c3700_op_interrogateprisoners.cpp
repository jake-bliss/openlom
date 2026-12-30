#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#include "../../include/lom/uslot.h"
void __cdecl op_interrogateprisoners(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        if (((W4a2U *)u)->army_has_prisoners()) {
            if (((W4a2U *)u)->f4c2330() > 0) {
                int i;
                for (i = 0; i < LOM_UCOUNT(u); i++)
                    *(int *)((char *)u + ((lom_ix(i * 0x4c) - 0) / 76 * 120 + 0) + (404)) = 0;
            }
        }
    }
}
