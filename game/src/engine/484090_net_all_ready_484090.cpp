#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_g7lv.h"
#include "../../include/lom/lp64.h"
extern int g_5834f8;
extern unsigned g_584400;
extern int g_584404;
struct G5Un2 { void f4d05e0(unsigned a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue"); };
struct G5Chk2 { int f48a400() __asm__("__ZN6G5GsAW13net_game_roleEv"); };
extern G5Un2 *game_script_vm;
struct G5GsQ : GameState { int net_all_ready_484090(lom_iptr a); };
int G5GsQ::net_all_ready_484090(lom_iptr a)
{
    if (((G5Chk2 *)&g_res)->f48a400() == 1) {
        g_5834f8 = 1;
        int i = 0;
        char *pl = (char *)this + (32256);
        do {
            char *p = (i >= 0 && i < 16) ? pl : 0;
            if (p != 0 && (*(unsigned *)(p + (5920)) & 2) == 0)
                *(unsigned *)(p + (5920)) |= 2;
            i++;
            pl += LOM_PLSTRIDE;
        } while (i < 16);
        char a = *((G7Lv *)((char *)this + (2116)))->net_option_at(8);
        char *q = ((G7Lv *)((char *)this + (2116)))->net_option_at(8);
        char b = q[4];
        unsigned t = g_584400;
        if ((int)a * (int)b == 2 && (char)t == 6 && (t & 0x100) == 0)
            game_script_vm->f4d05e0(t, LOM_GPAY(g_584404));
    }
    return 1;
}
