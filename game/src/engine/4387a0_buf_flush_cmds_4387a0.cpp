#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
#include "../../include/lom/game/interface/barter_buffer.h"
struct D1Q : G2BQ {
    void buf_flush_cmds_4387a0(int p);
};
void D1Q::buf_flush_cmds_4387a0(int p)
{
    int last = -1;
    unsigned mask = p;
    for (;;) {
        int sel = -1;
        for (int side = 0; side < 2; side++) {
            G2BA *q = side ? &b : &a;
            for (int i = 0; i < q->f48; i++) {
                int *e = q->ai_cand_list_selected_get(i);
                if (sel < 0 && e[0] >= 0) {
                    sel = e[0];
                    mask = 1 << e[1];
                    e[0] = -1;
                } else if (sel == e[0]) {
                    mask |= 1 << e[1];
                    e[0] = -1;
                }
            }
        }
        if (sel < 0)
            return;
        D1Ent *ent = (D1Ent *)((D1Reg *)&g_5aa12c)->f485080(sel, 0x2f);
        if (last >= 0) {
            ent->f420b80(last, 0x300040, mask, p, -1, 0);
            continue;
        }
        int *te = (int *)map_entity_table.f4f6000(p);
        if (te == 0)
            return;
        int k = ent->map_get()->direction(ent->location, te[(14)]);
        if (k < 0)
            k = 0;
        int base = ent->location;
        int cand = ent->map_get()->neighbours[k + base * 8];
        last = cand;
        if (ent->f420890(cand) && !ent->map_get()->has_entity(cand)) {
        } else {
            int i = 0;
            int off = cand << 5;
            int c2;
            do {
                c2 = *(int *)((char *)ent->map_get()->neighbours + off);
                if (ent->f420890(c2) && !ent->map_get()->has_entity(last))
                    break;
                i++;
                off += 4;
            } while (i < 8);
            if (i >= 8)
                return;
            last = c2;
        }
        ent->f420b80(last, 0x300040, mask, p, -1, 0);
    }
}
