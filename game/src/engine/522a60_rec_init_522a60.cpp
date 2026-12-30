#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,320,344,352,424,432};
#include "../../include/lom/maps/offmap26.h"

#include "../../include/lom/game/core/pools.h"
struct __attribute__((aligned(8))) D2Rc {
    int w[276];
    D2Rc *rec_init();
};
D2Rc *D2Rc::rec_init()
{
    int i;
    g_5d3348 += 1000;
    w[(77)] = 1;
    lom_cst(8, &(w[(10)]),  (0x40000));
    lom_cst(8, &(w[(12)]),  (0));
    for (i = 0; i < 0x1a; i++)
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x290 / 4 + i) * 4) - 0) / 4)] = -1;
    for (i = 0; i < 10; i++)
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x2f8 / 4 + i) * 4) - 0) / 4)] = -1;
    for (i = 0; i < 10; i++)
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x324 / 4 + i) * 4) - 0) / 4)] = -1;
    for (i = 0; i < 10; i++)
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x350 / 4 + i) * 4) - 0) / 4)] = -1;
    w[(225)] = 0;
    w[(236)] = 0;
    w[(247)] = 0;
    for (i = 0; i < 0x15; i++)
        lom_cst(lom_cnw(lom_cn0, 24, (char *)&(w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x84 / 4 + i) * 4) - 0) / 4)]) - (char *)(w) + 0), &(w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x84 / 4 + i) * 4) - 0) / 4)]),  (0));
    for (i = 0; i < 0x20; i++) {
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x168 / 4 + i) * 4) - 0) / 4)] = 0;
        w[((lom_cm(lom_offmap26_v, lom_offmap26_s, 26, 0 + lom_ix(0x1e8 / 4 + i) * 4) - 0) / 4)] = 1;
    }
    lom_cst(8, &(w[(80)]),  (0));
    lom_cst(8, &(w[(18)]),  (0));
    lom_cst(8, &(w[(86)]),  (0));
    w[(101)] = 0;
    w[(38)] = -1;
    w[(265)] = -1;
    w[(266)] = -1;
    w[(267)] = -1;
    w[(268)] = -1;
    w[(269)] = -1;
    w[(270)] = -1;
    w[(271)] = -1;
    w[(272)] = -1;
    w[(273)] = -1;
    w[(274)] = -1;
    w[(100)] = -1;
    return this;
}
