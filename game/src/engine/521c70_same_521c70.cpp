#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g9tmcall.h"
struct G11T3 {
    short a, b, c;
};
struct G11Sm : G9TmCall {
    G11T3 *t;
    int pad;
    int pad1;
    int n;
    char lom_gap_0[4]; char pad2[0x1b8 - 0x10];
    char lom_gap_1[24]; int w1b8;
    int same_521c70(int x, int y);
};
int G11Sm::same_521c70(int x, int y)
{
    if (!w1b8)
        region_map_label_connectivity();
    if (x >= 0 && y >= 0 && x < n && y < n)
        return t[x].b == t[y].b;
    return 0;
}
