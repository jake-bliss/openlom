#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6TB(p) (((G6ImpEnt *)(p))->tb)
#else
#define G6TB(p) ((p)->tb)
#endif
G6Sb *G6Mp::imp_seq_get_direction(int idx, int sub, int *flip)
{
    if (o == 0)
        return 0;
    G6Tb *tb = G6TB(o);
    if (tb == 0)
        return 0;
    if (map) {
        if (idx < 0 || idx >= n)
            return 0;
        idx = map[idx];
    }
    if (idx < 0 || idx >= tb->cnt)
        return 0;
    *flip = 0;
    G6Rr *r = &G6TB(o)->recs[(unsigned short)idx];
    if (r->t & 0x8000) {
        int c = r->n;
        if (sub >= c) {
            *flip = 1;
            sub = c * 2 - sub - 2;
        }
    }
    if (sub < 0 || sub >= r->n)
        return 0;
    return &G6TB(o)->recs[(unsigned short)idx].subs[(unsigned short)sub];
}
