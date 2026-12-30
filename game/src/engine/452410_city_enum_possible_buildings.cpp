#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
void CityQ::city_enum_possible_buildings(GameScript *vm, unsigned tag, lom_svpay payload)
{
    int cur = PF(this, int, 304);
    void *rec;
    BldgC L(f68, f74, f80, 0, cur, PF(this, int, 80), PF(this, int, 80), PF(this, int, 80));
    int *p;
    PF(&L, int, 80) = ( lom_cld ( 8 , & PF(this, int, 80 ) ));
    for (p = g_557310; p < g_557310 + 3; p++) {
        if (((EntQ *)&L)->f43de80(*p) < 0 && f44ede0(&rec, *p, 1, f68)) {
            LOM_PUSH_FIELDS(vm, (1), f80);
            LOM_PUSH_INT_RAISE(vm, (1), (*p));
            LOM_PUSH_INT_RAISE(vm, (1), (1));
            vm->exec_value(tag, payload);
            int old = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (old != 0)
                return;
        }
    }
    cur++;
    if (f44ede0(&rec, 0, cur, f68)) {
        LOM_PUSH_FIELDS(vm, (1), f80);
        LOM_PUSH_FIELDS(vm, (1), 0);
        LOM_PUSH_FIELDS(vm, (1), cur);
        vm->exec_value(tag, payload);
        int old = vm->exit_flag;
        vm->exit_flag = vm->quit_flag;
    }
}
