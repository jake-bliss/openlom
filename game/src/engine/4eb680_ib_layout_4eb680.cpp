#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Ib::f4eb680(int dx, int dy)
{
    f150 = dx;
    int cnt = n + 1;
    int mw = 0;
    int mh = 0;
    f154 = dy;
    if (cnt > 0) {
        lom_iptr *p = c;
        int k = cnt;
        do {
            G9Ii *it = (G9Ii *)*p;
            if (it) {
                int w = it->w;
                if (w <= mw)
                    w = mw;
                mw = w;
                int h = it->h;
                if (h <= mh)
                    h = mh;
                mh = h;
            }
            p++;
        } while (--k != 0);
    }
    fcc = 0;
    if (cnt > 0) {
        int *p = a;
        int k = cnt;
        do {
            int v = *p++;
            fcc += v;
        } while (--k != 0);
    }
    G9Ii *sp = LOM_I2P(G9Ii *, f30);
    int tot;
    if (fd4 & 1) {
        int x = ((r.c / 2 + r.a) - sp->w / 2) + dx;
        fac = x;
        fa8 = -(sp->h / 2);
        int t = (x - mh / 2) - 1;
        int k = 0;
        if (cnt > 0) {
            lom_iptr *p = c;
            do {
                if (*p == 0) {
                    g[k] = t;
                    e[k] = 0;
                } else {
                    g[k] = t - ((G9Ii *)*p)->w / 2;
                    e[k] = -(((G9Ii *)*p)->h / 2);
                }
                k++;
                p++;
            } while (k < n + 1);
        }
        tot = r.d - (LOM_I2P(G9Ii *, f30))->h * n;
    } else {
        int y = ((r.d / 2 + r.b) - sp->h / 2) + dy;
        fac = y;
        fa8 = -(sp->w / 2);
        int t = (y - mw / 2) - 1;
        int k = 0;
        if (cnt > 0) {
            lom_iptr *p = c;
            do {
                if (*p == 0) {
                    g[k] = t;
                    e[k] = 0;
                } else {
                    g[k] = t - ((G9Ii *)*p)->h / 2;
                    e[k] = -(((G9Ii *)*p)->w / 2);
                }
                k++;
                p++;
            } while (k < n + 1);
        }
        tot = r.c - (LOM_I2P(G9Ii *, f30))->w * n;
    }
    f70 = (double)tot / (double)fcc;
    ui_slider_bar_compute_edges();
}
