#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) R {
    char pad[0x104];
    char lom_gap_0[84]; unsigned f104;
    char lom_gap_1[4]; int f108;
};
struct Q {
    R *a() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int b(R *, int, int) __asm__("__ZN4D2Pq13ev_pop_522080EP4D2Poii");
};
struct Self : ArmyA {
    int army_partial_strength(int mask);
};
int Self::army_partial_strength(int mask)
{
    int i, sum = 0;
    for (i = 0; i < unit_count; i++) {
        if (mask & (1 << i)) {
            int val;
            int myid = id;
            Slot4c *s = &slots[i];
            if (s->w[(16)] & 8) {
                s->w[(16)] &= ~8;
                R *r = ((Q *)s)->a();
                if (!r) {
                    s->w[(4)] = 1;
                    val = 1;
                } else {
                    unsigned a = r->f104;
                    volatile int b[2];
                    b[1] = lom_cld(8, &(r->f108));
                    if ((char)a == 6 && !(a & 0x100))
                        val = ((Q *)s)->b(r, myid, i);
                    else {
                        s->w[(4)] = 1;
                        val = 1;
                    }
                }
            } else
                val = s->w[(4)];
            sum += val;
        }
    }
    return sum;
}
