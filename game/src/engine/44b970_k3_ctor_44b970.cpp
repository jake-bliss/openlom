#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/army/pooled_records.h"
#include "../../include/lom/lp64.h"
extern char g_54d600[];
G2dK3::G2dK3()
{
    vt = LOM_P2I(&g_54d600);
    ncols = 0;
    for (int i = 0; i < 6; i++) {
        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(cnt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]) - (char *)(cnt) + 40), &(cnt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]),  (0));
        head[i] = 0;
    }
    lom_cst(8, &(kind),  (3));
}
