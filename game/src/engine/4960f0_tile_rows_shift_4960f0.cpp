#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_58364c;
struct __attribute__((aligned(8))) D1R5 {
    int f0; char lom_gap_0[4]; int  f4; int  f8; int  fc; int  f10;
    D1R5()
    {
        g_58364c += 0x14;
        lom_cst(8, &(f0),  (0));
        f10 = 0;
        fc = 0;
        f8 = 0;
        f4 = 0;
    }
    ~D1R5() { g_58364c -= 0x14; }
};
struct D1Tw {
    void f496340(D1R5 *r, int x, int y, int z) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
    void tile_rows_shift(D1R5 *r, int x, int y, int n, int sh);
};
void D1Tw::tile_rows_shift(D1R5 *r, int x, int y, int n, int sh)
{
    D1R5 loc;
    int step = r->f10;
    int q = n / step;
    int rem = n % step;
    if (sh != 0) {
        int s = sh % step;
        if (s < 0)
            s += step;
        int rest = step - s;
        loc = *r;
        loc.f8 += s;
        loc.f10 = rest;
        f496340(&loc, x, y, 0);
        y += rest;
        q = (n - rest) / r->f10;
        rem = (n - rest) % r->f10;
    }
    int i = 0;
    if (0 < q) {
        do {
            f496340(r, x, i * r->f10 + y, 0);
            i++;
        } while (i < q);
    }
    if (rem != 0) {
        int st = r->f10;
        loc = *r;
        loc.f10 = rem;
        f496340(&loc, x, q * st + y, 0);
    }
}
