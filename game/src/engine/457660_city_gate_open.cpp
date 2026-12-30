#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
struct E1GVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void go();
};
struct E1GSub {
    void f455850(int *, int *, int *, int *, int *) __asm__("__ZN8G3AArmy59army_get5EPiS0_S0_S0_S0_");
};
struct E1GVm : GameScript {
    ScriptValue pop_inline()
    {
        ScriptValue r;
        if (sp < stack_limit) {
            ScriptValue *s = stack;
            int n = sp + 1;
            sp = n;
            r = s[n - 1];
            return r;
        }
        error_code = 6;
        script_report_current_error();
        error_code = 0;
        r.tag = 0;
        error_aux = 0;
        return r;
    }
};
extern E1GSub g_5ae8e8;
extern GameState g_5aa12c;
extern unsigned char g_5ae935;
extern int g_5ae92c;
extern E1GVm *game_script_vm;
extern int generic_event_proc;
extern int g_5a7d88;
int f4026a0(int *a, int *b, int *c, float *d) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define E1PUSH(val)                                                           \
    do {                                                                      \
        ScriptValue sv;                                                             \
        sv.tag = 1;                                                           \
        sv.i = (val);                                                         \
        E1GVm *v = game_script_vm;                                                  \
        if (v->sp != 0) {                                                    \
            ScriptValue *s = v->stack;                                                \
            int n = v->sp - 1;                                               \
            v->sp = n;                                                       \
            s[n] = sv;                                                        \
        } else {                                                              \
            v->error_code = 3;                                                       \
            v->script_report_current_error();                                                     \
            v->error_code = 0;                                                       \
            v->error_aux = 0;                                                       \
        }                                                                     \
    } while (0)
struct E1Gate : Map {
    void city_gate_open();
};
void E1Gate::city_gate_open()
{
    int local_24, local_28, local_20, local_18, local_1c;
    if (g_5ae935 != 8 && g_5ae935 == 7) {
        g_5ae8e8.f455850(&local_24, &local_28, &local_20, &local_18, &local_1c);
        int k = loc_index(local_24, local_28);
        int i = loc_find_id_of_class(k, 0);
        if (i == -1 || i == g_5ae92c) {
            if (local_20 == 0 || local_20 == 4) {
                k = loc_index(local_24 - 1, local_28);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
                k = loc_index(local_24 + 1, local_28);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
            } else {
                k = loc_index(local_24, local_28 - 1);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
                k = loc_index(local_24 + 1, local_28 + 1);
                i = loc_find_id_of_class(k, 0);
                if (i != -1 && i != g_5ae92c) return;
            }
            ArmyUnit *o = g_5aa12c.find_unit(g_5ae92c, 0);
            if (o) {
                o->f41efa0(0x15);
                g_5ae935 = 6;
                ((E1GVt *)o)->go();
                touch_cells2_456fe0(local_24, local_28, local_20);
                cell_mask_edit_456670(local_24, local_28, local_20, 1);
                if (generic_event_proc != 0) {
                    E1PUSH(0);
                    E1PUSH(0);
                    E1PUSH(0xb);
                    game_script_vm->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
                    E1GVm *v = game_script_vm;
                    ScriptValue t = v->pop_inline();
                    float f;
                    int a, b;
                    if (f4026a0((int *)&t, &a, &b, &f) == 0) {
                        v->error_code = 0xe;
                        v->script_report_current_error();
                        v->error_code = 0;
                        v->error_aux = 0;
                    }
                }
            }
        }
    }
}
