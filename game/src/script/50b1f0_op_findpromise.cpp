#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
#include "../../include/lom/lp64.h"
extern char g_5739bc[];
extern char g_57399c[];
#define FP_POPR(g, a) \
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
struct B50a570 { LOM_VPI f50a570(int, int) __asm__("__ZN5G11Hd19treaty_find_promiseEii"); };
struct W50fQ : GameScript {
    void f40adb0(ScriptValue *out) __asm__("__lom_abi_bc09d13cdd");
};
void __cdecl op_findpromise(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    struct Fr {
        int a; int  x; int  y;
        float fl;
        int ix;
        ScriptValue v;
    } f;
    FP_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.x, &f.ix, &f.fl)) {
        g->raise_error(0xe);
        return;
    }
    FP_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.y, (int *)&f.fl, (float *)&f.ix)) {
        g->raise_error(0xe);
        return;
    }
    ((W50fQ *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, &f.a, (int *)&f.fl, (float *)&f.ix)) {
        g->throw_error(0xe);
        return;
    }
    ((W50fQ *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, LOM_SLOT_ADDR(vm), (int *)&f.fl, (float *)&f.ix)) {
        g->throw_error(0xe);
        return;
    }
    int id = *LOM_SLOT_ADDR(vm);
    EngPlayerRec *pl = (id >= 0 && id < 16) ? &g_players[id] : 0;
    if (pl == 0) {
        g->set_error_message(g_5739bc);
        return;
    }
    char *rec = (f.a >= 0 && f.a < 16) ? (char *)pl + (3440) + ((lom_ix(f.a * 136) - 0) / 136 * 152 + 0) : 0;
    if (rec == 0) {
        g->set_error_message(g_57399c);
        return;
    }
    if (((B50a570 *)rec)->f50a570(f.y, f.x) == 0)
        vm_push_tp(g, 1, 0);
    else
        vm_push_tp(g, 1, -1);
}
