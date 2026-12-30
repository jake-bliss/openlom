#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
struct G5UnitSt { void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue"); };
extern G5UnitSt *game_script_vm;
extern int g_5a7d44;
extern int g_5a7d48;
struct G5Gs2 : GameState { int time_next_player_481510(); };
int G5Gs2::time_next_player_481510()
{
    int i;
    int n;
    i = 0;
    while (1) {
        n = (*(volatile int *)((char *)this + (166400)) + i + 1) % 16;
        if ((*((char *)this + (38176) + ((lom_ix(n * 0x1d84) - 0) / 7556 * 8384 + 0)) & 0x18) != 0)
            break;
        i++;
        if (i >= 16) break;
    }
    if (*(volatile int *)((char *)this + (166400)) != n) {
        *(int *)((char *)this + (166400)) = n;
        g_res.sel_player(n, 1);
        game_script_vm->f4d05e0(g_5a7d44, LOM_GPAY(g_5a7d48));
    }
    return 1;
}
