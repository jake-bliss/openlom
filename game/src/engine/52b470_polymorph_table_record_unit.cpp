#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
int G12UM::polymorph_table_record_unit(G12Sl *s)
{
    int *p;
    G12Lk *l;
    if (s == 0)
        return 0;
    p = polymorph_table_find(s->f20);
    if (p != 0) {
        p[0] = lom_cld(8, &(s->f20));
        p[1] = lom_cld(8, &(s->f00));
        l = s->f529140();
        if (l == 0) {
            p[2] = -1;
            return 1;
        }
        p[2] = lom_cld(8, &(((G12Def *)l)->f10));
        return 1;
    }
#ifdef __LP64__
    G12N10 *np = (G12N10 *)eng_dbg_alloc((int)sizeof(G12N10), eng_dbg_file, 0x3ef, 0);
    if (np == 0)
        return 0;
    np->a = lom_cld(8, &(s->f20));
    np->b = lom_cld(8, &(s->f00));
    l = s->f529140();
    np->c = l == 0 ? -1 : ((G12Def *)l)->f10;
    np->next = head;
    head = np;
    return 1;
#endif
    p = (int *)eng_dbg_alloc(0x10, eng_dbg_file, 0x3ef, 0);
    if (p == 0)
        return 0;
    p[0] = lom_cld(8, &(s->f20));
    p[1] = lom_cld(8, &(s->f00));
    l = s->f529140();
    if (l == 0) {
        p[2] = -1;
        p[3] = (int)head;
        head = (G12N10 *)p;
        return 1;
    }
    p[2] = lom_cld(8, &(((G12Def *)l)->f10));
    p[3] = (int)head;
    head = (G12N10 *)p;
    return 1;
}
