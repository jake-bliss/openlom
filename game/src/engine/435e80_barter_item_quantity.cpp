#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
struct G2aUnpack {
    static int __cdecl f432b30(int packed, int *t, int *b, int *c, int *d) __asm__("__Z18barter_unpack_itemiPiS_S_S_");
};
int G2aBarter::barter_item_quantity(int pid, int packed)
{
    int side;
    int b, d;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return 0;
    if (!G2aUnpack::f432b30(packed, &pid, &b, &packed, &d))
        return 0;
    int t = pid;
    if (t == 0)
        return 0;
    int isval = (t >= 1 && t <= 4);
    int i = 0;
    G2aBItem *p = &it[side * 7];
    for (; i < 7; i++, p++) {
        char c = p->t;
        if (c == t) {
            if (isval)
                return p->v;
            if (packed == p->v) {
                if (t != 5 || d == p->u)
                    return 1;
            }
        }
        if (t == 5 && c == 10 && packed == p->v)
            return 1;
    }
    return 0;
}
