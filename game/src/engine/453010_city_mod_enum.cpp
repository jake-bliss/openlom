#include "../../include/lom/unit.h"
#include "../../include/lom/game/city/city_records.h"
#include "../../include/lom/lp64.h"
struct B453340 {
    int d[2];
};
extern B453340 *g_5792f8;
struct G2dTgt : GameScript {};
void __cdecl city_mod_enum(G2dCity *c, G2dTgt *t, int a, lom_svpay b)
{
    if (c == 0)
        return;
    G2dMod *m = c->f348;
    while (m != 0) {
        B453340 *saved = g_5792f8;
        g_5792f8 = (B453340 *)m;
        t->exec_value_sv_2(a, b);
        g_5792f8 = saved;
        int old = t->exit_flag;
        t->exit_flag = t->quit_flag;
        if (old != 0)
            break;
        m = m->next;
    }
}
