#define LOM_BIND_19 __asm__("__ZN6G5ProgC1Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/game/net/turn_sync_single.h"
struct E2Gs4b7760 {
    char p0[8];
    E2Prog *prog;
    char p1[0x4b2c - 0xc];
    G8N *net;
    void net_set_transfer_progress(int a, char b, int c);
};
void E2Gs4b7760::net_set_transfer_progress(int a, char b, int c)
{
#ifdef __LP64__
    { volatile char bv = b; b = bv; }
#endif
    if (a == 100)
        a = 99;
    int r = net ? net->net_local_computer_id() : 1;
    if (r == c)
        ((E2Gm *)&g_state)->f483fe0((char)a, b, (char)c);
    if (a == 0) {
        *(int *)((char *)&g_state + 0x8c) = 0xb;
        prog = new E2Prog;
        prog->f487610(100);
    } else if (a == 100) {
        E2Prog *pr = prog;
        if (pr == 0)
            return;
        pr->f4875f0();
        eng_dbg_free(pr, eng_dbg_file, 0x3eb, 0);
        prog = 0;
        ((E2Bu *)&g_584ae8)->f504c30();
        return;
    }
    if (prog)
        prog->f487650(a);
}
