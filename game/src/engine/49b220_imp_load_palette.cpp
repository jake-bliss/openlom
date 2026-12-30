#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
#define G6RS_PAL(r) ((G6Pa *)((G6ImpEnt *)(r))->raw)
#else
#define G6RS_PAL(r) ((r)->pal)
#endif
int G6Sn::imp_load_palette()
{
    unsigned char buf[768];
    G6Pa *pa = G6RS_PAL(a0);
    if (pa == 0)
        return 0;
    for (int i = 0; i < 256; i++) {
        unsigned char *e = pa->ent + i * 4;
        unsigned char c1 = e[1];
        unsigned char c0 = e[0];
        unsigned char c2 = e[2];
        buf[i * 3] = c2;
        buf[i * 3 + 1] = c1;
        buf[i * 3 + 2] = c0;
    }
    a11c = LOM_P2I(((G6Gs *)&g_584ae8)->gfx_find_or_add_palette(buf, (char *)this + ( 24 )));
    return 1;
}
