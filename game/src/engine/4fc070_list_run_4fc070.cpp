#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/lp64.h"
extern GameScript *g_5a7b78;
extern char g_5d209c;
extern int g_5a7bcc, g_5a7bd0;
extern "C" void *memset(void *, int, unsigned);
struct D4En {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int v3(lom_iptr);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();
    int f4;
    char lom_gap_0[4]; char p8[0x48 - 8];
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
};
struct D4Pl {
    void f52bc40() __asm__("__ZN5G12Bt7f52bc40Ev");
    int f52dda0(D4En *e) __asm__("__ZN5G12Z77f52dda0EP7G12Un48");
    Entity *f52be20() __asm__("__ZN4D2Bq7bt_pickEv");
    void f52de40() __asm__("__ZN4D2Fz9slot_fillEv");
    void f52dfa0(int *idx, int n) __asm__("__ZN4D5Pk17pick_units_52dfa0EPii");
};
struct D4Ls {
    char p0[8];
    char lom_gap_0[8]; D4En **arr;
    char pc[0x18 - 0xc];
    char lom_gap_1[12]; int hi;
    char lom_gap_2[4]; char p1c[0x24 - 0x1c];
    char lom_gap_3[8]; int lo;
    int list_run_4fc070(D4Pl *pl, lom_iptr arg);
};
int D4Ls::list_run_4fc070(D4Pl *pl, lom_iptr arg)
{
    char z[30];
    memset(z, 0, 30);
    int idx[30];
    pl->f52bc40();
    if (g_5d209c == 2 || g_5d209c == 0) {
        for (int i = lo; i <= hi; i++) {
            D4En *e = arr[i];
            if (e != 0 && e->f4 == 0 && e->f407d50() == 0 && e->v3(arg) != 0 && e->v15() == g_5a7d90[g_5a7d8c].f0) {
                if (pl->f52dda0(e) == 0)
                    return 0;
                int own = g_5a7d90[g_5a7d8c].f0;
                if (((Entity *)(void *)e)->owner == own) {
                    Entity *u = pl->f52be20();
                    if (u != 0 && u->army_flag_bit11_407d80() == 0 && u->f4c1cf0_2() == 0)
                        u->army_tu_41ed80(0x17);
                }
            }
        }
        if (g_5d209c == 0)
            pl->f52de40();
    } else if (g_5d209c == 1) {
        int n = 0;
        int *o = idx;
        for (int i = lo; i <= hi; i++) {
            D4En *e = arr[i];
            if (e != 0 && e->f4 == 0 && e->f407d50() == 0 && e->v3(arg) != 0) {
                *o++ = i;
                n++;
                int own = g_5a7d90[g_5a7d8c].f0;
                if (((Entity *)(void *)e)->owner == own) {
                    Entity *u = pl->f52be20();
                    if (u != 0 && u->army_flag_bit11_407d80() == 0 && u->f4c1cf0_2() == 0)
                        u->army_tu_41ed80(0x17);
                }
                if (n >= 30)
                    break;
            }
        }
        if (n > 0)
            pl->f52dfa0(idx, n);
    }
    g_5a7b78->exec_value(g_5a7bcc, LOM_GPAY(g_5a7bd0));
    return 1;
}
