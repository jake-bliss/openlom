#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
extern int g_5835e0;
struct G5NetT { int net_computer_slot_by_id(int pl) __asm__("__ZN3G8N23net_computer_slot_by_idEi"); };
struct G5GsAV : GameState { void net_watch_48a0e0(); void f480060(int a) __asm__("__lom_abi_be04570807"); };
void G5GsAV::net_watch_48a0e0()
{
    int pl = *(int *)((char *)this + (166400));
    char *p = (pl >= 0 && pl < 16) ? (char *)this + (32256) + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0) : 0;
    if (*(int *)((char *)&g_584ae8 + (1968)) != 0) {
        if (p == 0) {
            g_5835e0 = 0;
            return;
        }
        if ((*(unsigned char *)(p + (5920)) & 2) == 0) {
            int r;
            int pn = pl + 1;
            if (network_session != 0)
                r = ((G5NetT *)network_session)->net_computer_slot_by_id(pn);
            else
                r = 0;
            if (r == 0)
                *(unsigned *)(p + (5920)) |= 2;
        }
    }
#ifdef __LP64__
    if (p != 0 && (*(unsigned *)(p + (5920)) & 0x10000) != 0)
        lom_dbg_tn("Znw", pl, g_5835e0, chk_51ba70(), *(unsigned *)(p + (5920)));
#endif
    if (p != 0 && (*(unsigned *)(p + (5920)) & 0x10000) != 0 && chk_51ba70() != 0) {
        g_5835e0++;
        if (3 < g_5835e0) {
            *(unsigned *)(p + (5920)) &= 0xfffeffff;
            f480060(*(int *)((char *)this + (166400)));
            return;
        }
        return;
    }
    g_5835e0 = 0;
}
