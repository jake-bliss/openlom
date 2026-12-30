#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap21.h"

#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) G10Q {
    char p[0x24];
    char lom_gap_0[36]; int a24;
    char lom_gap_1[4]; int a28;
    char lom_gap_2[4]; char p2[0x38 - 0x2c];
    char lom_gap_3[12]; int a38;
    lom_iptr combat_lookup_4f1df0();
};
#ifdef __LP64__
extern "C" lom_iptr lom_428bf0(void *, int) __asm__("__ZN6G1DS1124art_list_find_by_key_altEi");
extern "C" lom_iptr lom_4298a0(void *, int, int *, int *) __asm__("__ZN7G1DTab219world_find_artifactEiPiS0_");
#endif
lom_iptr G10Q::combat_lookup_4f1df0()
{
    if (a38 < 0)
        return 0;
    int *p = ((G8Gst *)&g_5aa12c)->f485080(a24, 0x2f);
    if (p != 0) {
        int i = a28;
        if (i >= 0 && i < p[(38)]) {
#ifdef __LP64__
            lom_iptr r = lom_428bf0(USLOT(p, i), a38);
#else
            int r = ((G10Sl *)(p + i * 0x13 + 0x31))->f428bf0(a38);
#endif
            if (r != 0)
                return r;
        }
    }
    int l4, l8;
#ifdef __LP64__
    return lom_4298a0(&g_5aa12c, a38, &l4, &l8);
#else
    return ((G10Cb *)&g_5aa12c)->f4298a0(a38, &l4, &l8);
#endif
}
