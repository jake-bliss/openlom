#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
void __cdecl op_scrollmap(GameScript *vm)
{
    int id;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    if (*(int *)((char *)&g_584ae8 + (12536)) == 0) {
        ((W4a2B500da0 *)&g_584ae8)->f500da0(id);
        if (ui_edge_scroll_dir >= 0)
            ((W4a2B5195c0 *)g_5876d0)->f5195c0(ui_edge_scroll_dir);
        *(int *)(g_5876d0 + (8)) = -1;
    }
}
