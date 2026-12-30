#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5PkE { int *f48c2b0() __asm__("__ZN5G5PkF23net_packet_timing_blockEv"); };
struct G5Gs81 : GameState { int chk_event_481e40(int *a); };
int G5Gs81::chk_event_481e40(int *a)
{
    int r = 1;
    char k = (char)a[1];
    if (k != '_' && k != '>' && k != 'P' && k != 'A') {
        if (k == '\x1f' || k == '2') {
            *((char *)a + 7) = 1;
            return r;
        }
        if ((*(int *)((char *)this + (32116)) == 0 && *(int *)((char *)this + (32120)) == 0) ||
            (*a == *(int *)((char *)this + (32128)) || (k == '=' || *((char *)a + 7) != '\x02'))) {
            if (k == ':') {
                *(int *)((char *)this + (32120)) = 1;
                *(int *)((char *)this + (32128)) = *a;
                *(int *)((char *)this + (32132)) = *(int *)((char *)a + 9);
                player_mask_update_460eb0(0);
                return r;
            }
        } else {
            int *p = ((G5PkE *)a)->f48c2b0();
            if (p != 0 && !(*p < *(int *)((char *)this + (32132))))
                r = 0;
        }
    }
    return r;
}
