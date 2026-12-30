#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/g6cell.h"
#include "../../include/lom/g6tb.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#define G10F(p) do { if ((p) != 0) eng_dbg_free((void *)(p), str_storm_h_path_newerstorm, 0x3f6, 0); } while (0)
extern char str_storm_h_path_newerstorm[];
struct G10HdF {
    unsigned short fl;
    char p02[6];
    char *p8;
    char *pc;
};
int __cdecl imp_free_data(unsigned short **pp)
{
    unsigned short *h;
    if (pp == 0 || (h = *pp) == 0)
        return 0;
    G6Tb *tb = (G6Tb *)h;
    if ((*h & 0x33) == 0) {
        for (int gi = 0; gi < tb->cnt; gi++) {
            G6Rr *g = &tb->recs[gi];
            for (int ii = 0; ii < g->n; ii++) {
                G6Sb *it = &g->subs[ii];
                G6Fr *cells = (G6Fr *)it->cells;
                for (int ci = 0; ci < it->m; ci++) {
                    if ((cells[ci].b0 & 8) == 0) {
                        G6Dds *o = cells[ci].sf;
                        if (o != 0) {
                            ((void (*)(void *))LOM_VT(o, 8))(o);
                            cells[ci].sf = 0;
                        }
                    }
                }
            }
        }
    }
    if ((*h & 0x4000) == 0)
        return 0;
    if (*h & 0x8000) {
        if (tb->recs != 0) {
            for (int gi = 0; gi < tb->cnt; gi++) {
                G6Rr *g = &tb->recs[gi];
                if (((g->t >> 8) & 0x20) == 0)
                    continue;
                for (int ii = 0; ii < g->n; ii++) {
                    G6Sb *it = &g->subs[ii];
                    if (it->a0 & 1) {
                        G6Fr *cells = (G6Fr *)it->cells;
                        for (int ci = 0; ci < it->m; ci++) {
                            unsigned fl = G6FR_FL(&cells[ci]);
                            if (!(fl & 8) && (fl & 0x10)) {
                                G10F(cells[ci].sf);
                                if (cells[ci].n != 0)
                                    G10F(cells[ci].ents);
                            }
                        }
                        G10F(cells);
                    }
                }
                G10F(g->subs);
            }
            G10F(tb->recs);
        }
        G10HdF *hf = (G10HdF *)h;
        G10F(hf->p8);
        G10F(hf->pc);
        eng_dbg_free(h, str_storm_h_path_newerstorm, 0x3eb, 0);
    } else {
        G10F(h);
    }
    *pp = 0;
    return 0;
}
#else
#include "../../include/lom/game/files/file_windows.h"
extern void __stdcall f539eb0(void *, int, int, void (__cdecl *)());
extern void __cdecl e3_4f37d0();
int __cdecl imp_free_data(unsigned short **pp)
{
    unsigned short *h;
    if (pp == 0 || (h = *pp) == 0)
        return 0;
    int i;
    if ((*h & 0x33) == 0 && (i = 0, h[0xd] > 0)) {
        {
            int off = 0;
            do {
                char *a = (char *)(off + *(int *)(h + 0xe));
                int j = 0;
                if (*(unsigned char *)(a + 0xb) > 0) {
                    do {
                        int k = 0;
                        char *b = (char *)(*(int *)(a + 0xc) + j * 8);
                        if (*(unsigned short *)(b + 2) > 0) {
                            int o2 = 0;
                            do {
                                char *c = (char *)(o2 + *(int *)(b + 4));
                                if ((*c & 8) == 0) {
                                    int *o = *(int **)(c + 0xc);
                                    if (o != 0) {
                                        (*(void (__stdcall **)(int *))(*o + 8))(o);
                                        *(int *)(c + 0xc) = 0;
                                    }
                                }
                                k++;
                                o2 += 0x10;
                            } while (k < *(unsigned short *)(b + 2));
                        }
                        j++;
                    } while (j < *(unsigned char *)(a + 0xb));
                }
                i++;
                off += 0x10;
            } while (i < h[0xd]);
        }
    }
    if ((*h & 0x4000) == 0)
        return 0;
    if (*h & 0x8000) {
        if (h == 0)
            goto done;
        int *v = *(int **)(h + 0xe);
        if (v != 0) {
#ifdef __LP64__
            f53385e(lom_vec_destroy(v, (void (*)(void *))e3_4f37d0), str_storm_h_path_newerstorm, 0x3f6, 0);
#else
            f539eb0(v, 0x10, lom_vec_count(v), e3_4f37d0);
            if ((int *)lom_vec_base(v) != 0)
                f53385e((int *)lom_vec_base(v), str_storm_h_path_newerstorm, 0x3f6, 0);
#endif
        }
        if (*(int *)(h + 4) != 0)
            f53385e(*(void **)(h + 4), str_storm_h_path_newerstorm, 0x3f6, 0);
        if (*(int *)(h + 6) != 0)
            f53385e(*(void **)(h + 6), str_storm_h_path_newerstorm, 0x3f6, 0);
        f53385e(h, str_storm_h_path_newerstorm, 0x3eb, 0);
    } else {
        h = *pp;
        if (h != 0)
            f53385e(h, str_storm_h_path_newerstorm, 0x3f6, 0);
    }
done:
    *pp = 0;
    return 0;
}

#endif
