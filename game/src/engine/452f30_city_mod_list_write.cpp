#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct N452f {
    char p[0x24];
    N452f *next;
    int w(void *fp) __asm__("__ZN7T452d8014city_mod_writeEPv");
};
struct P452f {
    char p[0x348];
    N452f *head;
};
#ifdef __LP64__
struct ChainNode {
    char p[0x24];
    ChainNode *next;
};
struct ChainOwner {
    char p[0x348];
    char lom_gap_0[704]; ChainNode *chain;
};
#define HEAD452F(p) ((N452f *)((ChainOwner *)(p))->chain)
#else
#define HEAD452F(p) ((p)->head)
#endif
int __cdecl city_mod_list_write(P452f *p, void *fp)
{
    int n = 0;
    N452f *c;
    for (c = HEAD452F(p); c != 0; c = c->next, n++)
        ;
    if (eng_fwrite(&n, 4, 1, fp) != 1)
        return 0;
    for (c = HEAD452F(p); c != 0; c = c->next, n++) {
        if (!c->w(fp))
            return 0;
    }
    return 1;
}
