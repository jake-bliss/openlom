#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/stride.h"
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G11Pe { int a; char lom_gap_0[4]; int  b; };
struct G11Pq {
    char p[0x50];
    char lom_gap_0[80]; G11Pe *stk;
    int nstk;
    char q[0x6c - 0x58];
    char lom_gap_1[4]; int f6c; int  f70;
    char lom_gap_2[4]; char r[0x90 - 0x74];
    char lom_gap_3[12]; int f90;
    char lom_gap_4[4]; char s[0xa4 - 0x94];
    char lom_gap_5[16]; int fa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
void AppObj::ui_enum_open_dialogs(G11Pq *e, unsigned a, int *b)
{
    int k = 1;
    for (WinRec *n = f25318; n; n = n->next) {
#ifdef __LP64__
        int id = (int)(((char *)n - (char *)f255a0) / LOM_WINREC_BYTES) + 0x11000000;
#else
        int id = LOM_PD32(n, f255a0) + 0x11000000;
#endif
        if (e->nstk != 0) {
            G11Pe *t = e->stk;
            int i = e->nstk - 1;
            e->nstk = i;
            lom_cst(8, &(t[i].a),  (k));
            lom_cst(8, &(t[i].b),  (id));
        } else {
            e->f90 = 3;
            e->f4d4550();
            e->f90 = 0;
            e->fa4 = 0;
        }
        e->f4d05e0(a, b);
        int t = e->f6c;
        e->f6c = e->f70;
        if (t)
            break;
    }
}
