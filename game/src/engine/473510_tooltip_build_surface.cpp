#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/tips_text.h"
E1Rc E1Ui::tooltip_build_surface(unsigned a, unsigned b, char *s, int flag)
{
    int i = 0;
    int mw = 0;
    int start = 0;
    int cnt[2];
    cnt[0] = 0;
    E1Rc rc;
    if (*s != 0) {
        char *p = s;
        do {
            if (*p == '\n') {
                int n = font->font_text_width(s + start, i - start);
                if (rc.w < n)
                    rc.w = n;
                cnt[0]++;
                start = (p - s) + 1;
                mw = rc.w;
            }
            i++;
            p++;
        } while (*p != 0);
    }
    int m = font->p4 * 2 + 1;
    if (mw < m)
        mw = m;
    rc.w = mw + 1;
    rc.h = font->h * cnt[0];
    rc.x = 0;
    rc.y = 0;
    pl.surface_allocate(rc.w, rc.h, 1);
    int col;
    if (flag != 0)
        col = pl.f47efd0(5, 5, 5);
    else
        col = pl.f47efd0(fd0, fd4, fd8);
    if (fcc != 0)
        pl.f497270(0, 0, pl.w, pl.h, 0x32);
    else
        pl.f497270(0, 0, pl.w, pl.h, col);
    font->f47f230(&pl, s, &rc.x, 2, -1, 0);
    int c2 = pl.f47efd0(fdc, fe0, fe4);
    pl.f4946d0(rc.x, rc.y, (rc.x - 1) + rc.w, rc.y, c2);
    int xr = (rc.x - 1) + rc.w;
    pl.f4946d0(xr, rc.y, xr, (rc.y - 1) + rc.h, c2);
    int yb = (rc.y - 1) + rc.h;
    pl.f4946d0((rc.x - 1) + rc.w, yb, rc.x, yb, c2);
    yb = (rc.y - 1) + rc.h;
    pl.f4946d0(rc.x, yb, rc.x, rc.y, c2);
    E1P2 *q = tooltip_compute_position(cnt, a, b, rc, flag);
    int t1 = q->a;
    int t2 = q->b;
    pt.a = t1;
    pt.b = t2;
    return E1Rc(rc.x, rc.y, rc.w, rc.h);
}
