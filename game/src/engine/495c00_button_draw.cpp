#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
struct E2Cp {
    G6Pl *a;
    int b, c, d, e;
    E2Cp(const E2Cp &o) { g_58364c += 0x14; *this = o; }
    ~E2Cp() { g_58364c -= 0x14; }
};
struct E2Rr {
    int x, y, w, h;
};
struct E2Sk {
    E2Cp *img[2];
    E2Rr rr[2];
};
struct E2Bn {
    E2Sk *sk;
    E2Cp *cp;
    char *str;
    unsigned fl;
    G6Font *font;
};
void G6C3::button_draw(G6Pl *o, int a, int b)
{
    E2Bn *t = (E2Bn *)this;
    unsigned u = (t->fl & 5) != 0;
    o->f496340((G6Pl4 *)t->sk->img[u], a, b, 0);
    if (t->cp != 0) {
        E2Cp cc(*t->cp);
        E2Cp &c = *(E2Cp *)&cc.a;
        E2Sk *s = t->sk;
        int dx = (s->rr[0].w - c.d) / 2;
        int dy = (s->rr[0].h - c.e) / 2;
        if (dx < 0) {
            c.b -= dx;
            dx = 0;
        }
        if (dy < 0) {
            c.c -= dy;
            dy = 0;
        }
        int w = s->rr[u].w;
        if (c.d >= w)
            c.d = w;
        if (c.e >= s->rr[u].h)
            c.e = s->rr[u].h;
        o->f496340((G6Pl4 *)&cc, s->rr[u].x + dx + a, s->rr[u].y + dy + b, 0);
    }
    if (t->font != 0 && t->str != 0) {
        G6R rc(*(G6R *)&t->sk->rr[u]);
        rc.l += a;
        rc.t += b;
        t->font->f47f230(o, t->str, &rc, 2, -1, 0);
    }
}
