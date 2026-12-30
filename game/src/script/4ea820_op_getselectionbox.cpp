#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct L4ea470V {
    unsigned t;
    lom_iptr p;
};
struct L4ea470 {
    L4ea470V f4ea470(int idx, int kind) __asm__("__ZN4G9Lt7f4ea470Eii");
};
#endif

void __cdecl op_getselectionbox(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int x18, x14, jx;
    float f1, f2;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (script_value_decode(&v, &x18, &jx, &f1)) {
        v = ((W2c2VM *)g)->pop_raise_inline();
        if (script_value_decode(&v, &x14, (int *)&f1, &f2)) {
            v = ((W2c2VM *)g)->pop_raise_inline();
            if (script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f1, &f2)) {
                int *o = ((W4c5B492820 *)imp_table)->graphic_get_selection_box(LOM_SLOT(vm));
                if (o == 0) {
                    g->set_error_message(g_572af0);
                    if (g->sp != 0) {
                        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (0)); } else { (g)->throw_error(3); } } while (0);
                        return;
                    }
                } else {
#ifdef __LP64__
                    L4ea470V r = ((L4ea470 *)o)->f4ea470(x14, x18);
                    int t = r.t;
                    lom_iptr pl = r.p;
#else
                    int *p = ((W4c5B4ea470 *)o)->f4ea470((int *)&v, x14, x18);
                    int t = p[0];
                    int pl = p[1];
#endif
                    if (g->sp != 0) {
                        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((t))); lom_sv_put((g)->stack[_n], (pl)); } else { (g)->throw_error(3); } } while (0);
                        return;
                    }
                }
                g->throw_error(3);
                return;
            }
        }
    }
    g->throw_error(0xe);
}
