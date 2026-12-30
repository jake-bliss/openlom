#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
static __attribute__((noinline)) unsigned char *g6cell(unsigned char *b, unsigned long i) { return (unsigned char *)&((G6Fr *)b)[i]; }
#define G6CELLP(b, i) g6cell(b, i)
#else
#define G6CELLP(b, i) ((b) + ((i) << 4))
#endif
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6TB(p) (((G6ImpEnt *)(p))->tb)
#else
#define G6TB(p) ((p)->tb)
#endif
unsigned char *G6Mp::imp_seq_get_frame(int idx, int sub, int sub2, int *flip)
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
    G6Sb *s = &r->subs[(unsigned short)sub];
    int m = s->m;
    if ((r->t & 7) == 4 && sub2 >= m)
        sub2 = m * 2 - sub2 - 2;
    if (sub2 < 0 || sub2 >= m)
        return 0;
    unsigned char *c = G6TB(o)->recs[(unsigned short)idx].subs[(unsigned short)sub].cells; c = G6CELLP(c, (unsigned short)sub2);
    if (*c & 1)
        *flip ^= 1;
    return c;
}
