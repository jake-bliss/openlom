#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_sl_calls, lom_sl_on = -1, lom_sl_v3;
#endif
void G7ZSl::f4a6850()
{
    #ifdef __LP64__
    if (lom_sl_on < 0) lom_sl_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_sl_on && ++lom_sl_calls % 60 == 1) lom_log(1, "trace_sl 4a6850 call=%d n=%d v3_prev=%d off=%d", lom_sl_calls, n, lom_sl_v3, *(int *)((char *)&g_state + 30692));
    lom_sl_v3 = 0;
#endif
    G7Rect rc;
    int off = *(int *)((char *)&g_state + 30692) >> 1;
    int *row = &g_55ca60[off * 9];
    int fl = g_5878e8;
    int cnt = n;
    int lo, hi;
    rc.a = 0;
    rc.b = 0;
    rc.c = 0x280;
    rc.d = 0x180;
    if (fl != 0) {
        lo = 0;
        hi = 8;
    } else {
        hi = 4;
        lo = 4;
    }
    int i = 0;
    G7ZSp *sp;
    if (0 < cnt) {
        do {
            if (i < 0 || i >= n) {
                OutputDebugStringA("GetSpriteInZOrder: invalid index\r\n");
                sp = 0;
            } else {
                sp = arr[i];
            }
            if (sp != 0)
                sp->fl34 &= 0xfe;
            i++;
        } while (i < cnt);
    }
    if (lo <= hi) {
        int left = hi - lo + 1;
        int *tp = row + lo;
        do {
            int j = 0;
            if (0 < cnt) {
                do {
                    if (j < 0 || j >= n) {
                        OutputDebugStringA("GetSpriteInZOrder: invalid index\r\n");
                        sp = 0;
                    } else {
                        sp = arr[j];
                    }
                    if (sp != 0 && (sp->fl34 & 1) == 0) {
                        int x = sp->fc;
                        int y = sp->f10;
                        lom_cst(8, &(sp->fc),  (g_5878fc[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5798140 + lom_ix(*tp) * 4) - 5831664) / 4)] + x));
                        lom_cst(8, &(sp->f10),  (g_587920[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5798176 + lom_ix(*tp) * 4) - 5831700) / 4)] + y));
                        if (sp->v3(&rc) != 0) {
#ifdef __LP64__
                            lom_sl_v3++;
#endif
                            sp->v17(&g_5a7a14);
                            sp->fl34 |= 1;
                        }
                        lom_cst(8, &(sp->fc),  (x));
                        lom_cst(8, &(sp->f10),  (y));
                    }
                    j++;
                } while (j < cnt);
            }
            tp++;
            left--;
        } while (left != 0);
    }
    int m = g_5a7aa4;
    int k = 0;
    if (0 < m) {
        int o = 0;
        do {
            G7Rect *r;
            if (o < 0 || k >= g_5a7aa4) r = 0;
            else r = (G7Rect *)((char *)g_5a7ab4 + o);
            g_5a7a14.dirty_region_add_rect(*r);
            k++;
            o += 0x10;
        } while (k < m);
    }
}
