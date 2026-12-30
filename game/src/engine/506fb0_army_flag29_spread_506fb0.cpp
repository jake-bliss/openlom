#include "../../include/lom/unit.h"
struct G11Ha;
struct G11Hn {
    int pad0;
    char lom_gap_0[4]; int cls;
    char lom_gap_1[4]; char p08[0x44 - 8];
    char lom_gap_2[60]; G11Ha *link;
    int owner;
    int army_roll_stealth_detect(G11Hn *o, int x);
};
struct G11Ha {
    int pad0;
    char lom_gap_0[4]; int cls;
    char lom_gap_1[4]; char p08[0x44 - 8];
    char lom_gap_2[60]; G11Ha *link;
    int owner;
    char lom_gap_3[4]; char p4c[0x5cc - 0x4c];
    char lom_gap_4[840]; unsigned mask;
    char b5d0;
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int army_roll_stealth_detect(G11Ha *o, int x) __asm__("__ZN6S12Tsp24army_roll_stealth_detectEPS_i");
    void army_flag29_spread_506fb0(int x);
};
struct G11He {
    G11Ha *f4f6000(int i) __asm__("__ZN11EntityTable3getEi");
};
extern int map_entity_high_index;
extern int g_5ae998;
extern G11He map_entity_table;
void G11Ha::army_flag29_spread_506fb0(int x)
{
    char seen[16];
    unsigned m = mask;
    int k = 0;
    do {
        seen[k] = 0;
        if ((m & 1 << k) == 0)
            seen[k] = 1;
        k++;
    } while (k < 16);
    int hi = map_entity_high_index;
    for (int i = g_5ae998; i <= hi; i++) {
        G11Ha *a = map_entity_table.f4f6000(i);
        if (a != 0) {
            G11Ha *t;
            int c = a->cls;
            if (c == 0)
                t = a;
            else if (c == 2)
                t = (G11Ha *)lom_cld(8, &(a->owner));
            else if (c == 3)
                t = a->link;
            else
                t = 0;
            a = t;
            if (a != 0 && a->owner != owner && a != this && seen[a->owner] == 0 && a->army_roll_stealth_detect(this, x) != 0) {
                mask &= ~(1 << a->owner);
                seen[a->owner] = 1;
                if (f420580() != 0)
                    b5d0 = 1;
            }
        }
    }
}
