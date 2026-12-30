#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
extern char g_5781d0[];
extern char g_5a9e04[];
struct G5Rs {
    void f4372e0() __asm__("__ZN6G2BNet7f4372e0Ev");
    void path_job_queues_drain() __asm__("__ZN5G4CL221path_job_queues_drainEv");
    void f4a4b00(int a) __asm__("__ZN3Map11free_arraysEi");
    void f4117f0(int a) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    void f411760() __asm__("__ZN5ArmyH14army_tu_411760Ev");
    void f4bbe50() __asm__("__ZN4G8Tn7f4bbe50Ev");
    void f4718b0() __asm__("__ZN11J1Obj4718b07f4718b0Ev");
};
struct __attribute__((aligned(8))) G5Gm {
    void game_reset_subs_47fd20();
    char a[0x660]; char lom_gap_0[936]; G5Rs m660; char b[0xc3c - 0x660 - 1]; char lom_gap_1[916]; G5Rs mc3c; char c[0x1218 - 0xc3c - 1]; char lom_gap_2[916]; G5Rs m1218; char d[0x17f4 - 0x1218 - 1]; char lom_gap_3[916]; G5Rs m17f4;
    char e[0x1dd0 - 0x17f4 - 1]; char lom_gap_4[916]; G5Rs m1dd0; char f[0x23ac - 0x1dd0 - 1]; char lom_gap_5[916]; G5Rs m23ac; char g[0x2988 - 0x23ac - 1]; char lom_gap_6[916]; G5Rs m2988; char h[0x2f64 - 0x2988 - 1]; char lom_gap_7[916]; G5Rs m2f64;
    char i[0x482c - 0x2f64 - 1]; char lom_gap_8[3792]; G5Rs m482c; char j[0x228bc - 0x482c - 1]; char lom_gap_9[13792]; G5Rs m228bc; char k[0x22db0 - 0x228bc - 1]; char lom_gap_10[396]; G5Rs m22db0;
};
void G5Gm::game_reset_subs_47fd20()
{
    G5Gm *g = this; char *p = (char *)this;
    g->m22db0.f4372e0();
    g->m228bc.path_job_queues_drain();
    g->m482c.f4a4b00(1);
    g->m660.f4117f0(0);
    g->mc3c.f4117f0(0);
    g->m1dd0.f4117f0(0);
    g->m23ac.f4117f0(0);
    g->m2988.f4117f0(0);
    g->m2f64.f4117f0(0);
    g->m1218.f411760();
    g->m17f4.f411760();
    ((G5Rs *)&g_5781d0)->f4117f0(0);
    char *q = p + (32256);
    int n = 0x10;
    do {
        ((G5Rs *)q)->f4bbe50();
        q += LOM_PLSTRIDE;
        n--;
    } while (n != 0);
    ((G5Rs *)&g_5a9e04)->f4718b0();
}
