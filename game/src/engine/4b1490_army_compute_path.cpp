#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Zz::army_compute_path(ArmyC *a, int *p)
{
    ArmyC *a0 = a;
    int *pp = (int *)&a;
    unsigned fl = *(unsigned *)((char *)p + 0xec);
    int *cnt = &c0;
    *pp = *(int *)((char *)p + 0x14);
    int w = ((Entity *)a0)->location;
    *cnt = 0;
    if ((fl & 0xe0) == 0) {
        int i = 0;
        do {
            if (((G7AC *)a0)->f4208d0(*pp, i) != *pp) break;
            i++;
        } while (i < 8);
        if (i == 8) return 0;
    }
    G7Sq *sd = (G7Sq *)((char *)this + (1080));
    if (fl & 8) {
        if (sd->f532460(a0, w, *pp, lom_cld(8, &(*(int *)((char *)this + (304)))), cnt, *(int *)((char *)this + (320)), fl) == 0)
            goto zero;
    } else if (fl & 0x10) {
        if (sd->f532db0(a0, w, pp, lom_cld(8, &(*(int *)((char *)this + (304)))), cnt, *(int *)((char *)this + (320)), fl) == 0)
            goto zero;
        *(int *)((char *)p + 0x14) = *pp;
        return *cnt != 0;
    } else {
        if ((fl & 0xe0) != 0) {
            sd->f533110(a0, p);
            return 1;
        }
        if (sd->f532040(a0, w, *pp, lom_cld(8, &(*(int *)((char *)this + (304)))), cnt, *(int *)((char *)this + (320)), fl) == 0)
            goto zero;
    }
    return *cnt != 0;
zero:
    *cnt = 0;
    return *cnt != 0;
}
