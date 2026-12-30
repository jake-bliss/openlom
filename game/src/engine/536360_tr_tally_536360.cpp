#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"

extern "C" int __cdecl tr_tally_536360(J4Deflate *s, unsigned dist, unsigned lc)
{
    s->d_buf[s->last_lit] = (J4Ush)dist;
    s->l_buf[s->last_lit++] = (J4Byte)lc;
    if (dist == 0) {
        s->dyn_ltree[lc].fc++;
    } else {
        s->matches++;
        dist--;
        s->dyn_ltree[g_5d3860[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109280 + lom_ix(lc)) - 6169608)] + 256 + 1].fc++;
        s->dyn_dtree[(dist < 256 ? (int)g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(dist)) - 6169984)] : (int)g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(256 + (dist >> 7))) - 6169984)])].fc++;
    }

    if (s->level > 2 && (s->last_lit & 0xfff) == 0) {
        J4Ulg out_length = (J4Ulg)s->last_lit * 8L;
        J4Ulg in_length = (J4Ulg)((long)s->strstart - s->block_start);
        int dcode;
        for (dcode = 0; dcode < 30; dcode++) {
            out_length += (J4Ulg)s->dyn_dtree[dcode].fc * (5L + g_54eb40[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565248 + lom_ix(dcode) * 4) - 5566928) / 4)]);
        }
        out_length >>= 3;
        if (s->matches < s->last_lit / 2 && out_length < in_length / 2) return 1;
    }
    return (s->last_lit == s->lit_bufsize - 1);
}
