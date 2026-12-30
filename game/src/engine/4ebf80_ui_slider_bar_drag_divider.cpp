#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Lo::ui_slider_bar_drag_divider(int a, int b)
{
    int i = id0;
    if (i < 0 || i > n)
        return 0;
    int v;
    if ((flags & 1) != 0)
        v = ia8 - e[i + 1] + b;
    else
        v = ia8 - e[i + 1] + a;
    int d = (int)((double)v / d70 - -0.5);
    if (d == 0)
        return 1;
    int *w2 = &w[0];
    if (d < 0) {
        int sum = 0;
        for (int q = 0; q <= i; q++)
            sum += w2[q];
        int m = -d;
        if (sum < m)
            m = sum;
        w2[i + 1] += m;
        int j = id0;
        if (j >= 0) {
            int *p = &w2[j];
            while (j >= 0) {
                if (m <= *p) {
                    w2[j] -= m;
                    ui_slider_bar_compute_edges();
                    return 1;
                }
                m -= *p;
                *p = 0;
                j--;
                p--;
            }
        }
        ui_slider_bar_compute_edges();
        return 1;
    }
    int sum = 0;
    for (int q = i + 1; q < n + 1; q++)
        sum += w2[q];
    if (d > sum)
        d = sum;
    w2[i] += d;
    int k = id0 + 1;
    if (k < n + 1) {
        int *p = &w2[id0 + 1];
        while (*p < d) {
            d -= *p;
            *p = 0;
            k++;
            p++;
            if (n + 1 <= k) {
                ui_slider_bar_compute_edges();
                return 1;
            }
        }
        w2[k] -= d;
    }
    ui_slider_bar_compute_edges();
    return 1;
}
