#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Lo::ui_slider_bar_set_segment_widths(int *src)
{
    int i = 0;
    if (0 < n + 1) {
        int *p = w;
        do {
            i++;
            *p = *src;
            src++;
            p++;
        } while (i < n + 1);
    }
    int c = n;
    tot = 0;
    int k = c + 1;
    if (0 < k) {
        int *p = w;
        do {
            int v = *p;
            p++;
            k--;
            tot = tot + v;
        } while (k != 0);
    }
    if ((flags & 1) != 0) {
        d70 = (double)(x10 - o30->e * c) / (double)tot;
        ui_slider_bar_compute_edges();
        return;
    }
    d70 = (double)(xc - o30->d * c) / (double)tot;
    ui_slider_bar_compute_edges();
}
