#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
struct G5Gs11 : GameState {
    int net_chk_pair(int *p);
};
#define E2PL(i) (((i) < 0 || (i) >= 0x10) ? 0 : (char *)this + (i) * 0x1d84 + 0x5068)
int G5Gs11::net_chk_pair(int *p)
{
    int r = 1;
    int ia = *(int *)((char *)this + (2712));
    char *pa = (((ia) < 0 || (ia) >= 0x10) ? 0 : (char *)this + ((lom_ix((ia) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
    int ib = *(int *)((char *)this + (5128));
    char *pb = (((ib) < 0 || (ib) >= 0x10) ? 0 : (char *)this + ((lom_ix((ib) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
    char fa = (*(unsigned *)(pa + (5920)) >> 1) & 1;
    char fb = ((*(unsigned *)(pb + (5920)) >> 1) & 1) << 1;
    char t = (char)p[1];
    char *xa;
    char *xb;
    int v;
    int w;
    int f;
    switch (t) {
    case 0xd:
    case 0x1e:
    case 0x44:
    case 0x45:
        xa = (((ia) < 0 || (ia) >= 0x10) ? 0 : (char *)this + ((lom_ix((ia) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
        xb = (((ib) < 0 || (ib) >= 0x10) ? 0 : (char *)this + ((lom_ix((ib) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
        if (xa == 0 || xb == 0)
            goto done;
        break;
    default:
        goto done;
    }
    switch (fb | fa) {
    case 0:
        if (t != ':')
            goto done;
        v = *(int *)(xa + (5924));
        if (network_session == 0)
            goto one;
        w = network_session->net_local_computer_id();
        goto cmp;
    case 1:
        v = *(int *)(xb + (5924));
        break;
    case 2:
        v = *(int *)(xa + (5924));
        break;
    case 3:
        if (network_session == 0) {
            f = 1;
        } else {
            v = network_session->f390;
            w = network_session->net_local_computer_id();
            f = v == w;
        }
        if (!f)
            r = 0;
    default:
        goto done;
    }
    if (network_session == 0) {
one:
        w = 1;
    } else {
        w = network_session->net_local_computer_id();
    }
cmp:
    if (v != w)
        r = 0;
done:
    if (chk_event_481e40(p) == 0)
        r = 0;
    return r;
}
