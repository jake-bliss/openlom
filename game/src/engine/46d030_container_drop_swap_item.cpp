#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/dragobj.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
#define SL(o) (*(int *)((char *)slots + idx * 0x30 + (o)))
int J1TabD::container_drop_swap_item(J1Req46cf70 *rq, int idx)
{
    if (idx < 0 || idx >= cnt || !slots || !rq)
        return 0;
    if (!(SL(0x10) & rq->f8)) {
        OutputDebugStringA("category not allowed\r\n");
        return 0;
    }
    unsigned *fl = (unsigned *)&SL(0x14);
    if ((*(unsigned char *)fl & 2) && SL(0x28) > SL(0x18)) {
        OutputDebugStringA("max qty exceeded\r\n");
        return 0;
    }
    if (container_drag_state != 2) {
        if (LOM_DRAG(g_5a9e04.field000) == LOM_DRAGKEY(this)) {
            if (f38 == idx) {
                int dx = abs(container_drag_current_x - container_drag_press_x);
                int dy = abs(container_drag_current_y - container_drag_press_y);
                unsigned dt = g_583128 - container_drag_press_time;
                if (dt < 1000 && (dx < dy ? dy : dx) < 4)
                    container_drag_state = 1;
                else
                    container_drag_state = 3;
            } else {
                f46ea10((char *)slots + f38 * 0x30 + 0x14, fl);
                *(J1Req46cf70 *)((char *)slots + f38 * 0x30 + 0x1c) = *(J1Req46cf70 *)((char *)slots + idx * 0x30 + 0x1c);
                container_drag_state = 6;
            }
        } else {
            if (SL(0x28) > 0)
                return 0;
            container_drag_state = 5;
        }
    }
    *(J1Req46cf70 *)((char *)slots + idx * 0x30 + 0x1c) = *rq;
    f46d3c0(rq, idx, f38);
    if (LOM_DRAG(g_5a9e04.field000)) {
        ((J1TabD *)LOM_DRAG(g_5a9e04.field000))->f38 = -1;
        ((J1TabD *)LOM_DRAG(g_5a9e04.field000))->f28 = -1;
        ((J1TabD *)LOM_DRAG(g_5a9e04.field000))->f2c = -1;
        ((J1TabD *)LOM_DRAG(g_5a9e04.field000))->f34 = 0;
        g_5a9e04.f472700(0, 0, 0);
    }
    f48 = 1;
    return 1;
}
