#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap213.h"

#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
extern char g_573c58[];
void __cdecl op_unloadboat(GameScript *vm)
{
    GameScript *g = vm;
    int amt;
    ScriptValue v = g->pop_inline();
    if (!vmc_dec_int_tp(v.tag, v.i, &amt)) {
        g->throw_error(0xe);
        return;
    }
    W4c6Boat *u;
    if (!fetch_unit(g, (EngUnit **)&u))
        return;
    int mask = 0;
    int i = 0;
    int cnt = 0;
    if (u->ncargo > 0) {
        do {
            if (((W4c6Sub *)(USLOT(u, i)))->f521e50() || ((W4c6Sub *)(USLOT(u, i)))->f521e30())
                mask |= 1 << i;
            i++;
        } while (i < u->ncargo);
    }
    cnt = mask;
    if (cnt != 0) {
        int t = u->f4207b0(cnt);
        int *tp = g_573c38;
        int loc = u->location;
        int r, dir;
        do {
            int tv = *tp;
            dir = (u->face + tv) & 7;
            r = ((W4c6Map *)w4c6f4c6fc0())->f4a4c70(loc, dir, t);
            loc = lom_cld(8, &(u->location));
        } while (r == loc && LOM_P2I(++tp) < LOM_P2I(&g_573c58));
        int cur = u->location;
        if (r != cur) {
            char buf[100];
            c3_sprintf(buf, g_573fc8, u->real_id, cnt, cur, r, dir, t);
            OutputDebugStringA(buf);
            if (r >= 0 && r < g_state.map.loc_count) {
                u->f420b80(r, 0x20040, cnt, -1, amt, 0);
                return;
            }
            g->set_error_message(msg_invalid_destination);
        }
    }
}
