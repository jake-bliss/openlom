#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g2bnet.h"
extern "C" void lom_trail(const char *);
extern unsigned g_5a7d1c;
extern int g_5a7d20;
extern unsigned g_5aa1c4;
extern int g_5aa1c8;
extern int g_584ca0;
extern int g_5a8078[];
extern int g_5a7d8c;
struct G3DImp {
    void f472740(int) __asm__("__ZN5G4CUi7f472740Ej");
    void f472720() __asm__("__ZN5G4CUi7f472720Ev");
};
extern G3DImp g_5a9e04;
void __cdecl f48c3c0(int) __asm__("__Z20net_drop_from_48c3c0j");
void __cdecl f48c140() __asm__("__Z18unlock_tick_48c140v");
void __cdecl f48c6a0() __asm__("__Z23net_collect_acks_48c6a0v");
struct G3DB {
    void f47c4b0() __asm__("__ZN5G4CL27f47c4b0Ev");
};
struct G3DC {
    void f42e5a0(G3DVm *, int) __asm__("__ZN6G1DSn327combat_snapshot_pair_42e5a0EP6G1DVm3i");
};
struct __attribute__((aligned(8))) G3DBeg {
    char p[0x3b24];
    char lom_gap_0[9188]; G3DC c;
    char q[0x228bc - 0x3b24 - 1];
    char lom_gap_1[15744]; G3DB b;
    char r[0x22db0 - 0x228bc - 1];
    char lom_gap_2[396]; G2BNet a;
    int combat_begin_45c830(lom_iptr);
    void f45c9b0() __asm__("__ZN12G3MCombat9b017combat_reload_mapEv");
};
int G3DBeg::combat_begin_45c830(lom_iptr)
{
    lom_trail("battle: begin");
    if ((char)g_5a7d1c != 0) {
        g3d_push1(g_5a7b78, 0);
        g_5a7b78->f4d09a0(g_5a7d1c, LOM_GPAY(g_5a7d20), -1);
    }
    if ((char)g_5aa1c4 != 0) {
        g3d_push1(g_5a7b78, 0);
        g_5a7b78->f4d05e0(g_5aa1c4, LOM_GPAY(g_5aa1c8));
    }
    f48c3c0(2);
    int r = 0;
    if (PF(this, int, 32124) == 0) {
        PF(this, int, 32124) = 1;
        PF(this, int, 32136) = 1;
        g_584ca0 = 0;
        g_5a9e04.f472740(0x2b);
        g_5a9e04.f472720();
        f48c140();
        f48c6a0();
        if (g_5a8078[g_5a7d8c * 0x100] == 3) {
            PF(this, int, 32176) = 0;
            a.f4372e0();
            b.f47c4b0();
            c.f42e5a0(g_5a7b78, 0);
            f45c9b0();
        }
        r = 1;
    }
    return r;
}
