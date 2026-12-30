#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_magicattackorder(GameScript *vm)
{
    EngUnit *a;
    EngUnit *b;
    if (fetch_unit(vm, &a)) {
        if (fetch_unit(vm, &b)) {
            if (((W4a1B47c9e0 *)g_5aa12c)->f47c9e0(*(int *)((char *)b + (144))) == 0 || g_5a7d90[local_player_record_index].f2e8 != 3) {
                ((W4a1B405260 *)g_5aa12c)->f405260(b, a, spell_cast_data);
            } else {
                int k = *(int *)((char *)b + (200));
                switch (k) {
                case 0x11:
                case 0x30:
                case 0x32:
                    break;
                default:
                    ((W4a1B405260 *)g_5aa12c)->f405260(b, a, spell_cast_data);
                    return;
                }
            }
        }
    }
}
