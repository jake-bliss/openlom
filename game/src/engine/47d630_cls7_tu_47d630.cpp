#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g7tr3.h"
struct H47d630 {
    int h(int a) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
};
struct T47d630 {
    char p[0x88];
    char lom_gap_0[80]; G7Tr3 s88;
    char q[0xb8 - 0x8c];
    char lom_gap_1[51]; H47d630 *b8;
    int g(int a) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void cls7_tu_47d630(int a);
};
void T47d630::cls7_tu_47d630(int a)
{
    if (b8 != 0) {
        if (s88.mount_sprites_any())
            b8->h(g(a));
        else
            b8->h(a);
    }
}
