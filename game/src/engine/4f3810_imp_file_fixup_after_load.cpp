#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
extern "C" void *memset(void *, int, unsigned);
struct E3Ent {
    unsigned short flags;
    unsigned short w;
    unsigned short h;
    char p06[2];
    char *p8;
    char *pc;
};
struct E3Item {
    char p0[2];
    unsigned short n;
    E3Ent *ents;
};
struct E3Grp {
    char p0[0xb];
    unsigned char n;
    E3Item *items;
};
struct E3Hdr {
    unsigned short flags;
    char p02;
    unsigned char key;
    char p04[4];
    char *p8;
    char *pc;
    char p10[0x1a - 0x10];
    unsigned short ngrp;
    E3Grp *grps;
};
#ifdef __LP64__
extern void *lom_584ab4;
#define g_584ab4 lom_584ab4
#else
extern void *g_584ab4;
#endif
typedef int(__stdcall *E3F1)(void *);
typedef int(__stdcall *E3F2)(void *, void *);
typedef int(__stdcall *E3F3)(void *, void *, void *);
typedef int(__stdcall *E3F4)(void *, void *, void *, void *);
typedef int(__stdcall *E3F5)(void *, void *, void *, void *, void *);
#define E3VT(o, off) LOM_VT(o, off)
#ifdef __LP64__
struct E3NHdr {
    unsigned short flags;
    char p02;
    unsigned char key;
    char p04[4];
    char *p8;
    char *pc;
    char rest[sizeof(G6Tb) - 0x18];
};
static unsigned short d16(unsigned long b, int o) { return *(const unsigned short *)(b + o); }
static __attribute__((noinline)) unsigned long foff(unsigned long b, unsigned long o) { return b + o; }
static __attribute__((noinline)) char *foffp(unsigned long b, unsigned long o) {LOM_UNSHIFTED("src/eng/4f3810_imp_file_fixup_after_load.cpp: view unknown step: A:__ZL5foffpmm@src/eng/4f3810_imp_file_fixup_after_load.cpp:0 + 0x0 as P:436041@12"); return (char *)(b + o); }
static unsigned d32(unsigned long b, int o) { return *(const unsigned *)(b + o); }
int __cdecl imp_file_fixup_after_load(E3Hdr *h)
{
    return 0;
}
extern "C" int __cdecl f4f3810x(void **ph)
{
    unsigned long d = (unsigned long)*ph;
    E3NHdr *nh = (E3NHdr *)eng_dbg_alloc(sizeof(E3NHdr), eng_dbg_file, 0x3fa, 0);
    memset(nh, 0, sizeof(E3NHdr));
    G6Tb *tb = (G6Tb *)nh;
    nh->flags = d16(d, 0);
    nh->p02 = *(char *)(d + 2);
    nh->key = *(unsigned char *)(d + 3);
    {
        unsigned v4 = d32(d, 4);
        memcpy(nh->p04, &v4, 4);
    }
    nh->p8 = (char *)(unsigned long)d32(d, 8);
    nh->pc = (char *)(unsigned long)d32(d, 0xc);
    {
        unsigned short v18 = d16(d, 0x18);
        memcpy(tb->p0 + 0x18, &v18, 2);
    }
    tb->cnt = d16(d, 0x1a);
    if (nh->flags & 8)
        nh->p8 = foffp(d, d32(d, 8));
    if (nh->flags & 0x30)
        nh->pc = foffp(d, d32(d, 0xc));
    tb->recs = (G6Rr *)eng_dbg_alloc((tb->cnt ? tb->cnt : 1) * (int)sizeof(G6Rr), eng_dbg_file, 0x3fa, 0);
    unsigned long dg = foff(d, d32(d, 0x1c));
    for (int gi = 0; gi < tb->cnt; gi++, dg += 0x10) {
        G6Rr *g = &tb->recs[gi];
        memset(g, 0, sizeof(*g));
        g->t = d16(dg, 0);
        memcpy(g->p2, (const void *)(dg + 2), 9);
        g->n = *(unsigned char *)(dg + 0xb);
        g->subs = (G6Sb *)eng_dbg_alloc((g->n ? g->n : 1) * (int)sizeof(G6Sb), eng_dbg_file, 0x3fa, 0);
        unsigned long di = foff(d, d32(dg, 0xc));
        for (int ii = 0; ii < g->n; ii++, di += 8) {
            G6Sb *it = &g->subs[ii];
            memset(it, 0, sizeof(*it));
            it->a0 = d16(di, 0);
            it->m = d16(di, 2);
            G6Fr *cells = (G6Fr *)eng_dbg_alloc((it->m ? it->m : 1) * (int)sizeof(G6Fr), eng_dbg_file, 0x3fa, 0);
            it->cells = (unsigned char *)cells;
            unsigned long de = foff(d, d32(di, 4));
            for (int ei = 0; ei < it->m; ei++, de += 0x10) {
                G6Fr *e = &cells[ei];
                memset(e, 0, sizeof(*e));
                unsigned fl = d16(de, 0);
                e->b0 = fl & 0xff;
                e->n = fl >> 8;
                e->w = d16(de, 2);
                e->h = d16(de, 4);
                unsigned pcv = d32(de, 0xc);
                unsigned p8v = d32(de, 8);
                e->in.x = (short)p8v;
                e->in.y = (short)(p8v >> 16);
                e->sf = (G6Dds *)(unsigned long)pcv;
                if (e->b0 & 8) {
                    G6Fr *src = 0;
                    {
                        unsigned left = pcv;
                        for (int gj = 0; gj <= gi && !src; gj++) {
                            int nj = gj == gi ? ii + 1 : tb->recs[gj].n;
                            for (int jj = 0; jj < nj; jj++) {
                                unsigned mj = tb->recs[gj].subs[jj].m;
                                if (left < mj) {
                                    src = &((G6Fr *)tb->recs[gj].subs[jj].cells)[left];
                                    break;
                                }
                                left -= mj;
                            }
                        }
                    }
                    if (src == 0)
                        src = e;
                    e->sf = src->sf;
                    e->w = src->w;
                    e->h = src->h;
                    e->ents = src->ents;
                    e->n = src->n;
                } else {
                    if (pcv != 0) {
                        unsigned long src = foff(d, pcv);
                        e->sf = (G6Dds *)foffp(d, pcv);
                        if ((nh->flags & 0x33) == 0) {
                            int dd[27];
                            int ck[2];
                            int i;
                            for (i = 0; i < 27; i++)
                                dd[i] = 0;
                            dd[0] = 0x6c;
                            dd[1] = 0x1007;
                            dd[2] = e->h;
                            dd[3] = e->w;
                            dd[18] = 0x20;
                            dd[19] = 0x60;
                            dd[21] = 8;
                            dd[26] = 0x840;
                            ((E3F4)E3VT(g_584ab4, 0x18))(g_584ab4, dd, &e->sf, 0);
                            ((E3F1)E3VT(e->sf, 0x6c))(e->sf);
                            ck[0] = ck[1] = nh->key;
                            ((E3F3)E3VT(e->sf, 0x74))(e->sf, (void *)8, ck);
                            for (i = 0; i < 27; i++)
                                dd[i] = 0;
                            dd[0] = 0x6c;
                            ((E3F5)E3VT(e->sf, 0x64))(e->sf, 0, dd, (void *)1, 0);
                            unsigned long dst;
                            memcpy(&dst, (char *)dd + 0x28, 8);
                            for (i = 0; i < e->h; i++) {
                                memcpy((void *)dst, (const void *)src, e->w);
                                src += e->w;
                                dst += dd[4];
                            }
                            ((E3F2)E3VT(e->sf, 0x80))(e->sf, 0);
                        }
                    }
                    if (e->n != 0)
                        e->ents = (G6Fe *)foffp(d, p8v);
                }
            }
        }
    }
    *ph = nh;
    return 0;
}
#else
int __cdecl imp_file_fixup_after_load(E3Hdr *h)
{
    h->grps = (E3Grp *)((char *)h->grps + LOM_P2I(h));
    if (h->flags & 8)
        h->p8 += LOM_P2I(h);
    if (h->flags & 0x30)
        h->pc += LOM_P2I(h);
    int goff = 0;
    for (int gi = 0; gi < h->ngrp; gi++) {
        E3Grp *g = LOM_I2P(E3Grp *, goff + LOM_P2I(h->grps));
        g->items = (E3Item *)((char *)g->items + LOM_P2I(h));
        for (int ii = 0; ii < g->n; ii++) {
            E3Item *it = &g->items[ii];
            it->ents = (E3Ent *)((char *)it->ents + LOM_P2I(h));
            int eoff = 0;
            for (int ei = 0; ei < it->n; ei++) {
                E3Ent *e = LOM_I2P(E3Ent *, eoff + LOM_P2I(it->ents));
                if (e->flags & 8) {
                    E3Ent *src = &h->grps->items->ents[LOM_P2I(e->pc)];
                    e->pc = src->pc;
                    e->w = src->w;
                    e->h = src->h;
                    e->p8 = src->p8;
                    e->flags = (e->flags & 0xff) | (src->flags & 0xff00);
                } else {
                if (e->pc != 0) {
                    e->pc += LOM_P2I(h);
                    if ((h->flags & 0x33) == 0) {
                        char *src = e->pc;
                        int d[27];
                        int ck[2];
                        int i;
                        for (i = 0; i < 27; i++)
                            d[i] = 0;
                        d[0] = 0x6c;
                        d[1] = 0x1007;
                        d[2] = e->h;
                        d[3] = e->w;
                        d[18] = 0x20;
                        d[19] = 0x60;
                        d[21] = 8;
                        d[26] = 0x840;
                        ((E3F4)E3VT(g_584ab4, 0x18))(g_584ab4, d, &e->pc, 0);
                        ((E3F1)E3VT(e->pc, 0x6c))(e->pc);
                        ck[0] = ck[1] = h->key;
                        ((E3F3)E3VT(e->pc, 0x74))(e->pc, (void *)8, ck);
                        for (i = 0; i < 27; i++)
                            d[i] = 0;
                        d[0] = 0x6c;
                        ((E3F5)E3VT(e->pc, 0x64))(e->pc, 0, d, (void *)1, 0);
                        char *dst = (char *)d[9];
                        for (i = 0; i < e->h; i++) {
                            memcpy((void *)dst, (const void *)src, e->w);
                            src += e->w;
                            dst += d[4];
                        }
                        ((E3F2)E3VT(e->pc, 0x80))(e->pc, 0);
                    }
                }
                if ((e->flags >> 8) != 0 && (e->flags & 8) == 0)
                    e->p8 += LOM_P2I(h);
                }
                eoff += 0x10;
            }
        }
        goff += 0x10;
    }
    return 0;
}
#endif
