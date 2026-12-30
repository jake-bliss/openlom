#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_selectionbox(GameScript *vm)
{
    int buf[0x86];
    memset(buf, 0, sizeof buf);
    int r = ((W2Reg *)imp_table)->graphic_new_selection_box(buf);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
