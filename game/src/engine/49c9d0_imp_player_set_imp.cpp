#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_sc_n;
#endif
int G6Sw::imp_player_set_imp(G6Ho *h)
{
#ifdef __LP64__
    if (getenv("LOM_TRACE_LOC") && ++lom_sc_n <= 20) lom_log(1, "trace_sc n=%d this=%p h=%p hh=%p", lom_sc_n, (void *)this, (void *)h, h ? (void *)h->h : (void *)0);
#endif
    imp_player_reset();
    sk.src = h;
    lom_cst(8, &(ac),  (0));
    lom_cst(8, &(a8),  (0));
    imp_player_set_sequence(0);
    imp_player_create_surface();
    return 1;
}
