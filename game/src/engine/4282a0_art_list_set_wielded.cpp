#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/g1crec.h"
static inline void g1d_fire(G1DNode *n, int a, int b, int off)
{
    G1DDef *d = h427b80(n->id);
    n->art_node_run_script(a, b, G1C(d, unsigned, off), (int *)G1C(d, lom_iptr, (off) + 4));
}
int G1DSelf::art_list_set_wielded(int a, int b, int key, int mode)
{
    G1DNode *n = art_list_find_by_key(key);
    if (n == 0)
        return 0;
    this->f48 = -1;
    this->f24 |= 8;
    if (mode == 0) {
        if ((n->f10 & 0x1f) == 0)
            return 0;
        n->f10 &= 0xffffffe0;
        g1d_fire(n, a, b, 0x2c);
        return 1;
    }
    if ((n->f10 & 0x1f) != 0)
        return 0;
    G1DDef *d0 = h427b80(n->id);
    unsigned lo = PF(d0, unsigned, 32);
    lo &= 0x1f;
    if (lo == 0)
        return 0;
    if (PF(h427b80(n->id), unsigned char, 32) & 0x10) {
        n->f10 |= lo;
        g1d_fire(n, a, b, 0x24);
        return 1;
    }
    G1DOwner *o = f521e00();
    if (o == 0)
        return 0;
    unsigned m2 = 1 << o->f20;
    unsigned m1 = 1 << o->f1c;
    if ((PF(d0, unsigned, 36) & m1) == 0)
        return 0;
    if ((PF(d0, unsigned, 40) & m2) == 0)
        return 0;
    unsigned acc = 0;
    G1DNode *sel = 0;
    G1DNode *p;
    if (lo & 8) {
        for (p = head; p; p = p->next) {
            if ((p->f10 & 3) != 0) {
                acc |= p->f10 & 3;
                sel = p;
            }
        }
        unsigned v;
        if (acc == 3) {
            sel->f10 &= 0xffffffe0;
            g1d_fire(sel, a, b, 0x2c);
            v = n->f10 | 1;
        } else if (acc == 0) {
            v = n->f10 | 1;
        } else {
            v = n->f10 | (acc ^ 3);
        }
        n->f10 = v;
        g1d_fire(n, a, b, 0x24);
        return 1;
    }
    if (lo & 4) {
        for (sel = head; sel; sel = sel->next) {
            if ((sel->f10 & 3) != 0) {
                sel->f10 &= 0xffffffe0;
                g1d_fire(sel, a, b, 0x2c);
            }
        }
        n->f10 |= 3;
        g1d_fire(n, a, b, 0x24);
        return 1;
    }
    for (p = head; p; p = p->next) {
        unsigned t = p->f10 & 3;
        if (t != 0) {
            acc |= t;
            if ((lo & t) != 0)
                sel = p;
        }
    }
    if (sel != 0) {
        if ((PF(h427b80(sel->id), unsigned char, 32) & 8) == 0 || acc == 3) {
            sel->f10 &= 0xffffffe0;
            g1d_fire(sel, a, b, 0x2c);
        } else {
            sel->f10 = (sel->f10 & 0xfffffffc) | (~sel->f10 & 3);
        }
    }
    n->f10 |= lo;
    g1d_fire(n, a, b, 0x24);
    return 1;
}
