#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#define G2A_SLOT_UID(o, u) (*lom_uword(lom_urow((o), (u)), 0x20))
#else
#define G2A_SLOT_UID(o, u) (((G2aSlot4c *)(o))[(u) + 3].f0)
#endif
int G2aBItem::barter_item_set(char ty, int b, int c, int d)
{
#ifdef __LP64__
    { volatile char tyv = ty; ty = tyv; }
#endif
    t = ty;
    w = -1;
    switch (ty) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        v = b;
        return 1;
    case 5: {
        v = c;
        u = d;
        G2aObj *o = g_5aa12c.f485080(v, 0x2f);
        if (o && u >= 0 && u < o->unit_count)
            w = G2A_SLOT_UID(o, u);
        break;
    }
    case 10: {
        v = c;
        u = 0;
        G2aObj *o = g_5aa12c.f485080(v, 0x2f);
        if (o)
            w = G2A_SLOT_UID(o, u);
        break;
    }
    case 7:
    case 8:
        v = c;
        break;
    case 6:
    case 9:
        v = c;
        return 1;
    case 11:
        v = c;
        return 1;
    default:
        return 0;
    }
    return 1;
}
