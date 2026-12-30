#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
struct TnLnk {
    int w[8];
    TnLnk *next;
};
extern char g_5844c8[];
void G8Tn::player_enum_historic_events(G8Vm *vm, int a, lom_svpay b)
{
    lom_iptr p = G2C(lom_iptr, 3432);
    while (p != 0) {
        *(lom_iptr *)&g_5844c8 = p;
        vm->f4d05e0(a, b);
        int t = vm->f6c;
        vm->f6c = vm->f70;
        if (t != 0)
            break;
        p = (lom_iptr)((TnLnk *)p)->next;
    }
}
