#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
int G2aBarter::barter_side_perceived_value(int a, int b)
{
    int sum = 0;
    int s = (a != f8) ? 1 - b : b;
    G2aBItem *p = &it[s * 7];
    for (int i = 0; i < 7; i++) {
        sum += p->f4344a0(this, a, s);
        p++;
    }
    return sum;
}
