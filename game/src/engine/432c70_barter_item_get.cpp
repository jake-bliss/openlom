#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
void G2aBItem::barter_item_get(int *ty, int *b, int *c, int *d)
{
    *ty = t;
    *c = 0;
    *b = 1;
    *d = 0;
    switch (t) {
    case 1:
    case 2:
    case 3:
    case 4:
        *b = v;
        *c = 0;
        *d = 0;
        break;
    case 5:
        barter_item_revalidate_unit();
        *c = v;
        *d = u;
        break;
    case 10:
        barter_item_revalidate_unit();
        *c = v;
        *d = 0;
        break;
    case 9:
        *c = v;
        break;
    case 6:
        *c = v;
        break;
    case 7:
        *c = v;
        break;
    }
}
