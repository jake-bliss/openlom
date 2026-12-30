#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
struct E4Com {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7(int, int, SurfArg, int *, int) = 0;
};
extern E4Com *win_back_surface;
extern SurfArg g_585174;
int E4Vw::view_blit_dirty_rects(E4Rl *rl)
{
    int maxy = 0x17f;
    int cnt, off, n;
    E4Rc r, ra;
    int *p = (int *)this;
    if (g_5a8078[local_player_record_index * 0x100] == 8)
        maxy = 0x1df;
    if (rl == 0 || rl->f0c != 0) {
        ra.b = ((E4Ts *)this)->f1b4;
        ra.a = ((E4Ts *)this)->f1b0;
        ra.d = maxy + ra.b;
        ra.c = ra.a + 0x280;
        win_back_surface->m7(0, 0, g_585174, &ra.a, 0);
    } else {
        if (ui_sort_dirty_rects != 0)
            rl->dirty_region_sort();
        n = rl->n;
        cnt = 0;
        if (0 < n) {
            off = 0;
            do {
                int *it;
                int x1, y1;
                if (off < 0 || cnt >= rl->n)
                    it = 0;
                else
                    it = (int *)((char *)rl->items + off);
                x1 = r.a = it[0];
                y1 = r.b = it[1];
                r.c = it[2];
                r.d = it[3];
                if (r.c > 0x27f)
                    r.c = 0x27f;
                if (maxy < r.d)
                    r.d = maxy;
                if (x1 <= r.c && y1 <= r.d) {
                    if ((debug_step_blit_flags & 1) != 0) {
                        E4Rc q = {x1, y1, r.c, r.d};
                        ((E4Rz *)&g_584ae8)->f4779b0(q, 0xcccc);
                    }
                    r.a += ((E4Ts *)this)->f1b0;
                    r.c += 1 + ((E4Ts *)this)->f1b0;
                    r.b += ((E4Ts *)this)->f1b4;
                    r.d += 1 + ((E4Ts *)this)->f1b4;
                    win_back_surface->m7(x1, y1, g_585174, &r.a, 0);
                }
                cnt++;
                off += 0x10;
            } while (cnt < n);
        }
    }
    return 1;
}
