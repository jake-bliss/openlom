#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) D3Slot4317f0 {
    char b[0x4c];
    int f525e80() __asm__("__ZN5G12Sl7f525e80Ev");
    int f42c680() __asm__("__ZN10G1DS42c68024art_list_count_unwieldedEv");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) D3Army4317f0 {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x28 - 0x20];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[0x48 - 0x2c];
    char lom_gap_4[28]; int owner;
    char lom_gap_5[4]; int n;
    char lom_gap_6[4]; char p50[0xc4 - 0x50];
    char lom_gap_7[108]; D3Slot4317f0 slot[1];
};
struct D3Obj4317f0 {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    char p[0x1c - 4];
    char lom_gap_0[24]; int f1c;
};
struct D3List4317f0 {
    D3Army4317f0 *f4fbed0(D3Army4317f0 *a) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
struct D3Ui4317f0 {
    lom_iptr f4298a0(int id, int *a, int *b) __asm__("__ZN7G1DTab219world_find_artifactEiPiS0_");
    D3Obj4317f0 *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    void f429150(int a, int b, int c, int d, int e) __asm__("__ZN5G1DGs22army_transfer_artifactEiiiii");
};
extern D3List4317f0 map_entity_table;
extern Map g_5ae958;
extern D3Ui4317f0 g_5aa12c;
struct D3This4317f0 {
    int a, b;
    int barter_pick_army_4317f0(lom_iptr unused, char *obj, int id);
};
int D3This4317f0::barter_pick_army_4317f0(lom_iptr unused, char *obj, int id)
{
    int local_10, local_4;
    if (!g_5aa12c.f4298a0(id, &local_10, &local_4))
        return 0;
    D3Obj4317f0 *o = g_5aa12c.f485080(local_10, 0x2f);
    int own = *(int *)(obj + (5872));
    if (o->v15() != own) {
        D3Army4317f0 *best = 0;
        bool bVar1 = false, bVar9 = false;
        int bestd = 9999, d20 = 9999, d1c = 9999;
        int bslot = 0, bi;
        for (D3Army4317f0 *a = map_entity_table.f4fbed0(0); a; a = map_entity_table.f4fbed0(a)) {
            if (a->owner != *(int *)(obj + (5872)))
                continue;
            int d;
            if (a->f28 == this->a || a->f28 == this->b)
                d = 0;
            else
                d = g_5ae958.chebyshev(o->f1c, a->f1c);
            if (d >= bestd)
                continue;
            int i = 0;
            bi = -1;
            if (a->n > 0) {
                do {
                    int t = bi;
                    if (a->slot[i].f525e80()) {
                        t = i;
                        if (a->slot[i].f42c680() < 3)
                            break;
                    }
                    bi = t;
                    i++;
                } while (i < a->n);
            }
            if (i < a->n) {
                bVar1 = false;
                bVar9 = false;
                best = a;
                bslot = i;
                bestd = d;
            } else if (!best) {
                bVar9 = bi < 0;
                bslot = bi;
                if (bVar9)
                    bslot = 0;
                bVar1 = true;
                best = a;
                d1c = d;
                if (!bVar9)
                    d20 = d;
            } else if (bVar1) {
                if (bi < 0) {
                    if (d < d1c) {
                        bslot = 0;
                        bVar9 = true;
                        best = a;
                        d1c = d;
                    }
                } else if (d < d20 || bVar9) {
                    bVar9 = false;
                    best = a;
                    bslot = bi;
                    d20 = d;
                }
            }
        }
        if (!best)
            return 0;
        g_5aa12c.f429150(local_10, local_4, best->f28, bslot, id);
    }
    return 1;
}
