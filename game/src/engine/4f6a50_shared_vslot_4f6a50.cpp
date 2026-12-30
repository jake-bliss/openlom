#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct G6Pl;
struct G6Sw {
    void imp_player_blit(G6Pl *, int, int, int, int);
};
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_h6_n, lom_h6_on = -1, lom_h6_null;
#endif
struct K4f6a50 {
    void m(int, int, int, int, int);
};
struct T4f6a50 {
    virtual void vp_();
    char p[0x28];
    char lom_gap_0[40]; K4f6a50 *f2c;
};
struct Holder6 : T4f6a50 {
    virtual int vslot4(lom_iptr a, int b, int c);
};
int Holder6::vslot4(lom_iptr a, int b, int c)
{
#ifdef __LP64__
    if (lom_h6_on < 0) lom_h6_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_h6_on && ++lom_h6_n % 200 == 1) lom_log(1, "trace_h6 n=%d this=%p f2c=%p nullcount=%d a=%lx b=%d c=%d L88=%lx L80=%lx L96=%lx", lom_h6_n, (void *)this, (void *)f2c, lom_h6_null, a, b, c, ((long *)this)[11], ((long *)this)[10], ((long *)this)[12]);
    if (f2c == 0) lom_h6_null++;
#endif
    if (f2c == 0)
        return 0;
#ifdef __LP64__
    ((G6Sw *)f2c)->imp_player_blit((G6Pl *)a, b, c, -1, 1);
#else
    f2c->m(a, b, c, -1, 1);
#endif
    return 1;
}

__asm__(".weak_definition __ZTV7Holder6");
