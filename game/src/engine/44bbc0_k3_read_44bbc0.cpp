#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap18.h"

#include "../../include/lom/game/army/pooled_records.h"
int G2dK3::f44bbc0(void *fp)
{
    G2dNode tmp;
    int i = 0;
    int c;
    f44b660(fp);
    if (g_5aa12c < 0x55) {
        for (i = 0; i < 6; i++) {
            if (f5397f0(&cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(i) * 4) - 40) / 4)], 4, 1, fp) != 1)
                return 0;
            if (f5397f0(&c, 4, 1, fp) != 1)
                return 0;
            if (c) {
                do {
                    if (!tmp.unit_effect_load(fp))
                        return 0;
                    f44ba50(&tmp, i);
                } while (--c);
            }
        }
        int k = 0;
        while (k < 6 && cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(k) * 4) - 40) / 4)] >= 1)
            k++;
        ncols = k;
    } else {
        if (f5397f0(&ncols, 4, 1, fp) != 1)
            return 0;
        for (i = 0; i < ncols; i++) {
            if (f5397f0(&cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(i) * 4) - 40) / 4)], 4, 1, fp) != 1)
                return 0;
            if (f5397f0(&c, 4, 1, fp) != 1)
                return 0;
            if (c) {
                do {
                    if (!tmp.unit_effect_load(fp))
                        return 0;
                    f44ba50(&tmp, i);
                } while (--c);
            }
        }
        if (ncols < 6) {
            for (int j = ncols; j < 6; j++) {
                lom_cst(lom_cnw(lom_cn0, 17, (char *)&(cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(j) * 4) - 40) / 4)]) - (char *)(cnt) + 40), &(cnt[((lom_cm(lom_offmap18_v, lom_offmap18_s, 18, 20 + lom_ix(j) * 4) - 40) / 4)]),  (0));
                head[j] = 0;
            }
        }
    }
    return 1;
}
