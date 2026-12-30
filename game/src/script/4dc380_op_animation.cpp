#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
#define AN_POPR(g, a) \
    do { \
        if ((g)->sp < (g)->stack_limit) { \
            ScriptValue *_s = (g)->stack; \
            int _n = (g)->sp + 1; \
            (g)->sp = _n; \
            (a) = _s[_n - 1]; \
        } else { \
            (g)->raise_error(6); \
            (a).tag = 0; \
        } \
    } while (0)
void __cdecl op_animation(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    struct Fr {
        int a; int  b; int  c; int  d;
        float fc; float  f10;
        ScriptValue v;
    } f;
    AN_POPR(g, f.v);
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.f10, &f.fc)) {
        g->throw_error(0xe);
        return;
    }
    AN_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.a, (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    AN_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.b, (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    AN_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.c, (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    AN_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.d, (int *)&f.fc, &f.f10)) {
        g->raise_error(0xe);
        return;
    }
    int e = *LOM_SLOT_ADDR(vm);
    int r = ((B492030_d2 *)imp_table)->graphic_new_animation(f.d, f.c, f.b, f.a, e);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r))); } else { (g)->raise_error(3); } } while (0);
}
