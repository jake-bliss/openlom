#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Nl::spell_queue_add_request(G9Pk *src, int a, int b)
{
    G9Ln *n = new G9Ln;
    if (n == 0)
        return 0;
    n->d = *src;
    lom_cst(8, &(n->f3c),  (a));
    lom_cst(8, &(n->f40),  (b));
    G9Ln *o = h0;
    h0 = n;
    n->f44 = LOM_P2I(o);
    return 1;
}
#ifdef __LP64__
extern "C" void lom_spell_push(void *nl, const void *src, int tag, unsigned long val)
{
    G9Nl *s = (G9Nl *)nl;
    if (s->spell_queue_add_request((G9Pk *)src, tag, 0))
        *(unsigned long *)((char *)s->h0 + LOM_SZ(0x40, 128)) = val;
}
#endif
