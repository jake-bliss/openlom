#include "../../include/lom/unit.h"
struct G11Nd {
    char p[0x10];
    char lom_gap_0[16]; unsigned flags;
    G11Nd *next;
};
struct G11Sl {
    G11Nd *head;
    char q[0x4c - 4];
char lom_gap_0[40]; };
struct G11Rec {
    char p[0x4c];
    char lom_gap_0[76]; int n;
    char lom_gap_1[4]; char q[0xe0 - 0x50];
    char lom_gap_2[128]; G11Sl sl[1];
};
struct G11Cb {
    G11Rec *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
};
extern G11Cb g_5aa12c;
struct __attribute__((aligned(8))) G11Own {
    char p[0x48];
    char lom_gap_0[72]; int bit;
    void army_reveal_artifacts_to_player(int id);
};
void G11Own::army_reveal_artifacts_to_player(int id)
{
    G11Rec *r = g_5aa12c.f485080(id, 0x2f);
    if (r != 0) {
        for (int i = 0; i < r->n; i++) {
            for (G11Nd *x = r->sl[i].head; x != 0; x = x->next)
                x->flags |= 1 << (bit + 8);
        }
    }
}
