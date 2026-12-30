#include "../../include/lom/unit.h"
#ifdef __LP64__
#include "../../include/lom/game/core/pools.h"
unsigned __cdecl fwrite_539660(const void *, int, int, int *);
#ifdef __LP64__
struct DefK {
    void *vt;
    int kind;
};
#endif
struct N1 {
    char w(int *) __asm__("__ZN5G12Ob16unit_effect_saveEPv");
};
struct N2 {
    char w(int *) __asm__("__ZN4Self13art_node_saveEPv");
};
struct Sub {
    virtual int v0();
    virtual int wr(int *);
};
struct Self {
    unsigned unit_save_slot(int *f);
};
unsigned Self::unit_save_slot(int *f)
{
    char *self = (char *)this;
#ifdef __LP64__
    {
        G12St *g = (G12St *)this;
        int rec[0x13];
        for (int q = 0; q < 0x13; q++)
            rec[q] = 0;
        rec[0] = g->f0;
        rec[1] = g->f4;
        rec[2] = g->f8;
        rec[3] = g->fc;
        rec[4] = g->f10;
        rec[5] = g->f14 != 0 ? 1 : 0;
        rec[8] = g->f20;
        rec[9] = g->f24;
        __builtin_memcpy(&rec[10], g->z, 0x20);
        rec[18] = g->f48;
        if (fwrite_539660(rec, 0x4c, 1, f) != 1)
            return 0;
    }
#else
    if (fwrite_539660(this, 0x4c, 1, f) != 1)
        return 0;
#endif
    int tmp;
#ifdef __LP64__
    if (((G12St *)this)->f14 != 0) {
        tmp = ((DefK *)((G12St *)this)->f14)->kind;
        if (fwrite_539660(&tmp, 4, 1, f) != 1)
            return 0;
        if (((Sub *)((G12St *)this)->f14)->wr(f) == 0)
            return 0;
    }
#else
    if (PF(self, int, 0x14) != 0) {
        tmp = PF(PF(self, char *, 0x14), int, 4);
        if (fwrite_539660(&tmp, 4, 1, f) != 1)
            return 0;
        if (PF(self, Sub *, 0x14)->wr(f) == 0)
            return 0;
    }
#endif
    G12Eff *p = (G12Eff *)((G12St *)this)->f18;
    int n = 0;
    for (; p != 0; p = p->next)
        n++;
    if (fwrite_539660(&n, 4, 1, f) != 1)
        return 0;
    for (p = (G12Eff *)((G12St *)this)->f18; p != 0; p = p->next) {
        if (((N1 *)p)->w(f) == 0)
            return 0;
    }
    G12N14 *p2 = ((G12St *)this)->f1c;
    int m = 0;
    for (; p2 != 0; p2 = p2->next)
        m++;
    if (fwrite_539660(&m, 4, 1, f) == 1) {
        p2 = ((G12St *)this)->f1c;
        if (p2 == 0)
            return 1;
        do {
            if (((N2 *)p2)->w(f) == 0)
                return 0;
            p2 = p2->next;
        } while (p2 != 0);
        return 1;
    }
    return 0;
}
#else
#include "../../include/lom/game/core/engine.h"
unsigned __cdecl fwrite_539660(const void *, int, int, int *);
struct N1 {
    char w(int *);
};
struct N2 {
    char w(int *);
};
struct Sub {
    virtual int v0();
    virtual int wr(int *);
};
struct Self {
    unsigned unit_save_slot(int *f);
};
unsigned Self::unit_save_slot(int *f)
{
    char *self = (char *)this;
    if (fwrite_539660(this, 0x4c, 1, f) != 1)
        return 0;
    int tmp;
    if (PF(self, int, 0x14) != 0) {
        tmp = PF(PF(self, char *, 0x14), int, 4);
        if (fwrite_539660(&tmp, 4, 1, f) != 1)
            return 0;
        if (PF(self, Sub *, 0x14)->wr(f) == 0)
            return 0;
    }
    char *p = PF(self, char *, 0x18);
    int n = 0;
    for (; p != 0; p = PF(p, char *, 0x1c))
        n++;
    if (fwrite_539660(&n, 4, 1, f) != 1)
        return 0;
    for (p = PF(self, char *, 0x18); p != 0; p = PF(p, char *, 0x1c)) {
        if (((N1 *)p)->w(f) == 0)
            return 0;
    }
    p = PF(self, char *, 0x1c);
    int m = 0;
    for (; p != 0; p = PF(p, char *, 0x14))
        m++;
    if (fwrite_539660(&m, 4, 1, f) == 1) {
        p = PF(self, char *, 0x1c);
        if (p == 0)
            return 1;
        do {
            if (((N2 *)p)->w(f) == 0)
                return 0;
            p = PF(p, char *, 0x14);
        } while (p != 0);
        return 1;
    }
    return 0;
}
#endif
