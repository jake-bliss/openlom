#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#include "../../include/lom/game/interface/barter_buffer.h"
extern char player_table[];
extern D1Rec1k g_rec_5a7d90[];
struct D1Barter : G2aBarter {
    int barter_available_amount(int side, int what);
};
int D1Barter::barter_available_amount(int side, int what)
{
    int cur = g_rec_5a7d90[local_player_record_index].first;
    int oid;
    D1Cmb *ent;
    D1Tn *tn;
    int r = (side == 1) ? (f8 == cur) : (f8 != cur);
    if (r == 1) {
        ent = ((D1Cmb *)&g_5aa12c)->f485080(f0, 0x2f);
        oid = f8;
        tn = (oid < 0 || oid >= 16) ? 0 : (D1Tn *)((char *)&player_table + ((lom_ix(oid * 0x1d84) - 0) / 7556 * 8384 + 0));
    } else {
        ent = ((D1Cmb *)&g_5aa12c)->f485080(f4, 0x2f);
        oid = fc;
        tn = (oid < 0 || oid >= 16) ? 0 : (D1Tn *)((char *)&player_table + ((lom_ix(oid * 0x1d84) - 0) / 7556 * 8384 + 0));
    }
    if (ent == 0 || tn == 0)
        return 0;
    int sum = 0;
    G2aBItem *p = barter_item_for_current_player(side, 0);
    for (int i = 7; i != 0; i--) {
        if (p->t == what)
            sum -= p->f432bc0();
        p++;
    }
    switch (what) {
    case 1:
        sum += tn->f4bfd00(cur);
        return sum;
    case 2:
        sum += tn->f4bfd10(cur);
        return sum;
    case 3:
        sum += tn->f4bfd20(cur);
        return sum;
    case 4:
        sum += tn->f4bfd30(cur);
        return sum;
    case 5:
        sum += ent->f41f980(cur);
        return sum;
    case 6:
        sum += tn->f4bfd30(cur);
        return sum;
    case 7:
        sum += ent->f41f990(cur);
    }
    return sum;
}
