#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
extern char g_5a7a5c[], g_5a7ad8[], g_584cc0[], shared_string_buffer[], g_55cba0[], g_584ca8[], g_5a7a80[], g_5a79f0[], g_5a7a24[], dirty_rect_test_flags[], win_back_surface[];
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_sl_calls, lom_sl_on = -1, lom_sl_v3;
#endif
struct __attribute__((aligned(8))) G7LkS {
#if 0
    long ok;
    int p04;
    int mode;
    char p0c[0x30 - 0x10];
#else
    int ok;
    char lom_gap_0[4]; int p04;
    char lom_gap_1[4]; int mode;
    char lom_gap_2[4]; char p0c[0x20 - 0xc];
#endif
    G7LkS *f4950c0(SurfArg surf) __asm__("__ZN4G6PlC1EP5G6Dds");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    G7LkS(SurfArg surf) { f4950c0(surf); }
    ~G7LkS();
char lom_gap_3[20]; };
inline G7LkS::~G7LkS()
{
    surface_memory_bytes -= 0x20;
    surface_free();
}
void G7ZSl::sprite_zorder_draw_all(int a)
{
    #ifdef __LP64__
    if (lom_sl_on < 0) lom_sl_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_sl_on && ++lom_sl_calls % 60 == 1) lom_log(1, "trace_sl 4a6a10 call=%d n=%d v3_prev=%d off=%d", lom_sl_calls, n, lom_sl_v3, *(int *)((char *)&g_state + 30692));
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
    ((G7Sc *)g_5a7a5c)->f476e10(&g_5a7a14);
    *(int *)g_5a7ad8 = a != 0 ? 0 : 2;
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
                            if (lom_sl_on && lom_sl_calls % 60 == 1 && lom_sl_v3 <= 8) { long *q = (long *)sp; lom_log(1, "trace_sp i=%d vt=%lx L: %lx %lx %lx %lx %lx %lx %lx %lx %lx %lx", j, q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[8], q[9], q[10]); }
#endif
                            sp->v5(sp->fc, sp->f10, -1);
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
    int k = 0;
    if (0 < cnt) {
        do {
            if (k < 0 || k >= n) {
                OutputDebugStringA("GetSpriteInZOrder: invalid index\r\n");
                sp = 0;
            } else {
                sp = arr[k];
            }
            if (sp != 0 && (sp->fl34 & 1) == 0)
                lom_cst(8, &(sp->f14),  (1000));
            k++;
        } while (k < cnt);
    }
    if (*(int **)g_584cc0 != 0) {
        if (**(unsigned **)g_584cc0 > 0)
            f53a090((char *)shared_string_buffer, (const char *)g_55cba0);
        int q = 0;
        if (0 < *(int *)g_584ca8) {
            int o = 0;
            do {
                char *r = *(char **)g_584cc0 + ((lom_ix(o) - 0) / 88 * 96 + 0);
                if ((*r & 2) != 0)
                    ((G7El *)r)->bolt_render();
                q++;
                o += 0x58;
            } while (q < *(int *)g_584ca8);
        }
    }
    ((G7Sc *)g_5a7a80)->f476e10((void *)g_5a79f0);
    int cn = *(int *)&g_5a7a14;
    int si = 0;
    if (0 < cn) {
        int o2 = 0;
        do {
            G7Rect *rr;
            if (o2 < 0 || si >= *(int *)&g_5a7a14)
                rr = 0;
            else
                rr = (G7Rect *)(*(char **)g_5a7a24 + o2);
            ((G7Sc *)g_5a79f0)->dirty_region_add_rect(*rr);
            si++;
            o2 += 0x10;
        } while (si < cn);
    }
    ((G7Sc *)&g_5a7a14)->f476e10((void *)g_5a7a80);
    *(int *)g_5a7ad8 = 0;
    if ((*(unsigned char *)dirty_rect_test_flags & 1) != 0 && *(int *)&g_5a7a38 != 0) {
        G7LkS lk(*(SurfArg *)win_back_surface);
        ((G7Sm *)&g_5a7a38)->dirty_region_draw_outlines(&lk, 0xffff);
    }
}
