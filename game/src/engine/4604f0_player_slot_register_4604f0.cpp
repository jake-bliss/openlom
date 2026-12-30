#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G3BTbl { Entity *f4fbe60(Entity *, int) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei"); };
struct __attribute__((aligned(8))) G3BGs {
    char p0[0x4848];
    char lom_gap_0[11152]; G3BTbl tbl;
    char p4849[0x2306c - 0x4849];
    char lom_gap_1[14228]; short b[10];
    short a[10];
    void player_slot_register_4604f0();
};
void G3BGs::player_slot_register_4604f0()
{
    int n = 0; int prev = -1;
    for (Entity *e = tbl.f4fbe60(0, 1); e; e = tbl.f4fbe60(e, 1)) {
        int v;
        if ((e->flags & 0x60) == 0 || (v = (lom_cld(8, &PF(e, int, 168)))) < 0) continue;
        n++;
        if (n < 2 || prev == v) {
            int slot = -1; int i;
            for (i = 0; i < 10; i++) {
                if (a[i] == v) { slot = -1; break; }
                if (slot < 0 && a[i] < 0) slot = i;
            }
            if (slot >= 0) { a[slot] = v; b[slot] = 0; }
        }
        prev = v;
    }
}
