#include "../../include/lom/unit.h"
struct G2aPk432b30 {
    unsigned lo : 16;
    unsigned mid : 8;
    unsigned hi : 8;
};
int __cdecl barter_unpack_item(int p, int *t, int *b, int *c, int *d)
{
    *t = p >> 24;
    if (*t < 0 || *t >= 12)
        return 0;
    *b = p & 0xffff;
    switch (*t) {
    case 0:
        *c = 0;
        *b = 0;
        *d = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        *c = 0;
        *d = 0;
        break;
    default:
        *c = p & 0xffff;
        *b = 1;
        *d = ((G2aPk432b30 *)&p)->mid;
        break;
    }
    return 1;
}
