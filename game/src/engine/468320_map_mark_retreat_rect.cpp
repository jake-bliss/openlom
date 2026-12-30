#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/loccell.h"
extern int combat_attacker_player;
struct G3KGrid : Map {
    void map_mark_retreat_rect(int a, int x0, int x1, int y0, int y1, unsigned m, int k);
};
void G3KGrid::map_mark_retreat_rect(int a, int x0, int x1, int y0, int y1, unsigned m, int k)
{
    unsigned f = (a != combat_attacker_player) ? 0x800 : 0x400;
    if (x0 < 0) x0 = 0;
    if (x1 >= this->lw) x1 = this->lw - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= this->lh) y1 = this->lh - 1;
    for (; y0 <= y1; y0++) {
        for (int x = x0; x <= x1; x++) {
            if (m == 0) {
#ifdef __LP64__
                unsigned *p = &(*(unsigned *)(((char *)(void *)((lom_iptr)((lom_cld(8, &PF(this, int, 184)))) | 0) + (long)(y0 * this->lw + x) * (long)sizeof(LomLocCell)) + sizeof(void *)));
#else
                unsigned *p = (unsigned *)(PF(this, int, 0x64) + 4 + (y0 * PF(this, int, 0x6c) + x) * 8);
#endif
                *p |= f;
            } else {
                int i = y0 * this->lw + x;
                if (k == -1) i = map_search_rings_for_free_loc(i, m);
                else i = ct_ring(i, m, k);
                if (i < 0) i = y0 * this->lw + x;
#ifdef __LP64__
                unsigned *p = &(*(unsigned *)(((char *)(void *)((lom_iptr)((lom_cld(8, &PF(this, int, 184)))) | 0) + (long)(i) * (long)sizeof(LomLocCell)) + sizeof(void *)));
#else
                unsigned *p = (unsigned *)(PF(this, int, 0x64) + 4 + i * 8);
#endif
                *p |= f;
            }
        }
    }
}
