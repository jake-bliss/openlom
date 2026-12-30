extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
int G5Gs::send_move_army_packet(int id, int p2, int x, int y, int fl)
{
    G5Pkt m;
    struct { G5Blk60 b; int pad[2]; } bb;
    ((G5PktInit *)&m)->f48cc70(0xd);
    G5EntQ *e = (G5EntQ *)find(id, 0);
    if (e == 0)
        return 0;
    if (e->f420580() == 0 && (e->flags & 0x12) != 0)
        return 0;
    e->flags |= 2;
    m.w15 = id;
    m.w1d = p2;
    m.w29 = map.loc_index(x, y);
    m.w19 = -1;
    m.w31 = -1;
    m.w25 = lom_cld(8, &(e->location));
    unsigned now = GetTickCount();
    *(G5Blk59 *)&bb.b = *(G5Blk59 *)&m.w15;
    bb.b.d[59] = 0;
    if (((G5MapMv *)&map)->f4b1260(&bb.b, x, y) == 0) {
        g_5834d8++;
        if (now - g_5834d4 < 100 || g_5834d8 > 3)
            g_5834d8 = 0;
        g_5834d4 = GetTickCount();
        OutputDebugStringA("FindMove failed\r\n");
        MessageBeep(0x30);
        lom_cst(8, &(e->flags),  ((e->flags & ~2u) | 0x80));
        return 0;
    }
    g_5834d8 = 0;
    e->flags &= ~0x80u;
    m.w2d = fl ? 0x40 : 0;
    return ((G5Gs *)this)->f480850(&m);
}
