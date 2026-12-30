#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/records/G7S12.h"
struct G2rReg {
    G7S12 *f4b0ee0(int id) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern G2rReg g_5cd304;
struct __attribute__((aligned(8))) G2rIds {
    int a[5];
    void ent_refresh5_455320();
char lom_gap_0[20]; };
void G2rIds::ent_refresh5_455320()
{
    G7S12 *e;
    e = g_5cd304.f4b0ee0(a[0]);
    if (e) {
        e->tsprite_tu_50cff0();
        e->tsprite_tu_50cf40();
    }
    e = g_5cd304.f4b0ee0(a[(2)]);
    if (e) {
        e->tsprite_tu_50cff0();
        e->tsprite_tu_50cf40();
    }
    e = g_5cd304.f4b0ee0(a[(4)]);
    if (e) {
        e->tsprite_tu_50cff0();
        e->tsprite_tu_50cf40();
    }
    e = g_5cd304.f4b0ee0(a[(6)]);
    if (e) {
        e->tsprite_tu_50cff0();
        e->tsprite_tu_50cf40();
    }
    e = g_5cd304.f4b0ee0(a[(8)]);
    if (e) {
        e->tsprite_tu_50cff0();
        e->tsprite_tu_50cf40();
    }
}
