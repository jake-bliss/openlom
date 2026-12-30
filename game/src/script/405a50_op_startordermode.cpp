#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c1.h"
void __cdecl op_startordermode(GameScript *vm)
{
    GameScript *g = vm;
    ScriptValue v;
    VM_POP_INTO(g, v);
    switch (v.tag & 0xff) {
    default:
        g->error_code = 0xe;
        g->report();
        g->error_code = 0;
        g->error_aux = 0;
        return;
    case 1: break;
    case 2: v.i >>= 8; break;
    case 4: v.i = (int)v.f; break;
    }
#define W4C1_SO ((W4c1Sm *)&g_5a7d90[g_curslot])
#define W4C1_MD ((W4c1C503040 *)&g_584ae8)
    switch (v.i) {
    case 1:
        W4C1_MD->f503040(9);
        return;
    case 2:
        W4C1_MD->f503040(11);
        return;
    case 6:
        W4C1_MD->f503040(17);
        return;
    case 7:
        W4C1_MD->f503040(7);
        return;
    case 8:
        W4C1_MD->f503040(1);
        W4C1_SO->f530420();
        W4C1_MD->f503040(0);
        return;
    case 10:
        W4C1_MD->f503040(8);
        return;
    case 18:
        W4C1_MD->f503040(18);
        return;
    case 20:
        W4C1_MD->f503040(1);
        W4C1_SO->sel_order_surrender();
        W4C1_MD->f503040(0);
        return;
    case 21:
        W4C1_MD->f503040(13);
        return;
    case 23:
        W4C1_MD->f503040(1);
        W4C1_SO->sel_order_rally();
        W4C1_MD->f503040(0);
        return;
    case 24:
        W4C1_MD->f503040(15);
        return;
    case 25:
        W4C1_MD->f503040(16);
        return;
    case 26:
        W4C1_MD->f503040(1);
        W4C1_SO->f52ea30();
        W4C1_MD->f503040(0);
        return;
    case 27:
        W4C1_MD->f503040(1);
        W4C1_SO->sel_order_detect_thief();
        W4C1_MD->f503040(0);
        return;
    case 28:
        W4C1_SO->sel_use_left_artifact();
        return;
    case 29:
        W4C1_SO->sel_use_right_artifact();
        return;
    case 30:
        W4C1_MD->f503040(21);
        return;
    case 31:
        W4C1_MD->f503040(22);
        return;
    case 32:
        W4C1_MD->f503040(23);
        return;
    case 33:
        W4C1_MD->f503040(24);
        return;
    case 34:
        W4C1_MD->f503040(1);
        W4C1_SO->f52e9e0();
        W4C1_MD->f503040(0);
        return;
    case 35:
        W4C1_MD->f503040(26);
        return;
    case 36:
        W4C1_MD->f503040(27);
        return;
    case 37:
        W4C1_MD->f503040(1);
        W4C1_SO->f52ed80();
        W4C1_MD->f503040(0);
        return;
    case 38:
        W4C1_MD->f503040(1);
        W4C1_SO->f52ee90();
        W4C1_MD->f503040(0);
        return;
    case 39:
        W4C1_MD->f503040(1);
        W4C1_SO->f52efa0();
        W4C1_MD->f503040(0);
        return;
    case 40:
        W4C1_MD->f503040(1);
        W4C1_SO->f52f240();
        W4C1_MD->f503040(0);
        return;
    case 41:
        W4C1_MD->f503040(1);
        W4C1_SO->f52f4e0();
        W4C1_MD->f503040(0);
        return;
    case 42:
        W4C1_SO->f52fdc0();
        return;
    case 43:
        W4C1_SO->f52fe20();
        return;
    case 44:
        W4C1_SO->f52fe80();
        return;
    case 45:
        W4C1_SO->f52fee0();
        return;
    case 46:
        W4C1_MD->f503040(1);
        W4C1_SO->f530390();
        W4C1_MD->f503040(0);
        return;
    case 47:
        W4C1_MD->f503040(28);
        return;
    case 49:
        W4C1_MD->f503040(29);
        return;
    }
}
