#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
extern char g_556000[];
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#define G2A_SLOT_UID(o, u) (*lom_uword(lom_urow((o), (u)), 0x20))
#else
#define G2A_SLOT_UID(o, u) (((G2aSlot4c *)(o))[(u) + 3].f0)
#endif
void G2aBItem::barter_item_revalidate_unit()
{
    if (w < 0)
        return;
    G2aObj *o = g_5aa12c.f485080(v, 0x2f);
    if (o) {
        if (!(u >= 0 && u < o->unit_count && w == G2A_SLOT_UID(o, u)))
            o = 0;
    }
    if (o)
        return;
    int k;
    G2aObj *r = g_5aa12c.f44c0c0(w, &k);
    if (!r) {
        OutputDebugStringA(g_556000);
        t = 0;
        return;
    }
    v = r->f28;
    u = k;
}
