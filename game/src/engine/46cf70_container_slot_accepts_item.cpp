#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int J1Tab46cf70::container_slot_accepts_item(int idx, J1Req46cf70 *rq)
{
    J1Slot46cf70 *base = slots;
    J1Slot46cf70 *s = base + idx;
    if (!s->f28 || s->f20 == rq->f4) {
        if (s->f10 & rq->f8) {
            if ((s->f14 & 2) && rq->fc + s->f28 > s->f18)
                return 0;
            return 1;
        }
    }
    return 0;
}
