#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) G8Oz {
    char p[0x40];
    G8Oz(void *h) __asm__("__ZN4G6SwC1EP4G6Ho");
    void imp_player_set_imp(void *h) __asm__("__ZN4G6Sw18imp_player_set_impEP4G6Ho");
    void imp_player_set_sequence(int z) __asm__("__ZN4G6Sw23imp_player_set_sequenceEi");
    static void operator delete(void *p) __asm__("__Z15imp_player_freeP5G7Imp");
char lom_gap_0[64]; };
struct G8Hr {
    void *graphic_get_imp(int i) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
int G8Tn::player_set_flag_imp(int a, lom_iptr b, int c, int d)
{
    G2C(int, 5904) = c;
    G2C(int, 5908) = d;
    lom_cst(8, &((*(int *)((char *)this + (88)))),  (a));
    lom_cst(8, &((*(int *)((char *)this + (96)))),  (b));
    f4bb770();
    f4bb660();
    void *h = ((G8Hr *)&imp_table)->graphic_get_imp(G2C(int, 5896));
    if (h == 0)
        return (int)h;
    if (G2C(G8Oz *, 80) == 0)
        G2C(G8Oz *, 80) = new G8Oz(h);
    else
        G2C(G8Oz *, 80)->imp_player_set_imp(h);
    G2C(G8Oz *, 80)->imp_player_set_sequence(0);
    return 1;
}
