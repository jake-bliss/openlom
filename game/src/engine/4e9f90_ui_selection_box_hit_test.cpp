#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lt::ui_selection_box_hit_test(int x, int y)
{
    int dy = y - n21c;
    int dx = x - n218;
    G6Pl4 *p = imp_table.graphic_get_doodad(a4);
    if (p == 0)
        p = imp_table.graphic_get_doodad(a8);
    int w;
    if (p == 0)
        w = 0;
    else
        w = p->d;
    int k = 0;
    volatile int pad = 0;
    if (n20c < 1)
        return -1;
    G9Rc *c = r;
    int h = w;
    while (1) {
        if (p == 0) {
            G6Pl4 *q = imp_table.graphic_get_doodad(c->x8);
            if (q == 0) {
                w = 0;
                h = 0;
            } else {
                w = q->d;
                h = w;
            }
        }
        if (c->x0 <= dx && c->x4 <= dy && c->x0 + w >= dx && c->x4 + h >= dy)
            break;
        k++;
        c++;
        if (n20c <= k)
            return -1;
    }
    return k;
}
