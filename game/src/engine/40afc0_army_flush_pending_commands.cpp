#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#include "../../include/lom/lp64.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
struct __attribute__((aligned(8))) G1BEnt {
    char p00[0x28];
    char lom_gap_0[40]; short f28;
    char p2a[0x96];
    char lom_gap_1[144]; char fc0;
    char fc1;
    short fc2;
};
struct G1BTab {
    G1BEnt *f4fbed0(LOM_VPI) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
extern G1BTab map_entity_table;
struct G1BMsg {
    char cls;
    char sub;
    short n;
    short e[60];
};
struct G1BT {
    void f40aeb0(G1BMsg *) __asm__("__lom_abi_3d8556b8aa");
    void army_flush_pending_commands();
};
void G1BT::army_flush_pending_commands()
{
    G1BMsg m;
    memset(&m, 0, sizeof(m));
    m.n = 0;
    int again;
    do {
        again = 0;
        for (G1BEnt *e = map_entity_table.f4fbed0(0); e != 0; e = map_entity_table.f4fbed0(LOM_PARG(e))) {
            if (e->fc0 != 0) {
                if (m.n == 0 || (m.cls == e->fc0 && m.sub == e->fc1)) {
                    m.cls = e->fc0;
                    m.sub = e->fc1;
                    m.e[m.n * 2] = e->f28;
                    m.e[m.n * 2 + 1] = e->fc2;
                    m.n++;
                    e->fc0 = 0;
                    if (m.n == 0x1e) {
                        again = 1;
                        break;
                    }
                } else
                    again = 1;
            }
        }
        if (m.n != 0) {
            f40aeb0(&m);
            m.n = 0;
        }
    } while (again);
}
