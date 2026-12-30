#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"

#define J4_SEND_CODE(s, c, tree) J4_SEND_BITS(s, tree[c].fc, tree[c].dl)

extern "C" void __cdecl compress_block_536480(J4Deflate *s, J4Ct *ltree, J4Ct *dtree)
{
    unsigned dist;
    int lc;
    unsigned lx = 0;
    unsigned code;
    int extra;

    if (s->last_lit != 0) do {
        dist = s->d_buf[lx];
        lc = s->l_buf[lx++];
        if (dist == 0) {
            J4_SEND_CODE(s, lc, ltree);
        } else {
            code = g_5d3860[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109280 + lom_ix(lc)) - 6169608)];
            J4_SEND_CODE(s, code + 256 + 1, ltree);
            extra = g_54eac8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565128 + lom_ix(code) * 4) - 5566808) / 4)];
            if (extra != 0) {
                lc -= g_5d3960[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109536 + lom_ix(code) * 4) - 6169864) / 4)];
                J4_SEND_BITS(s, lc, extra);
            }
            dist--;
            code = (dist < 256 ? (int)g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(dist)) - 6169984)] : (int)g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(256 + (dist >> 7))) - 6169984)]);
            J4_SEND_CODE(s, code, dtree);
            extra = g_54eb40[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565248 + lom_ix(code) * 4) - 5566928) / 4)];
            if (extra != 0) {
                dist -= g_5d40d0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6111440 + lom_ix(code) * 4) - 6171768) / 4)];
                J4_SEND_BITS(s, dist, extra);
            }
        }
    } while (lx < s->last_lit);

    J4_SEND_CODE(s, 256, ltree);
    s->last_eob_len = ltree[256].dl;
}
