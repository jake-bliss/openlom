#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_freepow(GameScript *vm)
{
    EngUnit *a;
    EngUnit *b;
    if (fetch_unit(vm, &a)) {
        if (fetch_unit(vm, &b)) {
            if (((W4a1B4c1cf0 *)b)->army_is_prisoner())
                ((W4a1B4c1320 *)g_5aa12c)->army_send_free_prisoners(b->real_id, -1, a->real_id, 2);
        }
    }
}
