#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"

int G2BQ::f4385d0(int need, int arg2, unsigned flags)
{
    int *e;
    int *best;
    G2BA *bq;
    int bi;
    int i;
    int sum;
    if (flags & 0x1000) {
        if (!b.f4383f0() && !a.f4383f0())
            return 0;
        f4387a0(arg2);
        return 1;
    }
    a.ai_cand_list_sort();
    b.ai_cand_list_sort();
    sum = 0;
    for (i = 0; i < 3; i++) {
        e = a.ai_cand_list_take_next();
        if (!e)
            break;
        sum += e[2];
    }
    for (i = 0; i < 9; i++) {
        e = b.ai_cand_list_take_next();
        if (!e)
            break;
        sum += e[2];
    }
    if (sum < need && !(flags & 0x400))
        return 0;
    if (flags & 0x800) {
        f4387a0(arg2);
        return 1;
    }
    for (;;) {
        best = 0;
        bq = 0;
        bi = -1;
        for (i = 0; i < a.f48; i++) {
            e = a.ai_cand_list_selected_get(i);
            if (sum - e[2] >= need && (!best || e[3] > best[3] || (e[3] == best[3] && e[2] < best[2]))) {
                bi = i;
                bq = &a;
                best = e;
            }
        }
        for (i = 0; i < b.f48; i++) {
            e = b.ai_cand_list_selected_get(i);
            if (sum - e[2] >= need && (!best || e[3] > best[3] || (e[3] == best[3] && e[2] < best[2]))) {
                bi = i;
                bq = &b;
                best = e;
            }
        }
        int d;
        if (best && bq->f4384c0(bi, bq == &a ? 3 : 9, sum - need, &d)) {
            sum += d;
            continue;
        }
        break;
    }
    f4387a0(arg2);
    return 1;
}
