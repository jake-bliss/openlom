#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
void __cdecl op_blankimpplayer(GameScript *vm)
{
    int r = ((W2Reg *)imp_table)->graphic_new_blank_imp_player();
    VM_PUSH_LOCALVAL(vm, 1, r);
}
