#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) G10Tr {
    char p[8];
    char lom_gap_0[8]; int k8;
};
struct G10Tq { G10Tr *f4efe80(int i) __asm__("__ZN1T12cls4_get_recEi"); };
extern G10Tq spell_table;
extern char player_table[];
struct __attribute__((aligned(8))) G10Ps {
    char p[0x170];
    char lom_gap_0[120]; int k170;
    char lom_gap_1[4]; char q[0x232a4 - 0x174];
    char lom_gap_2[1304]; int cur;
    int lookup_502e40();
};
int G10Ps::lookup_502e40()
{
    G10Tr *r = spell_table.f4efe80(k170);
    if (r)
        return r->k8;
    int res = -1;
    int v = *(int *)((char *)this + (cur << 10) + (145468));
    char *t;
    if (v >= 0 && v < 16)
        t = player_table + ((lom_ix(v * 7556) - 0) / 7556 * 8384 + 0);
    else
        t = 0;
    if (t)
        res = *(int *)(t + (5880));
    return res;
}
