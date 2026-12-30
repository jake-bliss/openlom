#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern int spell_count;
int G8Bs::bitset_read(void *fp)
{
    void *f = fp;
    if (f5397f0(&fp, 4, 1, f) != 1)
        return 0;
    int w = ((int)fp + 0x1f) >> 5;
    if (0 < w) {
        int n = (int)fp;
        if (n < spell_count)
            n = spell_count;
        if (f4bee50(n) == 0)
            return 0;
        if (f5397f0(data, w * 4, 1, f) != 1)
            return 0;
        lom_cst(8, &(cnt),  (spell_count));
    }
    return 1;
}
