#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
void __cdecl op_getincomeexpense(GameScript *vm)
{
    ScriptValue v;
    struct { int f2; float f1; int pad[2]; } T;
    int d, r0, r1, r2, r3, r4, r5;
    GameScript *g = vm;
    W4C4_POP_R(g, v);
    if (!script_value_decode(&v, &d, &T.f2, &T.f1)) {
        g->raise_error(0xe);
        return;
    }
    EngPlayerRec *p = (d >= 0 && d < 16) ? &g_players[d] : 0;
    if (p == 0)
        return;
    W4c4B4be0c0 *q = (W4c4B4be0c0 *)p;
    r0 = q->player_net_income(3);
    r1 = q->f4be140(3);
    r2 = q->player_net_income(0);
    r3 = q->f4be140(0);
    r4 = q->player_net_income(2);
    r5 = q->f4be140(2);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r0)); } else { (g)->throw_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r1))); } else { (g)->raise_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r2)); } else { (g)->throw_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r3))); } else { (g)->raise_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r4))); } else { (g)->raise_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r5))); } else { (g)->raise_error(3); } } while (0);
}
