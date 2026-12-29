#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct LomLblSv {
    unsigned tag;
    union { int i; lom_iptr p; } u;
};
struct LomLblEnt {
    LomLblSv key, val;
};
struct LomLblDict {
    LomLblEnt *items;
    int n;
};
extern "C" char *lom_sx_find_label(void *sx, int c, lom_iptr v)
{
    G9Sx *s = (G9Sx *)sx;
    if ((char)c != 9)
        return 0;
    LomLblDict *lv = (LomLblDict *)s->stk[s->depth - 1];
    LomLblEnt *p = lv->items;
    for (int i = 0; i < lv->n; i++, p++) {
        if ((char)p->key.tag == 5 && ((p->val.tag ^ c) & 0xff) == 0 && p->val.u.p == v)
            return ((char **)s->tbl[p->key.u.i])[1];
    }
    return 0;
}
#ifdef _WIN32
extern "C" const char *lom_sx_op_name(void *sx, void *fn)
{
    G9Sx *s = (G9Sx *)sx;
    for (int d = s->depth - 1; d >= 0; d--) {
        LomLblDict *lv = (LomLblDict *)s->stk[d];
        LomLblEnt *p = lv->items;
        for (int i = 0; i < lv->n; i++, p++)
            if ((char)p->key.tag == 5 && (char)p->val.tag == 9 && p->val.u.p == (lom_iptr)fn)
                return ((char **)s->tbl[p->key.u.i])[1];
    }
    return 0;
}
#endif
#endif
int G9Sx::f4d4310(int c, int v)
{
    if ((char)c == 9) {
        int i = 0;
        G9Lv *lv = stk[depth - 1];
        int n = lv->n;
        if (0 < n) {
            G9It *p = lv->items;
            for (; i < n; i++, p++) {
                if (p->kind == 5 && ((p->a8 ^ c) & 0xff) == 0 && p->ac == v)
                    return tbl[p->a4][1];
            }
            return 0;
        }
    }
    return 0;
}
