#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct M {
    int a(int, int) __asm__("__ZN3Map20loc_find_id_of_classEii");
    int b(int, int) __asm__("__ZN4MapD12map_adjacentEii");
};
extern M g_5ae958;
struct Self {
    int army_tu_419590(int a, int b, int c, int *o1, int *o2);
    int d(int, int) __asm__("__ZN4Self14army_tu_4208d0Eii");
    M *g() __asm__("__ZN4G9Ct7map_getEv");
};
int Self::army_tu_419590(int a, int b, int c, int *o1, int *o2)
{
    int i, j, x, y;
    for (i = 0; i < 8; i++) {
        x = d(a, i);
        if (x == a || x == b)
            continue;
        if (g_5ae958.a(x, 0) != -1)
            continue;
        for (j = 0; j < 8; j++) {
            y = d(x, j);
            if (y == x || y == b)
                continue;
            if (g_5ae958.a(y, 0) != -1)
                continue;
            if (g()->b(y, c)) {
                *o1 = x;
                *o2 = y;
                return 1;
            }
        }
    }
    return 0;
}
