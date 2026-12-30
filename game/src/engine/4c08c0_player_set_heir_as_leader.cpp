#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define PI lom_iptr
#else
#define PI int
#endif
#ifdef __LP64__
struct G2dRec { lom_iptr vt; int kind; char lom_gap_0[4]; int f8; char lom_gap_1[4]; int fc; char lom_gap_2[4]; int f10; };
int G8Tn::player_set_heir_as_leader(PI u, int idx)
{
    if (u != 0 && idx >= 0 && idx < LOM_UCOUNT(u)) {
        char *s = lom_urow((void *)u, idx);
        if (((G8Rv *)s)->unit_is_heir() != 0) {
            int ui = 0;
            f4bbb70(&idx, &ui);
            if (idx >= 0) {
                void *e = ((G8Gst *)&g_5aa12c)->f485080(idx, 0x2f);
                G2dRec *d = (G2dRec *)*lom_uref(lom_urow(e, ui), 0x14);
                d->f8 = (d->f8 & 0xfffffffe) | 2;
            }
            G2dRec *d = (G2dRec *)*lom_uref(s, 0x14);
            d->f8 = (d->f8 & 0xfffffffd) | 1;
            return 1;
        }
    }
    return 0;
}
#else
int G8Tn::player_set_heir_as_leader(PI u, int idx)
{
    if (u != 0 && idx >= 0 && idx < LOM_UCOUNT(u)) {
        int s = u + idx * 0x4c;
        if (((G8Rv *)(s + 0xc4))->unit_is_heir() != 0) {
#ifdef __LP64__
            int ui = 0;
            f4bbb70(&idx, &ui);
#define UI ui
#else
            f4bbb70(&idx, &u);
#define UI u
#endif
            if (idx >= 0) {
                int *e = ((G8Gst *)&g_5aa12c)->f485080(idx, 0x2f);
                *(unsigned *)(e[UI * 0x13 + 0x36] + 8) = *(unsigned *)(e[UI * 0x13 + 0x36] + 8) & 0xfffffffe;
                *(unsigned *)(e[UI * 0x13 + 0x36] + 8) = *(unsigned *)(e[UI * 0x13 + 0x36] + 8) | 2;
            }
            *(unsigned *)(*(int *)(s + 0xd8) + 8) = *(unsigned *)(*(int *)(s + 0xd8) + 8) & 0xfffffffd;
            *(unsigned *)(*(int *)(s + 0xd8) + 8) = *(unsigned *)(*(int *)(s + 0xd8) + 8) | 1;
            return 1;
        }
    }
    return 0;
}
#endif
