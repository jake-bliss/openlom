#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
int G6Lst::lst_group_into_formation(int idx, int a, int b, int k, unsigned fl)
{
    if (idx < 0 || idx >= 10)
        return 0;
    if (g_5aebd0.formation_set_is_valid(k) == 0)
        return 0;
    if (((G6Iq *)&bk[idx])->f498470() != 0)
        return 0;
    bk[idx].f498440((char)k, a, b);
    G6Nd *nd = bk[idx].head;
    struct { int y; G6Bk *sb; int W; int H; G6Ev pt; } T;
    T.sb = &bk[idx];
    T.W = g_5ae9c4;
    T.H = map_height;
    b = g_5aebd0.p[k]->n;
    int i = 0;
    while (nd && i < b) {
        nd->c8 = (unsigned char)i;
        G6It *it = nd->it;
        if (g_5aebd0.p[k]->formation_get_point(&T.pt, i)) {
            int x = T.pt.a;
            T.y = T.pt.b;
            f45a360(&x, &T.y, T.sb->a4);
            int col = a % g_5ae9c4 + x;
            int row = a / g_5ae9c4 - T.y;
            if (col < 0)
                col = 0;
            else if (col >= T.W)
                col = T.W - 1;
            if (row < 0)
                row = 0;
            else if (row >= T.H)
                row = T.H - 1;
            int r = g_5ae958.f4a51c0(col, row);
            if ((fl & 0x800) == 0)
                g_5aa12c.f4052d0(it->f28, 0xc, -1, r, fl);
        }
        nd = nd->next;
        i++;
    }
    return 1;
}
