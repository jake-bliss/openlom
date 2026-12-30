#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
extern int g_5aea2c;
struct D1Ar : ArmyC {
    void f4117f0(unsigned fl) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
};
struct D1En : G4CEn {
    void f415170(ArmyC *a, int v) __asm__("__ZN5ArmyU22army_copy_masked_unitsEPS_j");
};
void G4CLQ::f47c370(void *pv)
{
    int *p = (int *)pv;
    ArmyC army;
    int i = 0;
    D1En *e = (D1En *)g_5aa12c.f485080(p[0], 0x6f);
    if (e != 0 && e->f1c == p[4]) {
        int a = p[4];
        int b = p[5];
        if ((PF(e, unsigned, 168) & 0x100000) == 0 || map_get()->map_path_make_straight_moves(e, e->f1c, b, &p[9], &p[3]) == 0) {
            e->f415170(&army, p[2]);
            int ok = map_get()->army_compute_path(&army, p);
            ((D1Ar *)&army)->f4117f0(0);
            if (ok == 0) {
                p[3] = 0;
            } else {
                p[3] = map_get()->fc0;
                if (p[3] >= g_5aea2c)
                    p[3] = 0;
                int n = p[3];
                for (i = 0; i < n; i++)
                    ((char *)p)[0x24 + i] = map_get()->f4b13a0(i);
            }
        }
        path_job_push_result(p);
    }
}
