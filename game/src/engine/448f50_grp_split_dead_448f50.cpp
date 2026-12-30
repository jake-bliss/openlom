#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g5cd2ec.h"
struct __attribute__((aligned(8))) G2eDef {
    char p[0x1c];
    char lom_gap_0[28]; int cls;
};
struct G2eVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};
struct __attribute__((aligned(8))) G2eM {
    int id;
    char lom_gap_0[4]; int b[2];
    char lom_gap_1[4]; int v;
    char r[0x4c - 0x10];
char lom_gap_2[36]; };
struct __attribute__((aligned(8))) G2eG {
    char p[0x4c];
    char lom_gap_0[76]; int cnt;
    char lom_gap_1[4]; char q[0xc4 - 0x50];
    char lom_gap_2[108]; G2eM m[1];
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    void army_teleport(int a) __asm__("__ZN8G1CArmyC13army_teleportEi");
    int f414e50(int mask, int *out) __asm__("__ZN5ArmyT16army_split_unitsEjPi");
};
struct G2eU {
    char p[0x48];
    char lom_gap_0[72]; G2eG *grp;
    void grp_split_dead_448f50(int a);
};
struct G2eSt {
    G2eG *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
};
extern G2eSt g_5aa12c;
void G2eU::grp_split_dead_448f50(int a)
{LOM_UNSHIFTED("src/eng/448f50_grp_split_dead_448f50.cpp: view unknown step: P:122913@72 + 0xc4 as T:G2eM@src/eng/448f50_grp_split_dead_448f50.cpp");
    if (a < 0)
        return;
    int mask = 0;
    int n = 0;
    if (grp != 0 && grp->cnt > 0) {
        for (int i = 0; i < grp->cnt; i++) {
            G2eM *m = &grp->m[i];
            int id = m->id;
            G2eDef *df;
            if (id < 0 || id >= g_5cd2ec.n || g_5cd2ec.d == 0)
                df = 0;
            else
                df = (G2eDef *)(g_5cd2ec.d + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0));
            if (df != 0 && df->cls == 7 && (((char *)m)[(64)] & 1) == 0) {
                m->v = 0;
                mask |= 1 << i;
                n++;
            }
        }
    }
    if (n <= 0)
        return;
    G2eG *g = grp;
    if (n > g->cnt)
        return;
    G2eG *u;
    if (n == g->cnt) {
        u = g;
        grp = 0;
    } else {
        int id;
        if (g->f414e50(~mask, &id) == 0)
            return;
        u = g_5aa12c.f482ac0(id, 0);
        ((G2eVt *)u)->v11();
        u->f420630();
        if (u == 0)
            return;
    }
    u->army_teleport(a);
}
