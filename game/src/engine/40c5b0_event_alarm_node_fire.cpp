#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56};
#include "../../include/lom/game/core/engine.h"
struct Q {
    void e() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void x(int, int, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
extern int g_555728;
extern int g_578138;
struct ArmyH : ArmyA {
    void event_alarm_node_fire(Q *vm);
};
void ArmyH::event_alarm_node_fire(Q *vm)
{
    g_555728 = ( lom_cld ( 8 , & PF(this, int, 104 ) ));
    g_578138 = 0;
    for (int i = PF(this, int, 96) - 1; i >= 0; i--) {
        int v = (*(int *)((char *)(this) + (lom_cm(lom_cv0, lom_cs0, 15, 0 + lom_ix((8 + i * 4))) - 0)));
        int sp = ((GameScript *)vm)->sp;
        if (sp != 0) {
            int *s = ((int *)((GameScript *)vm)->stack);
            ((GameScript *)vm)->sp = --sp;
            lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (1));
            lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (v));
        } else {
            ((GameScript *)vm)->error_code = 3;
            vm->e();
            ((GameScript *)vm)->error_code = 0;
            ((GameScript *)vm)->error_aux = 0;
        }
    }
    vm->x(PF(this, int, 0), PF(this, int, 8), -PF(this, int, 96));
    g_555728 = -1;
}
