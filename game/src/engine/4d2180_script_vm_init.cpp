#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap243.h"

static const int lom_cw0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,92,116,128,132,148,152,156,160,168,172,176,180,184,188,192,196,200,204,208,212,216,220,224,228,232,236,240,244,248,252,256,260,264,268,272,276,280,284,288,292,296,300,304,308,312,316,320,324,328,332,336,340,344,348,352,356,360,364,368,372,376,380,384,388,392,396,400,404,408,412,416,420,424,428,432,436,440,444,448,452,456,460,464,468,472,476,480,484,488,492,496,500,504,508,512,516,520,524,528,532,536,540,544,548,552,556,560,564,568,572,576,580,584,588,592,596,600,604,608,612,616,620,624,628,632,636,640,644,648,652,656,660,664,668,672,676,680,684,688,692,696,700,704,708,712,716,720,724,728,732,736,740,744,748,752,756,760,764,768,772,776,780,784,788,792,796,800,804,808,812,816,820,824,828,832,836,840,844,848,852,856,860,864,868,872,876,880,884,888,892,896,900,904,908,912,916,920,924,928,932,936,940,944,948,952,956,960,964,2152,2160,2164,2648,2652,2660,2672,2676};
#include "../../include/lom/maps/offmap243.h"

static const int lom_cw1[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,92,116,128,132,148,152,156,160,168,172,176,180,184,188,192,196,200,204,208,212,216,220,224,228,232,236,240,244,248,252,256,260,264,268,272,276,280,284,288,292,296,300,304,308,312,316,320,324,328,332,336,340,344,348,352,356,360,364,368,372,376,380,384,388,392,396,400,404,408,412,416,420,424,428,432,436,440,444,448,452,456,460,464,468,472,476,480,484,488,492,496,500,504,508,512,516,520,524,528,532,536,540,544,548,552,556,560,564,568,572,576,580,584,588,592,596,600,604,608,612,616,620,624,628,632,636,640,644,648,652,656,660,664,668,672,676,680,684,688,692,696,700,704,708,712,716,720,724,728,732,736,740,744,748,752,756,760,764,768,772,776,780,784,788,792,796,800,804,808,812,816,820,824,828,832,836,840,844,848,852,856,860,864,868,872,876,880,884,888,892,896,900,904,908,912,916,920,924,928,932,936,940,944,948,952,956,960,964,2152,2160,2164,2648,2652,2660,2672,2676};
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/sx_view.h"
#include "../../include/lom/types/script_frame.h"
#pragma intrinsic(strlen, strcpy, strcmp)
struct E3Tn {
    int id;
    char *name;
    E3Tn *l, *r;
    lom_iptr a;
    int b;
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
#ifdef __LP64__
extern "C" void lom_names_full(int capacity);
#endif
extern NameEnt script_operator_table[];
extern char g_55e44c[], g_55e440[];
struct E3Pair { int tag; lom_iptr val; };
struct E3Sx {
    LOM_IWARR(SxView, w, 0x2b0);
    char *f4d3110(int len) __asm__("__ZN10GameScript5allocEi");
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d5c10(const char *) __asm__("__lom_abi_ea3ee5fa0e");
    void script_vm_init(NameEnt *t1, NameEnt *t2) __asm__("__ZN4E3Sx14script_vm_initEP5E3EntS1_");
    int intern(const char *s)
    {
        E3Tn **link = (E3Tn **)&lom_cwat<(8)>((char *)lom_civ(w) + (208), (8));
        E3Tn *n = (E3Tn *)lom_cwat<(8)>((char *)lom_civ(w) + (208), (8));
        while (n != 0) {
            int c = strcmp(s, n->name);
            if (c == 0) return n->id;
            link = c < 0 ? &n->l : &n->r;
            n = *link;
        }
#ifdef __LP64__
        const int *counts = (const int *)((const char *)lom_civ(w) + (216));
        if (counts[0] >= counts[1]) lom_names_full(counts[1]);
#endif
        n = new E3Tn;
        if (n == 0) return lom_cwat<(4)>((char *)lom_civ(w) + (220), (4));
        unsigned len = strlen(s) + 1;
        n->name = (char *)eng_dbg_alloc(len, eng_dbg_file, 0x3fa, 0);
        if (n->name == 0) {
            lom_delete(n);
            return 0;
        }
        lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) + len + ((0x30) + 0 * (int)sizeof(char));
        ((E3Tn **)lom_cwat<(8)>((char *)lom_civ(w) + (224), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (216), (4))] = n;
        n->l = 0;
        n->r = 0;
        n->id = lom_cwat<(4)>((char *)lom_civ(w) + (216), (4));
        lom_cwat<(4)>((char *)lom_civ(w) + (216), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (216), (4)) + 1;
        n->a = 0;
        n->b = 0;
        strcpy(n->name, s);
        *link = n;
        return n->id;
    }
};
void E3Sx::script_vm_init(NameEnt *t1, NameEnt *t2)
{
    int i, k, n0, n1, n2, tot;
    lom_cwat<(4)>((char *)lom_civ(w) + (3652), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3656), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3660), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3664), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3668), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3676), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3680), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3684), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (2296), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (3624), (4)) = 4;
    lom_cwat<(8)>((char *)lom_civ(w) + (3104), (8)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (3080), (8)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (3632), (8)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (3640), (8)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3628), (4)) = 0;
    strcpy(((char *)lom_civ(w) + (2300)), g_55e44c);
    strcpy(((char *)lom_civ(w) + (2560)), g_55e44c);
    f4d5c10(g_55e440);
    lom_cwat<(4)>((char *)lom_civ(w) + (288), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3648), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (3608), (4)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (272), (8)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (256), (8)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (240), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (196), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (200), (4)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (2296), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (244), (4)) = 1;
    for (i = 0; i < 10; i++) lom_cwat<(0)>((char *)lom_civ(w) + (lom_cm(lom_offmap243_v, lom_offmap243_s, 243, 0 + lom_ix(lom_cvoff<lom_cview<decltype(w)>::t>((i * 2) * 4))) - 0), lom_cmw(lom_cw1, 237, ((i * 2) * 4))) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (172), (4)) = 10000;
    lom_cwat<(4)>((char *)lom_civ(w) + (188), (4)) = 200;
    lom_cwat<(4)>((char *)lom_civ(w) + (192), (4)) = 200;
    lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)) = lom_p2i(eng_dbg_alloc(10000 * sizeof(ScriptValue), eng_dbg_file, 0x3fa, 0));
    if (lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)) == 0) lom_cwat<(4)>((char *)lom_civ(w) + (172), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (172), (4));
    lom_cwat<(4)>((char *)lom_civ(w) + (3664), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (172), (4)) * 8;
    if (lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) != 0) {
        lom_cwat<(8)>((char *)lom_civ(w) + (3096), (8)) = lom_p2i(eng_dbg_alloc(lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) * ((16) + 0 * (int)sizeof(char)), eng_dbg_file, 0x3fa, 0));
        if (lom_cwat<(8)>((char *)lom_civ(w) + (3096), (8)) == 0) {
            if (lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)) != 0) eng_dbg_free((void *)lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)), eng_dbg_file, 0x3f6, 0);
            lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)) = 0;
            lom_cwat<(4)>((char *)lom_civ(w) + (172), (4)) = 0;
            lom_cwat<(4)>((char *)lom_civ(w) + (3664), (4)) = 0;
        }
        lom_cwat<(4)>((char *)lom_civ(w) + (3676), (4)) = (LOM_UNSHIFTED("src/eng/4d2180_script_vm_init.cpp:84: +: rows of 8 bytes over an object of unknown layout"), lom_cwat<(4)>((char *)lom_civ(w) + (3676), (4)) + lom_cwat<(4)>((char *)lom_civ(w) + (172), (4)) * 8);
    }
    lom_cwat<(8)>((char *)lom_civ(w) + (176), (8)) = lom_p2i(eng_dbg_alloc(lom_cwat<(4)>((char *)lom_civ(w) + (188), (4)) << ((3) + 0 * (int)sizeof(char)), eng_dbg_file, 0x3fa, 0));
    if (lom_cwat<(8)>((char *)lom_civ(w) + (176), (8)) == 0) lom_cwat<(4)>((char *)lom_civ(w) + (188), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (184), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (188), (4));
    lom_cwat<(4)>((char *)lom_civ(w) + (3668), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (188), (4)) * 4;
    for (i = 0; i < lom_cwat<(4)>((char *)lom_civ(w) + (188), (4)); i++) ((lom_iptr *)lom_cwat<(8)>((char *)lom_civ(w) + (176), (8)))[i] = 0;
    lom_cwat<(8)>((char *)lom_civ(w) + (232), (8)) = 0; lom_cwat<(8)>((char *)lom_civ(w) + (208), (8)) = 0; lom_cwat<(4)>((char *)lom_civ(w) + (216), (4)) = 0;
#ifdef __LP64__
    lom_cwat<(4)>((char *)lom_civ(w) + (220), (4)) = 65536;
    lom_cwat<(8)>((char *)lom_civ(w) + (224), (8)) = lom_p2i(eng_dbg_alloc(65536 * sizeof(NameRec *), eng_dbg_file, 0x3fa, 0));
#else
    lom_cwat<(4)>((char *)lom_civ(w) + (220), (4)) = 20000;
    lom_cwat<(8)>((char *)lom_civ(w) + (224), (8)) = lom_p2i(eng_dbg_alloc(20000 * sizeof(NameRec *), eng_dbg_file, 0x3fa, 0));
#endif
    if (lom_cwat<(8)>((char *)lom_civ(w) + (224), (8)) == 0) lom_cwat<(4)>((char *)lom_civ(w) + (220), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (3088), (4)) = 0x28;
#ifdef __LP64__
    lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) + 20000 * 4;
#else
    lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) = lom_cwat<(4)>((char *)lom_civ(w) + (3672), (4)) + lom_cwat<(4)>((char *)lom_civ(w) + (220), (4)) * 4;
#endif
    n0 = 0;
    if (script_operator_table[0].name != 0) {
        NameEnt *e = script_operator_table;
        char *v;
        do { e++; n0++; v = e->name; } while (v != 0);
    }
    n1 = 0;
    if (t1 != 0) {
        NameEnt *e = t1;
        char *v = e->name;
        while (v != 0) { e++; n1++; v = e->name; }
    }
    n2 = 0;
    if (t2 != 0) {
        NameEnt *e = t2;
        char *v = e->name;
        while (v != 0) { e++; n2++; v = e->name; }
    }
    tot = n2 + n1 + n0;
    ScriptFrame *fr = (ScriptFrame *)f4d3110(sizeof(ScriptFrame));
    struct { ScriptFrame *f; int tag; ScriptFrame *cur; } tc;
    tc.tag = 0;
    if (fr != 0) {
        lom_cwat<(4)>((char *)lom_civ(w) + (3656), (4)) = (LOM_UNSHIFTED("src/eng/4d2180_script_vm_init.cpp:120: +: object of unknown layout"), lom_cwat<(4)>((char *)lom_civ(w) + (3656), (4)) + 0x10);
        fr->cnt = tot;
        if (tot < 1) fr->arr = 0;
        else {
            fr->arr = (ScriptDictEntry *)f4d3110(tot * sizeof(ScriptDictEntry));
            if (fr->arr == 0) goto out;
            lom_cwat<(4)>((char *)lom_civ(w) + (3656), (4)) = (LOM_UNSHIFTED("src/eng/4d2180_script_vm_init.cpp:126: +: rows of 16 bytes over an object of unknown layout"), lom_cwat<(4)>((char *)lom_civ(w) + (3656), (4)) + tot * 16);
        }
        fr->a = lom_cwat<(4)>((char *)lom_civ(w) + (220), (4));
        fr->b = -1;
        for (k = tot; k > 0; k--) {
            lom_cst ( 8 , & ( fr->arr[tot - k].key.tag ) , ( tc.tag) ) ; LOM_SVW(fr->arr[tot - k].key, LOM_SVP(tc.cur));
            lom_cst ( 8 , & ( fr->arr[tot - k].value.tag ) , ( tc.tag) ) ; LOM_SVW(fr->arr[tot - k].value, LOM_SVP(tc.cur));
        }
        tc.tag = 7;
        tc.cur = fr;
    }
out:
    if ((char)tc.tag != 0) {
        tc.f = tc.cur;
        for (k = 0; k < n0; k++) {
            int id = intern(script_operator_table[k].name);
            ScriptDictEntry *c = &tc.f->arr[k];
            lom_cst ( 8 , & ( c->key.tag ) , ( 5) ) ; LOM_SVW(c->key, id); lom_cst ( 8 , & ( c->value.tag ) , ( 9) ) ; LOM_SVW(c->value, (lom_iptr)script_operator_table[k].val);
        }
        if (t1 != 0) {
            for (k = 0; k < n1; k++) {
                int id = intern(t1[k].name);
                ScriptDictEntry *c = &tc.f->arr[n0 + k];
                lom_cst ( 8 , & ( c->key.tag ) , ( 5) ) ; LOM_SVW(c->key, id); lom_cst ( 8 , & ( c->value.tag ) , ( 9) ) ; LOM_SVW(c->value, t1[k].val);
            }
        }
        if (t2 != 0) {
            for (k = 0; k < n2; k++) {
                int id = intern(t2[k].name);
                ScriptDictEntry *c = &tc.f->arr[n1 + n0 + k];
                lom_cst ( 8 , & ( c->key.tag ) , ( 5) ) ; LOM_SVW(c->key, id); lom_cst ( 8 , & ( c->value.tag ) , ( 1) ) ; LOM_SVW(c->value, t2[k].val);
            }
        }
    }
    tc.f->a = 0;
    tc.f->b = lom_cwat<(4)>((char *)lom_civ(w) + (216), (4)) - 1;
    if (lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) == 0) {
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 3;
        f4d4550();
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 0;
        lom_cwat<(4)>((char *)lom_civ(w) + (288), (4)) = 0;
    } else {
        lom_cwat<(4)>((char *)lom_civ(w) + (168), (4))--;
        lom_cst(8, &(((E3Pair *)lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (168), (4))].tag),  (tc.tag));
        ((E3Pair *)lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (168), (4))].val = lom_p2i(tc.cur);
    }
    if (lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) < lom_cwat<(4)>((char *)lom_civ(w) + (172), (4))) {
        lom_cwat<(4)>((char *)lom_civ(w) + (168), (4))++;
        tc.tag = lom_cld(8, &(((E3Pair *)lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) - 1].tag));
        tc.cur = lom_i2p<ScriptFrame *>(((E3Pair *)lom_cwat<(8)>((char *)lom_civ(w) + (160), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (168), (4)) - 1].val);
    } else {
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 6;
        f4d4550();
        tc.tag = 0;
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 0;
        lom_cwat<(4)>((char *)lom_civ(w) + (288), (4)) = 0;
    }
    if ((char)tc.tag == 7) {
        if (lom_cwat<(4)>((char *)lom_civ(w) + (184), (4)) != 0) {
            lom_cwat<(4)>((char *)lom_civ(w) + (184), (4))--;
            ((lom_iptr *)lom_cwat<(8)>((char *)lom_civ(w) + (176), (8)))[lom_cwat<(4)>((char *)lom_civ(w) + (184), (4))] = lom_p2i(tc.cur);
            return;
        }
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 4;
    } else {
        lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 0xe;
    }
    f4d4550();
    lom_cwat<(4)>((char *)lom_civ(w) + (248), (4)) = 0;
    lom_cwat<(4)>((char *)lom_civ(w) + (288), (4)) = 0;
}
