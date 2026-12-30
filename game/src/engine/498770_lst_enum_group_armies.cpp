#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
int G6Lst::lst_enum_group_armies(int idx, int a, lom_svpay b, G6Mq *q)
{
    int c = 0;
    if (idx < 0 || idx >= 10)
        return 0;
    if (bk[idx].head != 0) {
        for (G6Nd *n = bk[idx].head; n != 0; n = n->next) {
            int v = n->it->f28;
            if (q->cnt != 0) {
                q->cnt--;
                lom_cst(8, &(q->arr[q->cnt].a),  (1));
                lom_cst(8, &(q->arr[q->cnt].b),  (v));
            } else {
                q->a90 = 3;
                q->f4d4550();
                q->a90 = 0;
                q->aa4 = 0;
            }
            q->f4d05e0(a, b);
            int r = q->f6c;
            q->f6c = q->f70;
            if (r != 0)
                break;
            c++;
        }
    }
    return c;
}
