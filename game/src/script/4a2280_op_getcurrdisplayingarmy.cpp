#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_getcurrdisplayingarmy(GameScript *vm)
{
    int slot = local_player_record_index;
    if (g_rec_5a8078[slot].state == 3) {
        int cur = *(int *)((char *)&g_584ae8 + slot * 0x400 + (145468));
        if (cur == g_combat_a) {
            VM_PUSH_LOCALVAL(vm, 1, -4);
            return;
        }
        if (cur == g_combat_opp) {
            VM_PUSH_LOCALVAL(vm, 1, -5);
            return;
        }
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    int s = ((W2Sel *)(g_slotbase + (slot << 10)))->f52d160();
    if (((B485080 *)g_5aa12c)->f485080(s, 0x2f) == 0) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 1, s);
}
