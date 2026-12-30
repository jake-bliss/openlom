#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"

extern "C" void __cdecl scan_tree_535a80(J4Deflate *, J4Ct *, int);
extern "C" void __cdecl build_tree_5354d0(J4Deflate *, J4TreeDesc *);

extern "C" int __cdecl build_bl_tree_535a00(J4Deflate *s)
{
    int max_blindex;

    scan_tree_535a80(s, (J4Ct *)s->dyn_ltree, s->l_desc.max_code);
    scan_tree_535a80(s, (J4Ct *)s->dyn_dtree, s->d_desc.max_code);

    build_tree_5354d0(s, (J4TreeDesc *)(&(s->bl_desc)));

    for (max_blindex = 18; max_blindex >= 3; max_blindex--) {
        if (s->bl_tree[g_54ec08[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565448 + lom_ix(max_blindex)) - 5567128)]].dl != 0)
            break;
    }
    s->opt_len += 3 * (max_blindex + 1) + 5 + 5 + 4;
    return max_blindex;
}
