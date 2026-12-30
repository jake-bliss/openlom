#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct __attribute__((aligned(8))) D2Bs {
    char p00[0x4c];
    int f415470() __asm__("__ZN5ArmyH17unit_slot_is_boatEv");
    int unit_get_attr_total(int k, int *o) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
char lom_gap_0[44]; };
struct D2Bo : Map {
    unsigned best_slot(unsigned loc, char *o);
};
unsigned D2Bo::best_slot(unsigned loc, char *o)
{
    int id = tile_flags(loc);
    int found = 0;
    int idx = 0;
    int res = 0;
    int i;
    D2Bs *p;
    if (*(int *)(o + (168)) == 0x80000 && *(int *)(o + (152)) > found) {
        p = (D2Bs *)(o + (384));
        i = 0;
        do {
            if (p->f415470() != 0) {
                idx = i;
                break;
            }
            i++;
            p++;
        } while (i < *(int *)(o + (152)));
    }
    ((D2Bs *)(o + (384)) + idx)->unit_get_attr_total(id + 0x6c, &res);
    return res & ((res <= 0) - 1);
}
