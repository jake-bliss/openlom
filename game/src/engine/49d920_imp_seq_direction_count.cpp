#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6TB(p) (((G6ImpEnt *)(p))->tb)
#else
#define G6TB(p) ((p)->tb)
#endif
int G6Mp::imp_seq_direction_count(int idx)
{
    if (map) {
        if (idx < 0 || idx >= n)
            return 0;
        idx = map[idx];
    }
    if (o == 0)
        return 0;
    G6Tb *tb = G6TB(o);
    if (tb == 0)
        return 0;
    if (idx < 0 || idx >= tb->cnt)
        return 0;
    unsigned char *r = (unsigned char *)&tb->recs[idx & 0xffff];
    if (r[1] & 0x80)
        return r[0xb] * 2 - 2;
    return r[0xb];
}
