#include "../../include/lom/unit.h"
static const int lom_cn0[] = {8};
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"

int G2BA::f4384c0(int idx, int limit, int pos, int *out)
{
    int *e = ai_cand_list_selected_get(idx);
    int n = 0;
    int j;
    int k = limit - f48 + 1;
    for (j = f4c; j < cnt && k >= 1; j++) {
        if (e[3] > data[j * 4 + 3]) {
            n++;
            k--;
        }
    }
    int d = n - e[2];
    if (pos + d < 0)
        return 0;
    *out = d;
    for (j = idx + 1; j < f48; j++)
        lom_cst(lom_cnw(lom_cn0, 1, (char *)&(ord[j - 1]) - (char *)(ord) + 16), &(ord[j - 1]),  (ord[j]));
    f48--;
    k = limit - f48;
    for (j = f4c; j < cnt && k >= 1; j++) {
        if (e[3] > data[j * 4 + 3]) {
            ord[f48] = j;
            f48++;
            f4c = j + 1;
            k--;
        }
    }
    return 1;
}
