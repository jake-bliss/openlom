#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
struct N4b9940 {
    int f0, f4;
    void *f8;
    int fc, f10;
    N4b9940 *next;
};
struct T4b9940 {
    N4b9940 *head;
    void *sprite_effect_palette_acquire(lom_iptr a, lom_iptr b, int c, int *found);
};
void *T4b9940::sprite_effect_palette_acquire(lom_iptr a, lom_iptr b, int c, int *found)
{
    N4b9940 *n;
    for (n = head; n != 0; n = n->next) {
        if (n->f0 == (int)a && n->f4 == (int)b && n->fc == c) {
            n->f10++;
            *found = 1;
            return n->f8;
        }
    }
    n = (N4b9940 *)eng_dbg_alloc(LOM_SZ(0x18, (int)sizeof(N4b9940)), eng_dbg_file, 0x3ef, 0);
    if (n == 0)
        return 0;
    n->f0 = (int)a;
    n->f4 = (int)b;
    n->fc = c;
    n->f8 = eng_dbg_alloc(0x200, eng_dbg_file, 0x3fa, 0);
    n->f10 = 1;
    n->next = head;
    head = n;
    *found = 0;
    return n->f8;
}
