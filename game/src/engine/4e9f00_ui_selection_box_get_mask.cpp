#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
unsigned G9Lt::ui_selection_box_get_mask()
{
    int n = n20c;
    unsigned u = 0;
    n--;
    if (n >= 0) {
        int *p = (int *)((char *)this + n * 0x10 + 0x18);
        n++;
        do {
            u = u << 1;
            if (*p != 0)
                u = u | 1;
            p -= 4;
            n--;
        } while (n != 0);
    }
    return u;
}
