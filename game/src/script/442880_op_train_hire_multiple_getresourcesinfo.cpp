#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
void __cdecl op_train_hire_multiple_getresourcesinfo(GameScript *vm)
{
    int f08 = 1, fg = 1, fcf = 1, f00 = 1, ok = 1, f04 = 1;
    int c, d, z;
    int fx;
    float ff;
    int ra[5], rb[5];
    EngKind7 *k;
    {
        ScriptValue a = vm->pop();
        if (!script_value_decode(&a, &c, &fx, &ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue a = vm->pop();
        if (!script_value_decode(&a, &d, &fx, &ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue a = vm->pop();
        if (!script_value_decode(&a, &z, &fx, &ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    if (!fetch_kind7(vm, &k))
        return;
    if (!((W4c2K7 *)k)->f4414a0(z, 0, ra))
        ok = 0;
    if (!((W4c2K7 *)k)->f4414a0(z, 1, rb))
        ok = 0;
    int o = LOM_LINKIDX(((Entity *)k)->get_link());
    Player *pl = (o >= 0 && o < 16) ? (Player *)&g_players[o] : 0;
    int v = W4C2_FLD(pl, 3400);
    v = v < 0 ? 0 : v >> 8;
    if (d * rb[2] + c * ra[2] > v * 0x100)
        f04 = 0;
    v = W4C2_FLD(pl, 3392);
    v = v < 0 ? 0 : v >> 8;
    if (v * 0x100 < d * rb[0] + c * ra[0])
        fcf = 0;
    v = W4C2_FLD(pl, 3404);
    v = v < 0 ? 0 : v >> 8;
    if (v * 0x100 < d * rb[3] + c * ra[3])
        f08 = 0;
    Entity *bl = g_state.find(W4C2_FLD(k, 256), 3);
    unsigned u;
    if (bl) {
        int t = (*(int *)((char *)(void *)((lom_iptr)(bl) | 0) + (328)));
        u = t & ((t < 0) - 1);
    } else {
        int t = ((W4c2B4bfdf0 *)pl)->player_sum_initiates();
        if (t < 0)
            u = 0;
        else
            u = ((W4c2B4bfdf0 *)pl)->player_sum_initiates();
    }
    int gf = fg;
    if ((int)(u * 0x100) < d * rb[4] + c * ra[4])
        gf = 0;
    v = W4C2_FLD(pl, 3396);
    v = v < 0 ? 0 : v >> 8;
    int ff0 = f00;
    if (v * 0x100 < d * rb[1] + c * ra[1])
        ff0 = 0;
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((f04 ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((fcf ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((f08 ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((gf ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((ff0 ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((ok ? -1 : 0))); } else { (vm)->raise_error(3); } } while (0);
}
