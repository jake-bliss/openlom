#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"
#include "../../include/lom/game/files/zlib_inflate.h"

extern "C" void __cdecl send_tree_535de0(J4Deflate *, J4Ct *, int);

extern "C" void __cdecl send_all_trees_535b70(J4Deflate *s, int lcodes, int dcodes, int blcodes)
{
    int rank;

    J4_SEND_BITS(s, lcodes - 257, 5);
    J4_SEND_BITS(s, dcodes - 1, 5);
    J4_SEND_BITS(s, blcodes - 4, 4);
    for (rank = 0; rank < blcodes; rank++) {
        { int len = 3; if ((s)->bi_valid > (int)16 - len) { int val = s->bl_tree[g_54ec08[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565448 + lom_ix(rank)) - 5567128)]].dl; (s)->bi_buf |= (val << (s)->bi_valid); { { (s)->pending_buf[(s)->pending++] = (J4Byte)((J4Byte)(((s)->bi_buf) & 0xff)); }; { (s)->pending_buf[(s)->pending++] = (J4Byte)((J4Byte)((J4Ush)((s)->bi_buf) >> 8)); }; }; (s)->bi_buf = (J4Ush)val >> (16 - (s)->bi_valid); (s)->bi_valid += len - 16; } else { (s)->bi_buf |= (s->bl_tree[g_54ec08[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565448 + lom_ix(rank)) - 5567128)]].dl) << (s)->bi_valid; (s)->bi_valid += len; } };
    }
    send_tree_535de0(s, (J4Ct *)s->dyn_ltree, lcodes - 1);
    send_tree_535de0(s, (J4Ct *)s->dyn_dtree, dcodes - 1);
}
