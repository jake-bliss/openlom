#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int combat_attacker_player;
extern int g_5aa7d0;
struct ArmyT : ArmyA {
    void army_turn_4142e0(int *a, int *b);
};
void ArmyT::army_turn_4142e0(int *a, int *b)
{
    int w, h, k;
    if (owner == combat_attacker_player) {
        k = ( lom_cld ( 8 , & EF(int, 136 ) ));
        if (k == 0 || k == 7) {
            lom_cst(8, &((*(int *)((char *)this + (136)))),  (0));
            w = 0x19;
            h = 0x28;
            *a = w;
            *b = h;
            return;
        }
        if (k == 3 || k == 4) {
            w = 0x16;
            h = 8;
            goto set4;
        }
        if (k == 5 || k == 6) {
            lom_cst(8, &((*(int *)((char *)this + (136)))),  (6));
            w = 0x28;
            h = 0x19;
            *a = w;
            *b = h;
            return;
        }
        lom_cst(8, &((*(int *)((char *)this + (136)))),  (2));
        w = 8;
        h = 0x16;
        *a = w;
        *b = h;
        return;
    }
    k = g_5aa7d0;
    if (k == 0 || k == 7) {
        w = 0x16;
        h = 0x12;
    set4:
        lom_cst(8, &((*(int *)((char *)this + (136)))),  (4));
        *a = w;
        *b = h;
        return;
    }
    if (k == 3 || k == 4) {
        lom_cst(8, &((*(int *)((char *)this + (136)))),  (0));
        w = 0x19;
        h = 0x1e;
        *a = w;
        *b = h;
        return;
    }
    if (k == 5 || k == 6) {
        lom_cst(8, &((*(int *)((char *)this + (136)))),  (2));
        w = 0x11;
        h = 0x16;
        *a = w;
        *b = h;
        return;
    }
    lom_cst(8, &((*(int *)((char *)this + (136)))),  (6));
    w = 0x20;
    h = 0x16;
    *a = w;
    *b = h;
}
