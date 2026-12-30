#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/army_unit.h"
struct Tbl {
    int pad, n;
    char *base;
};
extern Tbl g_5cd2ec;
struct Grp {
    void fin(int);
};
struct Ent {
    void fin(int) __asm__("__ZN8G1CArmyC13army_teleportEi");
};
struct Self : Entity {
    void bldg_helper_448e40(int p);
};
void Self::bldg_helper_448e40(int p)
{
    if (p < 0)
        return;
    char *g = PF(this, char *, 144);
    unsigned off = LOM_UOFF0;
    int cnt = 0;
    unsigned lc = 0;
#ifdef __LP64__
    unsigned m = 0;
#else
    unsigned m = off;
#endif
    if (g != 0) {
        int i = 0;
        char *tb = g_5cd2ec.base;
        if (0 < LOM_UCOUNT(g)) {
            do {
                int k = PF(g, int, off + 0xc4);
                char *o;
                if (k < 0 || k >= g_5cd2ec.n || tb == 0)
                    o = 0;
                else
                    o = tb + k * 1000;
                if (o != 0) {
                    int v = PF(g, int, LOM_ROWF(off, 0xd0));
                    if (3 < v) {
                        lc |= 1 << (i & 31);
                        cnt++;
                        PF(g, int, LOM_ROWF(off, 0xd0)) = v - 4;
                        tb = g_5cd2ec.base;
                    }
                }
                g = PF(this, char *, 144);
                i++;
                off += LOM_ROWSTEP;
                m = lc;
            } while (i < LOM_UCOUNT(g));
        }
    }
    if (0 < cnt) {
        char *h = PF(this, char *, 144);
        if (cnt <= LOM_UCOUNT(h)) {
            if (cnt < LOM_UCOUNT(h)) {
                int id;
                if (((ArmyUnit *)h)->army_tu_414e50_2(~m, &id)) {
                    Entity *q = g_state.find(id, 0);
                    if (q) {
                        ((Ent *)q)->fin(p);
                        return;
                    }
                }
            } else {
                stationed_army() = 0;
                ((Ent *)h)->fin(p);
            }
        }
    }
}
