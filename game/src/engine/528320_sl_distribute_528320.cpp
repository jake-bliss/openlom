#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/core/pools.h"
struct D2Sy : G12Sl {
    int sl_distribute(int amt);
};
int D2Sy::sl_distribute(int amt)
{
    int rem;
    int ret;
    int cap;
    int i;
    int ok;
    int *cnt;
    int *p;
    G12Un *u;
    G12UD *ud;
    rem = amt;
    f48 = -1;
    lom_cst(8, &(flags),  (flags | 8));
    ret = 0;
    if (amt < 1)
        return 0;
    unit_get_attr_total(0x2f, &amt);
    u = unit_get_figure_group();
    if (u == 0) {
        rem = f04 + rem;
        f04 = rem;
        if (rem > amt)
            f04 = amt;
        return ret;
    }
    ud = f521e00();
    while (1) {
        do {
            i = 0;
            ok = 1;
            cnt = &u->count;
            if (0 < u->count) {
                do {
                    if (u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)] < amt) {
                        rem--;
                        u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]++;
                        if (rem < 1)
                            goto done;
                    }
                    if (u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)] < amt)
                        ok = 0;
                    i++;
                } while (i < *cnt);
            }
        } while (!ok);
        if (rem < 1 || ud->f120 <= *cnt)
            break;
        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(*cnt) * 4) - 40) / 4)]) - (char *)(u->amt) + 40), &(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(*cnt) * 4) - 40) / 4)]),  (rem));
        if (u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(*cnt) * 4) - 40) / 4)] > amt) {
            lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(*cnt) * 4) - 40) / 4)]) - (char *)(u->amt) + 40), &(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(*cnt) * 4) - 40) / 4)]),  (amt));
            rem -= amt;
        }
        ret = 1;
        *cnt = *cnt + 1;
        if (rem < 1 || ud->f120 <= *cnt)
            break;
    }
done:
    i = 0;
    f04 = 0;
    if (0 < u->count) {
        do {
            if (u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)] > amt)
                lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]) - (char *)(u->amt) + 40), &(u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]),  (amt));
            f04 += u->amt[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)];
            i++;
        } while (i < u->count);
    }
    return ret;
}
