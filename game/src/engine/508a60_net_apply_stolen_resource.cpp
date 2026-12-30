#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11Cell {
    char p[0x1d84];
    int f5080d0(int row, int v, int col) __asm__("__ZN6G11Gr226player_add_stolen_resourceEiii");
char lom_gap_0[828]; };
extern G11Cell player_table[16];
int __stdcall net_apply_stolen_resource(int *m)
{
    int i = m[0];
    G11Cell *c = (i < 0 || i >= 16) ? 0 : &player_table[i];
    if (c != 0) {
        c->f5080d0((LOM_UNSHIFTED("src/eng/508a60_net_apply_stolen_resource.cpp:11: []: object of unknown layout"), m[1]), (LOM_UNSHIFTED("src/eng/508a60_net_apply_stolen_resource.cpp:11: []: object of unknown layout"), m[2]), (LOM_UNSHIFTED("src/eng/508a60_net_apply_stolen_resource.cpp:11: []: object of unknown layout"), m[3]));
        return 1;
    }
    return 0;
}
