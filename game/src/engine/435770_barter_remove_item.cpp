#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
struct G2aUnpack {
    static int __cdecl f432b30(int packed, int *t, int *b, int *c, int *d) __asm__("__Z18barter_unpack_itemiPiS_S_S_");
};
int G2aBarter::barter_remove_item(int pid, int packed)
{
    int side;
    int b, c;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return 0;
    if (!G2aUnpack::f432b30(packed, &pid, &b, &c, &packed))
        return 0;
    int t = pid;
    if (t == 0)
        return 0;
    int isval = (t >= 1 && t <= 4);
    int i = 0;
    char *q = &it[side * 7].t;
    for (; i < 7; i++, q += 6) {
        G2aBItem *p = (G2aBItem *)(q - 4);
        if (isval && *q == t) {
            if (p->v < b)
                return 0;
            if (p->v == b) {
                p->t = 0;
                return 1;
            }
            p->barter_item_set(t, p->v - b, c, packed);
            return 1;
        }
        if (*q == t && (t != 5 || q[1] == packed)) {
            p->t = 0;
            return 1;
        }
    }
    return 0;
}
