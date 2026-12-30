#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
#define SL(o) (*(int *)((char *)slots + idx * 0x30 + (o)))
int J1TabD::container_slot_press(int idx, int a, int b)
{
    if (idx < 0 || idx >= cnt || !slots)
        return 0;
    int one = 1;
    if (SL(0x28) < one)
        return 0;
    unsigned fl = SL(0x14);
    if (fl & 1)
        return 0;
    if (fl & 0x20) {
        container_drag_state = one;
        f38 = idx;
        f46d3c0((J1Req46cf70 *)((char *)slots + idx * 0x30 + 0x1c), idx, idx);
        f48 = one;
        return one;
    }
    f38 = idx;
    *(J1Req46cf70 *)&f28 = *(J1Req46cf70 *)((char *)slots + idx * 0x30 + 0x1c);
    container_drag_press_time = GetTickCount();
    container_drag_press_x = a;
    container_drag_press_y = b;
    container_drag_state = 0;
    char *e = (char *)slots + idx * 0x30;
    int v38;
    if (e[0x14] & 4) {
        v38 = f34;
    } else {
        v38 = one;
        f34 = one;
    }
    if (((char *)slots + idx * 0x30)[0x14] & 2) {
        *(int *)(e + 0x28) -= v38;
        f48 = one;
    }
    G3SResB *r = imp_table.graphic_slot_at(f28);
    if (r) {
        J1Ob492de0 *o = ((J1Pool492de0 *)&imp_table)->f492de0(p8);
        int v10 = ((f44 & 1) && o) ? o->f8 : 0;
        int rc[4];
        int *ee = (int *)((char *)slots + idx * 0x30);
        r->graphic_bounds(rc, ee[0], ee[1]);
        int r2[4];
        r2[0] = rc[0];
        r2[1] = rc[1];
        r2[2] = rc[2];
        r2[3] = rc[3];
        int w, h;
        if (r->kind == 0xf) {
            int *ee2 = (int *)((char *)slots + idx * 0x30);
            r->sub->crop_rect(rc, ee2[0], ee2[1]);
            w = rc[2] - rc[0] + 1;
            h = rc[3] - rc[1] + 1;
        } else {
            w = r->graphic_width();
            h = r->graphic_height();
        }
        int *s = (int *)((char *)slots + idx * 0x30);
        int x = f3c - (w >> 1) + (s[2] >> 1) - a - rc[0] + r2[0] + s[0];
        int y = f40 - ((v10 + h) >> 1) + (s[3] >> 1) - b - rc[1] + r2[1] + s[1];
#ifdef __LP64__
        g_5a9e04.f472700(0, x, y);
        *(void **)&g_5a9e04 = this;
#else
        g_5a9e04.f472700((int)this, x, y);
#endif
    }
    f46d3c0((J1Req46cf70 *)&f28, f38, -v38);
    return one;
}
