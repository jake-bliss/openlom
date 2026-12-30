#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Ring::ring_queue_sort(int (*cmp)(char *, char *))
{
    if (ring_queue_count() < 2)
        return;
    int swapped;
    do {
        swapped = 0;
        int h = f5262b0();
        char *a = f4c4cf0();
        char *b = f4c4cf0();
        while (b != 0) {
            if (cmp(a, b) > 0) {
                swapped = 1;
                memcpy(tmp, a, esz);
                memcpy(a, b, esz);
                memcpy(b, tmp, esz);
            }
            a = b;
            b = f4c4cf0();
        }
        ring_queue_set_head(h);
    } while (swapped);
}
