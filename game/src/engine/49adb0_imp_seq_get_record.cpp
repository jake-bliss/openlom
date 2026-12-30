#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6TB(p) (((G6ImpEnt *)(p))->tb)
#else
#define G6TB(p) ((p)->tb)
#endif
G6Rr *G6Mp::imp_seq_get_record(int idx)
{
    if (o == 0)
        return 0;
    if (G6TB(o) == 0)
        return 0;
    if (map) {
        if (idx < 0 || idx >= n)
            return 0;
        idx = map[idx];
    }
    if (idx < 0 || idx >= G6TB(o)->cnt)
        return 0;
    return &G6TB(o)->recs[(unsigned short)idx];
}
