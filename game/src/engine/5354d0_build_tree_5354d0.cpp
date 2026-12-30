#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,16,24,32,72,80,88,96,128,2880,2896,2904,2920,2928,2944,5864,5880,5888,5896};
#include "../../include/lom/maps/offmap27.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"

void __cdecl f535710(J4Deflate *, J4Ct *, int) __asm__("_pqdownheap_535710");
void __cdecl f5357d0(J4Deflate *, J4TreeDesc *) __asm__("_gen_bitlen_5357d0");
void __cdecl f534ef0(J4Ct *, int, J4Ush *) __asm__("_gen_codes_534ef0");

extern "C" void __cdecl build_tree_5354d0(J4Deflate *s, J4TreeDesc *desc)
{
    J4Ct *tree = desc->dyn_tree;
    const J4Ct *stree = desc->stat_desc->static_tree;
    int elems = desc->stat_desc->elems;
    int n, m;
    int max_code = -1;
    int node;

    s->heap_len = 0, s->heap_max = 573;

    for (n = 0; n < elems; n++) {
        if (tree[n].fc != 0) {
            ++(s->heap_len);
            lom_cst(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]),  (max_code = n));
            s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(n)) - 5284)] = 0;
        } else {
            tree[n].dl = 0;
        }
    }

    while (s->heap_len < 2) {
        ++(s->heap_len);
        node = lom_cst(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]),  ((max_code < 2 ? ++max_code : 0)));
        tree[node].fc = 1;
        s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(node)) - 5284)] = 0;
        s->opt_len--;
        if (stree)
            s->static_len -= stree[node].dl;
    }
    desc->max_code = max_code;

    for (n = s->heap_len / 2; n >= 1; n--)
        f535710(s, tree, n);

    node = elems;
    do {
        {
            n = s->heap[1];
            s->heap[1] = lom_cld(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_len) * 4) - 2984) / 4)]));
            s->heap_len--;
            f535710(s, tree, 1);
        }
        m = s->heap[1];

        --(s->heap_max);
        lom_cst(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]),  (n));
        --(s->heap_max);
        lom_cst(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]),  (m));

        tree[node].fc = tree[n].fc + tree[m].fc;
        s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(node)) - 5284)] = (J4Byte)((s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(n)) - 5284)] >= s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(m)) - 5284)] ? s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(n)) - 5284)] : s->depth[(lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 5200 + lom_ix(m)) - 5284)]) + 1);
        tree[n].dl = tree[m].dl = (J4Ush)node;
        s->heap[1] = node++;
        f535710(s, tree, 1);

    } while (s->heap_len >= 2);

    --(s->heap_max);
    lom_cst(lom_cnw(lom_cn0, 19, (char *)&(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]) - (char *)(s->heap) + 2984), &(s->heap[((lom_cm(lom_offmap27_v, lom_offmap27_s, 27, 2900 + lom_ix(s->heap_max) * 4) - 2984) / 4)]),  (s->heap[1]));

    f5357d0(s, (J4TreeDesc *)desc);
    f534ef0((J4Ct *)tree, max_code, s->bl_count);
}
