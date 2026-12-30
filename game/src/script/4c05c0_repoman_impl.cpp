#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/game/script/ops_w4c4_b.h"
#include "../../include/lom/lp64.h"
#define W4C4F(p, off) (*(int *)((char *)(p) + (off)))
void W4c4Rp::repoBody()
{
    int flag = 0;
    ((W4c4B4bde30 *)this)->f4bde30();
    if (d10 >= 0 && d18 >= 0 && d1c >= 0)
        flag = 1;
    if (flag)
        return;
    W4c4Un *e = (W4c4Un *)((W4c4Lst *)map_entity_table)->f4fbed0(0);
    while (e) {
        W4c4Un *nx = (W4c4Un *)((W4c4Lst *)map_entity_table)->f4fbed0(LOM_PARG(e));
        if (LOM_LINKIDX(e->get_link()) == l15a8 && !e->army_is_prisoner()) {
            int mask = 0;
            W4c4Sl *s = (W4c4Sl *)((char *)e + (384));
#ifdef __LP64__
            for (int i = 0; i < W4C4F(e, 152); i++, s = (W4c4Sl *)lom_slot4c_nextp((char *)s)) {
#else
            for (int i = 0; i < W4C4F(e, 0x4c); i++, s = (W4c4Sl *)((char *)s + 0x4c)) {
#endif
                if (!s->unit_is_leader()) {
                    int o[5];
                    if (s->f522350(W4C4F(e, 80), i, o)) {
                        if ((o[0] < 0 && d10 < 0) || (o[2] < 0 && d18 < 0) ||
                            (o[3] < 0 && d1c < 0)) {
                            mask |= 1 << i;
                            d10 += o[0];
                            d18 += o[2];
                            d1c += o[3];
                            if (d10 >= 0 && d18 >= 0 && d1c >= 0)
                                flag = 1;
                        }
                    }
                    if (flag)
                        break;
                }
            }
            if (mask)
                e->f41e170(mask);
        }
        e = nx;
        if (flag)
            break;
    }
}
