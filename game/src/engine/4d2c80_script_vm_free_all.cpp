#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/sx_view.h"

inline void d4_free(void *q, int line) {
    if (q != 0) eng_dbg_free(q, eng_dbg_file, line, 0);
}

struct D4SxNode {
    int *p0;
    D4SxNode *next;
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
};
struct D4SxHdr {
    static void operator delete(void *q) { eng_dbg_free(q, eng_dbg_file, 0x3eb, 0); }
    int h0;
    char *name;
    G9Nm *a;
    G9Nm *b;
};
struct D4F {
    lom_iptr f;
    int x;
};
struct D4Sx : G9Sx {
    void script_vm_free_all();
};

void D4Sx::script_vm_free_all() {
    LOM_IWSELF(SxView, sx, this);
#define M(i) LOM_IW(sx, i)
    D4F *fl = (D4F *)this;
    for (int i = 10; i != 0; i--, fl++) {
        if (fl->f != 0) {
            f5394d0((void *)fl->f);
            fl->f = 0;
        }
    }
    D4SxNode *n = (D4SxNode *)lom_cwat<(8)>((char *)lom_civ(sx) + (232), (8));
    while (n != 0) {
        if (n->p0 != 0) {
            eng_dbg_free(n->p0, eng_dbg_file, 0x3f6, 0);
            n->p0 = 0;
        }
        D4SxNode *t = n;
        n = t->next;
        d4_free(t, 0x3eb);
        lom_cwat<(4)>((char *)lom_civ(sx) + (3684), (4)) -= (((int)sizeof(D4SxNode)) + 0 * (int)sizeof(char));
    }
    lom_cwat<(8)>((char *)lom_civ(sx) + (232), (8)) = 0;
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (176), (8)) != 0) {
        lom_cwat<(4)>((char *)lom_civ(sx) + (3668), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (188), (4)) * -4;
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (176), (8)), 0x3f6);
    }
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (160), (8)) != 0) {
        lom_cwat<(4)>((char *)lom_civ(sx) + (3664), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (172), (4)) * -8;
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (160), (8)), 0x3f6);
    }
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (3096), (8)) != 0) {
        lom_cwat<(4)>((char *)lom_civ(sx) + (3676), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (172), (4)) * -8;
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (3096), (8)), 0x3f6);
    }
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (3632), (8)) != 0) {
        lom_cwat<(4)>((char *)lom_civ(sx) + (3680), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (172), (4)) * -8;
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (3632), (8)), 0x3f6);
    }
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (3640), (8)) != 0) {
        lom_cwat<(4)>((char *)lom_civ(sx) + (3680), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (172), (4)) * -4;
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (3640), (8)), 0x3f6);
    }
    D4SxHdr *h = (D4SxHdr *)lom_cwat<(8)>((char *)lom_civ(sx) + (208), (8));
    if (h != 0) {
        script_vm_free_name_tree(h->a);
        script_vm_free_name_tree(h->b);
        int m = lom_cwat<(4)>((char *)lom_civ(sx) + (3672), (4));
        lom_cwat<(4)>((char *)lom_civ(sx) + (3672), (4)) = m + -((0x30) + 0 * (int)sizeof(char));
        if (h->name != 0) {
            lom_cwat<(4)>((char *)lom_civ(sx) + (3672), (4)) = (m + -((0x30) + 0 * (int)sizeof(char))) - (int)strlen(h->name);
        }
        if (h->name != 0) eng_dbg_free(h->name, eng_dbg_file, 0x3f6, 0);
        lom_delete(h);
    }
    if (lom_cwat<(8)>((char *)lom_civ(sx) + (224), (8)) != 0) {
#ifdef __LP64__
        lom_cwat<(4)>((char *)lom_civ(sx) + (3672), (4)) += 20000 * -4;
#else
        lom_cwat<(4)>((char *)lom_civ(sx) + (3672), (4)) += lom_cwat<(4)>((char *)lom_civ(sx) + (220), (4)) * -4;
#endif
        d4_free((void *)lom_cwat<(8)>((char *)lom_civ(sx) + (224), (8)), 0x3f6);
    }
}
