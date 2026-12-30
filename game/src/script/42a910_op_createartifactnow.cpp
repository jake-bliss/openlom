#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/ops_w4c1.h"
#include "../../include/lom/uslot.h"
void __cdecl op_createartifactnow(GameScript *vm)
{
    int a, b, fx;
    float ff;
    char *u;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (script_value_decode(&v, &a, &fx, &ff)) {
        v = ((W2c1VM *)g)->pop_raise_inline();
        if (script_value_decode(&v, &b, &fx, &ff)) {
            if (fetch_unit(g, (EngUnit **)&u)) {
                if (b < 0 || b >= LOM_UCOUNT(u)) {
                    g->set_error_message(g_555df8);
                } else {
                    char *o = ((W4c1C427d10 *)g_5cd340)->art_type_table_get(a);
                    if (o != 0 && ((W4c1C42d410 *)o)->f42d410() != 0)
                        return;
                    int *art = ((W4c1C428080 *)(USLOT(u, b)))->art_list_create_artifact(a);
                    if (art == 0) {
                        g->set_error_message(g_555e08);
                        return;
                    }
                    art[4] |= 1 << (*(int *)(u + (144)) + 8);
                    int *t = f427b80(*art);
                    if ((*(unsigned char *)((char *)t + (32)) & 0x10) != 0)
                        ((W4c1C4282a0 *)(USLOT(u, b)))->art_list_set_wielded(LOM_UREALID(u), b, art[3], 1);
                    int r = art[3];
                    if (g->sp == 0) {
                        g->throw_error(3);
                    } else {
                        int n = g->sp - 1;
                        g->sp = n;
                        ScriptValue *s = g->stack;
                        lom_cst(8, &(s[n].tag),  (1));
                        lom_cst(8, &(s[n].i),  (r));
                    }
                }
            }
            return;
        }
    }
    g->error_code = 0xe;
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
