#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Zz::f4b1260(int *p, int x, int y)
{
    G7AE *e = (G7AE *)((G7Cmb *)&g_state)->f485080(p[0], 0x2f);
    if (e == 0) return 0;
    ArmyC ar;
    G7AC &a = *(G7AC *)&ar;
    e->f415170(&ar, p[2]);
    int loc = f4a51c0(x, y);
    if (a.f420890(loc) == 0) {
        a.f4117f0(0);
        return 0;
    }
    if (army_compute_path(&ar, p) == 0) {
        a.f4117f0(0);
        return 0;
    }
    p[3] = c0;
    for (int i = 0; i < p[3]; i++)
        *((char *)p + i + 0x24) = (char)f4b13a0(i);
    a.f4117f0(0);
    return 1;
}
