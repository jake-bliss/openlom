#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_573428;
extern int rand_schrage_a;
extern int rand_modulus;
extern int rand_schrage_q;
extern int rand_schrage_r;
extern "C" int __cdecl game_rand_range(int lo, int hi)
{
    int s = g_573428;
    int d = rand_schrage_q;
    int v = s % d * rand_schrage_a - s / d * rand_schrage_r;
    int w = v >= 0 ? v : rand_modulus + v;
    g_573428 = w;
    int n = hi - lo + 1;
    if (n <= 1)
        return lo;
    return (unsigned)w % (unsigned)n + lo;
}
