#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap13.h"

struct G11Rc {
    int a, b, c, d;
};
struct G11Cl {
    short s[4];
};
struct G11Gr {
    char pad[0x22c];
    char lom_gap_0[12]; int ox[9];
    int oy[9];
    char pad2[0x202ac - 0x274];
    char lom_gap_1[32]; G11Cl **rows;
    int boxoff_518a50(int x, int y, G11Rc r);
};
int G11Gr::boxoff_518a50(int x, int y, G11Rc r)
{
    if (rows[y][x + 1].s[1] <= r.d && rows[y + 1][x].s[1] >= r.b && rows[y + 1][x + 1].s[0] >= r.a && rows[y][x].s[0] <= r.c)
        return 8;
    for (int i = 0; i < 8; i++) {
        if (rows[y][x + 1].s[1] + oy[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(i) * 4) - 604) / 4)] <= r.d && rows[y + 1][x].s[1] + oy[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(i) * 4) - 604) / 4)] >= r.b && rows[y + 1][x + 1].s[0] + ox[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(i) * 4) - 568) / 4)] >= r.a && rows[y][x].s[0] + ox[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(i) * 4) - 568) / 4)] <= r.c)
            return i;
    }
    return -1;
}
