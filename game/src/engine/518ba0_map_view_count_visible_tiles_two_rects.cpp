#include "../../include/lom/unit.h"
struct G11Rc {
    int a, b, c, d;
};
struct G11Gr {
    char pad[0x220];
#ifdef __LP64__
    char lom_gap_0[8]; int (*fn)(void *, int, int, G11Rc);
#else
    int (G11Gr::*fn)(int, int, G11Rc);
#endif
    char pad2[0x202c0 - 0x224];
    char lom_gap_1[36]; int w;
    int h;
    int map_view_count_visible_tiles_two_rects(G11Rc r, G11Rc s);
};
#ifdef __LP64__
#define VIEW_FN(x, y, r) fn(this, x, y, r)
#else
#define VIEW_FN(x, y, r) (this->*fn)(x, y, r)
#endif
int G11Gr::map_view_count_visible_tiles_two_rects(G11Rc r, G11Rc s)
{
    int n = 0;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (VIEW_FN(x, y, r) != -1 || VIEW_FN(x, y, s) != -1)
                n++;
        }
    }
    return n;
}
