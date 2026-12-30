#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_sw_n, lom_sw_on = -1, lom_sw_ok, lom_sw_nosrc, lom_sw_nos;
#endif
int G6Sw::imp_player_blit(G6Pl *dst, int a, int b, int c, int d)
{
    a2c &= ~1;
#ifdef __LP64__
    if (lom_sw_on < 0) lom_sw_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_sw_on && ++lom_sw_n % 200 == 1) lom_log(1, "trace_sw n=%d this=%p dst=%p a=%d b=%d c=%d d=%d a1c=%p src=%p ok=%d nosrc=%d nos=%d", lom_sw_n, (void *)this, (void *)dst, a, b, c, d, (void *)a1c, (void *)sk.src, lom_sw_ok, lom_sw_nosrc, lom_sw_nos);
    if (!(a1c && sk.src && sk.src->h)) lom_sw_nosrc++;
#endif
    if (a1c && sk.src && sk.src->h) {
        G6Dds *s = imp_player_get_surface();
        if (s) {
            G6Pl obj(s, (G6O2 *)sk.src, (G6O3 *)a1c);
            if (obj.a0) {
#ifdef __LP64__
                if (*(lom_iptr *)&sk.a0)
                    LOM_X10SET(obj, *(lom_iptr *)&sk.a0);
#else
                if (sk.a0)
                    LOM_X10SET(obj, sk.a0);
#endif
#ifdef __LP64__
                int fl = ((G6Sn *)sk.src)->a120;
#else
                int fl = *(int *)((char *)sk.src + 0x120);
#endif
                G6Pl4 r(&obj, 0, 0, a1c->w, a1c->h);
                if (fl >= 0)
                    dst->f496880(&r, a, b, 0, fl);
                else
                    dst->f496340(&r, a, b, 0);
                if (c >= 0)
                    dst->f495640(&r, a, b, c, 0, fl, d);
#ifdef __LP64__
                lom_sw_ok++;
#endif
                return 1;
            }
        }
    }
    return 0;
}
