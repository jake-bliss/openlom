#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
extern "C" int _ZN5G6Pl520font_collect_lettersEjiPc(G6Pl5 *k, unsigned b, int c, char *d) __asm__("__ZN6G4CFnt20font_collect_lettersEiiPc");
extern "C" int _ZN8G6ImpArr28graphic_font_collect_lettersEijiPc(G6ImpArr *s, int a, unsigned b, int c, char *d);
extern "C" int _ZN8G6ImpArr28graphic_font_collect_lettersEijiPc(G6ImpArr *s, int a, unsigned b, int c, char *d)
{
    G6Pl5 *k = (G6Pl5 *)s->f492de0(a);
    if (k != 0)
        return _ZN5G6Pl520font_collect_lettersEjiPc(k, b, c, d);
    return 0;
}
#else
void G6ImpArr::graphic_font_collect_letters(int a, unsigned b, int c, char *d)
{
    G6Pl5 *k = (G6Pl5 *)f492de0(a);
    if (k != 0)
        k->font_collect_letters(b, c, d);
}
#endif
