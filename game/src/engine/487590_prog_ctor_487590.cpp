#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#ifndef __LP64__
extern char g_5aa1c0[];
#endif
extern char g_5aa1cc[];
extern char g_5cd360[];
extern char str_storm_h_path_lomse[];
struct G5Prog {
#ifdef __LP64__
    ScriptValue sv;
#else
    int a;
    int b;
#endif
    int cap;
    int pos;
    int mode;
    G5Prog();
    void f4875f0() __asm__("__ZN7G5Prog218progress_bar_closeEv");
    void f487610(int n);
    void f487650(int v);
    void f4876b0();
    void f4876c0(int v);
};
G5Prog::G5Prog()
{
    G5Prog *old = *(G5Prog **)&g_5cd360;
    if (old != 0) {
        old->f4875f0();
        eng_dbg_free(old, str_storm_h_path_lomse, 0x3eb, 0);
        *(G5Prog **)&g_5cd360 = 0;
    }
    mode = 0;
    cap = 100;
#ifdef __LP64__
    lom_cst(8, &(sv.tag),  (g_5aa1bc.tag));
    LOM_SVW(sv, LOM_SVV(g_5aa1bc));
#else
    a = *(int *)&g_5aa1bc;
    b = *(int *)&g_5aa1c0;
#endif
    *(G5Prog **)&g_5aa1cc = this;
}
