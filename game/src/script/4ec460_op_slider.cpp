#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap3.h"

#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
struct W4c5Slider {
    int o[3];
    int cnt;
    int a[6];
    int b[6];
    ScriptValue sv;
    int last;
};
void __cdecl op_slider(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    W4c5Slider L;
    ScriptValue v;
    int jx;
    float jf;
    memset(&L, 0, sizeof L);
    v = g->pop();
    if (script_value_decode(&v, &L.cnt, &jx, &scr)) {
        v = g->pop();
        if (script_value_decode(&v, &L.last, &jx, &scr)) {
            ScriptValue t;
            if (g->sp < g->stack_limit) {
                ScriptValue *s = g->stack;
                int n = g->sp + 1;
                g->sp = n;
                t = s[n - 1];
            } else {
                g->throw_error(6);
                t.tag = 0;
            }
            L.sv.tag = t.tag;
            LOM_SVW(L.sv, LOM_SVV(t));
            if (5 < L.cnt) {
                g->set_error_message(g_573044);
                if (g->sp != 0) {
                    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (-1)); } else { (g)->throw_error(3); } } while (0);
                    return;
                }
                g->raise_error(3);
                return;
            }
            if (-1 < L.cnt) {
                int *p = L.b + ((lom_cm(lom_offmap3_v, lom_offmap3_s, 3, 40 + lom_ix(L.cnt) * 4) - 40) / 4);
                int k = L.cnt;
                do {
                    v = g->pop();
                    if (!script_value_decode(&v, p, &jx, &scr))
                        goto bad;
                    k--;
                    p--;
                } while (-1 < k);
                if (-1 < L.cnt) {
                    p = L.a + ((lom_cm(lom_offmap3_v, lom_offmap3_s, 3, 16 + lom_ix(L.cnt) * 4) - 16) / 4);
                    k = L.cnt;
                    do {
                        v = g->pop();
                        if (!script_value_decode(&v, p, &jx, &scr))
                            goto bad;
                        k--;
                        p--;
                    } while (-1 < k);
                }
            }
            v = g->pop();
            if (script_value_decode(&v, &L.o[2], &jx, &scr)) {
                v = g->pop();
                if (!script_value_decode(&v, &L.o[1], &jx, &scr)) {
                    g->raise_error(0xe);
                    return;
                }
                v = g->pop();
                if (!script_value_decode(&v, &L.o[0], &jx, &scr)) {
                    g->raise_error(0xe);
                    return;
                }
                int r = ((W4c5B492100 *)imp_table)->graphic_new_slider(L.o);
                ((W4c5B4ecc30 *)g)->f4ecc30(r);
                return;
            }
        bad:
            g->throw_error(0xe);
            return;
        }
    }
    g->throw_error(0xe);
}
