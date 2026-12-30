#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_freeprisoners(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        if (((W4a2U *)u)->army_has_prisoners())
            ((W4a2B4c1320 *)g_5aa12c)->army_send_free_prisoners(*(int *)((char *)u + (2376)), -1, -1, 3);
    }
}
