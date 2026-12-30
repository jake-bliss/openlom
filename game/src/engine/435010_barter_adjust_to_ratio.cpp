#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/lp64.h"
extern char player_table[];
struct __attribute__((aligned(8))) D3Pl435010 {
    char p0[0xcfc];
    char lom_gap_0[68]; int fcfc;
    char pd00[4];
    int fd04;
    int fd08;
};
struct D3Sl435010 {
    short n;
    short p2;
    char k;
    int f434680(void *self, int p) __asm__("__ZN10D3It43468024barter_item_market_valueEli");
};
struct D3Bal435010 {
    char p0[8];
    int f8;
    int fc;
    int barter_side_market_value(int p, int w) __asm__("__ZN9G2aBarter24barter_side_market_valueEii");
    D3Sl435010 *barter_item_slot(int p, int x, int y) __asm__("__ZN9G2aBarter16barter_item_slotEiii");
    int barter_adjust_to_ratio(int p, int target);
};
int D3Bal435010::barter_adjust_to_ratio(int p, int target)
{
    D3Pl435010 *pl;
    int y, x, v, b, a, lim, step, r0, r1, t, t2;
    if (p == f8) {
        if (fc >= 0 && fc < 0x10)
            pl = LOM_I2P(D3Pl435010 *, ( ( lom_ix ( fc * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + LOM_P2I(&player_table));
        else
            pl = 0;
    } else {
        if (p != fc)
            return 0;
        if (f8 >= 0 && f8 < 0x10)
            pl = LOM_I2P(D3Pl435010 *, ( ( lom_ix ( f8 * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + LOM_P2I(&player_table));
        else
            pl = 0;
    }
    a = barter_side_market_value(p, 0) << 8;
    b = barter_side_market_value(p, 1) << 8;
    if (b <= 0)
        return 0;
    t = a << 8;
    if (t / b >= target)
        return 1;
    y = 0;
    do {
        x = 0;
        do {
            D3Sl435010 *s = barter_item_slot(p, x, y);
            switch (s->k) {
            case 1:
                v = s->n;
                lim = pl->fcfc;
                break;
            case 2:
                v = s->n;
                lim = pl->fd04;
                break;
            case 3:
                v = s->n;
                lim = pl->fd08;
                break;
            default:
                v = 0;
            }
            if (v != 0) {
            if (x == 1) {
                while (s->n > 2) {
                    step = s->n / 3;
                    if (step < 2)
                        step = 1;
                    r0 = s->f434680(this, p);
                    s->n -= (short)step;
                    r1 = s->f434680(this, p);
                    b += (r1 << 8) - (r0 << 8);
                    if (b <= 0 || t / b >= target)
                        return 1;
                }
            } else {
                int cap = lim >> 8;
                if (v < cap) {
                    while (s->n < cap) {
                        step = s->n / 3;
                        if (step < 2)
                            step = 1;
                        if (s->n + step > cap)
                            step = (lim - (s->n << 8)) >> 8;
                        r0 = s->f434680(this, p);
                        s->n += (short)step;
                        r1 = s->f434680(this, p);
                        a += (r1 << 8) - (r0 << 8);
                        t = a << 8;
                        if (t / b >= target)
                            return 1;
                    }
                }
            }
            }
            x++;
        } while (x < 2);
        y++;
    } while (y < 7);
    return 0;
}
