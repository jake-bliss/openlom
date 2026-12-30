#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_currentarmy(GameScript *vm)
{
    int r = ((W2Sel *)(g_slotbase + (g_curslot << 10)))->sel_get_current_army_id();
    VM_PUSH_LOCALVAL(vm, 1, r);
}
