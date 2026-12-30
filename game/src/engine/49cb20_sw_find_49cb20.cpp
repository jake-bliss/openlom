#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Sw::f49cb20(int *ox, int *oy, int key, int idx)
{
    G6Fr *f;
    if (idx >= 0) {
        f = (G6Fr *)((G6Mp *)sk.src)->imp_seq_get_frame(a4, f49dcf0(a10, a14), idx, &idx);
    } else {
        f = a1c;
        idx = lom_cld(8, &(a28));
    }
    if (f == 0 || lom_cld(8, (int *)sk.src) == 0)
        return 0;
    if (key == 0) {
        int v[2];
        f49cc80(v);
        *ox = v[0];
        *oy = v[1];
        return 1;
    }
    short *p = 0;
    int n = f->n;
    int k = 1;
    G6Fe *e = f->ents;
    if (n > 1) {
        for (; k < n; k++) {
            if ((unsigned short)key == e[k].key) {
                p = &e[k].x;
                break;
            }
        }
    }
    if (p == 0)
        return 0;
    int x = p[0];
    if (idx & 1)
        x = -x;
    *ox = x;
    *oy = p[1];
    return 1;
}
