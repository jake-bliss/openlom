#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
#pragma intrinsic(strcpy)
extern char g_579278[];
struct __attribute__((aligned(8))) G12QRc {
    char b[20];
    G12QRc() __asm__("__ZN6G2dRecC1Ev");
    ~G12QRc() __asm__("__ZN6G2dRecD1Ev");
char lom_gap_0[20]; };
struct G12QDf {
    virtual void v0(int fr);
    virtual void v4();
    virtual int v8(int *fp);
};
struct G12QEf {
    int w[7];
    G12QEf *next;
    G12QEf() __asm__("__lom_thisret___ZN5G12Ob7f526bf0Ev");
    ~G12QEf() __asm__("__lom_thisret___ZN5G12Ob7f526c10Ev");
    int unit_effect_load(int *fp) __asm__("__ZN5G12Ob16unit_effect_loadEPv");
};
struct G12QAr {
    char p00[0x14];
    G12QAr *next;
    G12QAr() __asm__("__ZN8G1CNodeTC1Ev");
    int f427fa0(int *fp) __asm__("__ZN5ArmyH13art_node_loadEPv");
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G12QSv {
    char p00[0x14];
    char lom_gap_0[12]; G12QDf *def;
    G12Nd *eff;
    G12QAr *arts;
    int id;
    char lom_gap_1[4]; unsigned flags;
    char lom_gap_2[4]; char name[0x20];
    char lom_gap_3[8]; int f48;
    int unit_add_effect(G12QEf *e) __asm__("__ZN5G12Sl15unit_add_effectEP6G12Eff");
    void art_list_push_node(G12QAr *a) __asm__("__ZN7G1DSelf18art_list_push_nodeEP7G1DNode");
    int unit_load_slot(int *fp);
};
extern "C" G12QDf *__cdecl f44b4f0(int *fp) __asm__("__Z14rec_new_44b4f0i");
int G12QSv::unit_load_slot(int *fp)
{
    G12Nd *a = eff;
    G12QAr *b = arts;
    eff = 0;
    arts = 0;
    if (a != 0 || b != 0) {
        for (G12Army *e = map_entity_table.f4fbed0(0); e != 0; e = map_entity_table.f4fbed0(LOM_PARG(e))) {
            for (int i = 0; i < 15; i++) {
                if (a != 0) {
                    for (G12Nd *x = e->slots[i].list; x != 0; x = x->next) {
                        G12Nd *y = a;
                        do {
                            y = y->next;
                        } while (y != 0);
                    }
                }
            }
        }
    }
    g_5d2f50.unit_effect_list_free_chain(a);
    if (b != 0) {
        G12QAr *t = b;
        while (t->next != 0)
            t = t->next;
        t->next = (G12QAr *)g_578818;
        g_578818 = (G12N14 *)b;
    }
    if (def != 0) {
        def->v0(1);
        def = 0;
    }
    int *f = fp;
    unsigned sz = 0x4c;
    int v = *(int *)&g_5aa12c;
    if (v < 0x48)
        sz = 0x20;
    else if (v < 0x49)
        sz = 0x24;
    else if (v < 0x65)
        sz = 0x28;
    else if (v < 0x67)
        sz = 0x48;
#ifdef __LP64__
    char raw[0x4c];
    int got = f5397f0(raw, sz, 1, f);
    if (got == 1) {
        {
            G12Sl *sl = (G12Sl *)this;
            int w[5] = {0, 0, 0, 0, 0};
            memcpy(w, raw, 0x14 < sz ? 0x14 : sz);
            lom_cst(8, &(sl->f00),  (w[0]));
            sl->f04 = w[1];
            sl->f08 = w[2];
            sl->f0c = w[3];
            sl->f10 = w[4];
        }
        if (sz >= 0x18) {
            int d32;
            memcpy(&d32, raw + 0x14, 4);
            def = (G12QDf *)(long)d32;
        }
        if (sz >= 0x24) {
            int i32;
            memcpy(&i32, raw + 0x20, 4);
            lom_cst(8, &(((G12Sl *)this)->f20),  (i32));
        }
        if (sz >= 0x28)
            (LOM_UNSHIFTED("src/eng/524d70_unit_load_slot.cpp:112: mc: block of 4 bytes is 8 native at one end and 4 at the other"), memcpy(&flags, raw + 0x24, 4));
        if (sz >= 0x48)
            (LOM_UNSHIFTED("src/eng/524d70_unit_load_slot.cpp:114: mc: block of 32 bytes is 40 native at one end and 32 at the other"), memcpy(name, raw + 0x28, 0x20));
        if (sz >= 0x4c)
            (LOM_UNSHIFTED("src/eng/524d70_unit_load_slot.cpp:116: mc: block of 4 bytes is 8 native at one end and 4 at the other"), memcpy(&f48, raw + 0x48, 4));
    }
    if (got != 1) {
#else
    if (f5397f0(this, sz, 1, f) != 1) {
#endif
        eff = 0;
        arts = 0;
        def = 0;
        return 0;
    }
    int nid = id + 1;
    if (nid >= next_object_uid)
        next_object_uid = nid;
    eff = 0;
    arts = 0;
    G12QRc rc;
    if (*(int *)&g_5aa12c < 0x37)
        def = def == (G12QDf *)-1 ? 0 : (G12QDf *)&rc;
    if (def != 0) {
#ifdef __LP64__
        fp = 0;
#endif
        if (f5397f0(&fp, 4, 1, f) != 1)
            return 0;
        G12QDf *d = f44b4f0(fp);
        def = d;
        if (d == 0)
            return 0;
        if (d->v8(f) == 0)
            return 0;
        if (*(int *)&g_5aa12c < 0x65)
            strcpy(name, g_579278);
    }
    int cnt;
    if (f5397f0(&cnt, 4, 1, f) != 1)
        return 0;
    G12QEf ef;
    for (; cnt != 0; cnt--) {
        if (ef.unit_effect_load(f) == 0)
            return 0;
        unit_add_effect(&ef);
    }
    if (*(int *)&g_5aa12c >= 0x3e) {
#ifdef __LP64__
        fp = 0;
#endif
        if (f5397f0(&fp, 4, 1, f) != 1)
            return 0;
        if (fp != 0) {
            do {
                G12QAr *n = (G12QAr *)g_578818;
                if (n == 0) {
                    n = new G12QAr;
                } else {
                    g_578818 = (G12N14 *)n->next;
                    n->next = 0;
                }
                if (n == 0)
                    return 0;
                if (n->f427fa0(f) == 0) {
                    n->next = (G12QAr *)g_578818;
                    g_578818 = (G12N14 *)n;
                    return 0;
                }
                art_list_push_node(n);
                fp = (int *)((int)fp - 1);
            } while (fp != 0);
            fp = 0;
        }
    }
    if ((flags & 0x200) != 0) {
        int sv = *(int *)this;
        int *p = g_5cd18c.polymorph_table_find(id);
        int w;
        if (p == 0)
            w = lom_cld(8, &(*(int *)this));
        else
            w = p[1];
        lom_cst(8, &(id),  (next_object_uid));
        next_object_uid = next_object_uid + 1;
        lom_cst(8, &(*(int *)this),  (w));
        g_5cd18c.polymorph_table_record_unit((G12Sl *)this);
        lom_cst(8, &(*(int *)this),  (sv));
        flags &= 0xfffffdff;
    }
    return 1;
}
