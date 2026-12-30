#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct R4 {
    int l, t, r, b;
};
struct Spr {
    R4 *rect(R4 *, int, int) __asm__("__ZN4I5Sw7sw_rectEPiii");
};
struct Self {
    Spr *s[3];
    int mount_sprites_union_rect(R4 *o, int x, int y);
};
int Self::mount_sprites_union_rect(R4 *o, int x, int y)
{
    R4 b;
    R4 *p;
    int has = s[0] != 0;
    if (has) {
        p = s[0]->rect(&b, x, y);
        o->l = p->l;
        o->t = p->t;
        o->r = p->r;
        o->b = p->b;
    }
    if (s[1] != 0) {
        p = s[1]->rect(&b, x, y);
        int t = p->t, r = p->r, bt = p->b;
        if (has) {
            int l = p->l;
            if (o->l < p->l)
                l = o->l;
            o->l = l;
            if (o->t < t)
                t = o->t;
            o->t = t;
            r = o->r;
            if (o->r < p->r)
                r = p->r;
            o->r = r;
            r = o->b;
            if (o->b < bt)
                r = bt;
            o->b = r;
        } else {
            o->l = p->l;
            o->t = p->t;
            o->r = p->r;
            o->b = p->b;
        }
        has = 1;
    }
    if (s[2] != 0) {
        p = s[2]->rect(&b, x, y);
        int t = p->t, r = p->r, bt = p->b;
        if (has) {
            int l = p->l;
            if (o->l < p->l)
                l = o->l;
            o->l = l;
            l = o->t;
            if (t <= o->t)
                l = t;
            o->t = l;
            r = o->r;
            if (o->r < p->r)
                r = p->r;
            o->r = r;
            r = o->b;
            if (o->b < bt)
                r = bt;
            o->b = r;
            return 1;
        }
        has = 1;
        o->l = p->l;
        o->t = p->t;
        o->r = p->r;
        o->b = p->b;
    }
    return has;
}
