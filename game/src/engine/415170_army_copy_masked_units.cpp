#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
struct B3 {
    int d[3];
};
struct ArmyU : ArmyUnit {
    void army_copy_masked_units(ArmyU *d, unsigned mask);
};
#define CP(o) PF(d, int, o) = PF(this, int, o)
#define CB(o) PF(d, char, o) = PF(this, char, o)
void ArmyU::army_copy_masked_units(ArmyU *d, unsigned mask)
{
    int n = 0;
    *(Blk44 *)d = *(Blk44 *)this;
    lom_cst(8, &(d->f2c),  (0));
    lom_cst(8, &(PF(d, int, 136)),  ((lom_cld(8, &PF(this, int, 136)))));
    lom_cst(8, &(d->owner),  ((lom_cld(8, &owner))));
    lom_cst(8, &(d->unit_count),  ((lom_cld(8, &unit_count))));
    lom_cst(8, &(d->f50),  ((lom_cld(8, &f50))));
    lom_cst(8, &(d->f54),  ((lom_cld(8, &f54))));
    lom_cst(8, &(PF(d, int, 176)),  ((lom_cld(8, &PF(this, int, 176)))));
    d->f5c = f5c;
    d->f60 = f60;
    d->f64 = f64;
    *(Blk58 *)((char *)d + (200)) = *(Blk58 *)((char *)this + (200));
    PF(d, int, 376) = PF(this, int, 376);
    int c;
    for (c = 0; c < 15; c++)
        d->slots[c] = slots[c];
    lom_cst(8, &(d->f538),  ((lom_cld(8, &f538))));
    d->f53c = f53c;
    d->f540 = f540;
    d->f544 = f544;
    d->f548 = f548;
    d->f54c = f54c;
    d->f550 = f550;
    d->f554 = f554;
    d->f558 = f558;
    __builtin_memcpy((char *)d + (2224), (char *)this + (2224), (24));
    memcpy((char *)d + (2248), (char *)this + (2248), (72));
    lom_cst(8, &(d->f58c),  ((lom_cld(8, &f58c))));
    d->f590 = f590;
    d->f594 = f594;
    lom_cst(8, &(d->f598),  ((lom_cld(8, &f598))));
    d->f59c = f59c;
    d->f5a0 = f5a0;
    d->f5a4 = f5a4;
    d->f5a8 = f5a8;
    d->f5ac = f5ac;
    lom_cst(8, &(d->f5b0),  ((lom_cld(8, &f5b0))));
    d->f5b4 = f5b4;
    d->f5b8 = f5b8;
    d->f5bc = f5bc;
    d->f5c0 = f5c0;
    d->f5c4 = f5c4;
    d->f5c8 = f5c8;
    PF(d, int, 2400) = PF(this, int, 2400);
    d->f5d0 = f5d0;
    d->f5d4 = f5d4;
    d->f5d8 = f5d8;
    int cnt = unit_count;
    int i = 0;
    if (cnt > 0) {
        do {
            if ((1 << i) & mask)
                n++;
            i++;
        } while (i < cnt);
    }
    if (n == cnt)
        return;
    lom_cst(8, &(d->unit_count),  (0));
    if (n == 0) {
        lom_cst(8, &(d->f54),  (0));
        return;
    }
    if (unit_count > 0) {
        int k = 0;
        Slot4c *q = &slots[0];
        do {
            if (mask & (1 << k)) {
                d->slots[d->unit_count] = *q;
                d->unit_count++;
            }
            k++;
            q++;
        } while (k < unit_count);
    }
    ((ArmyUnit *)d)->army_eval_strength();
}
