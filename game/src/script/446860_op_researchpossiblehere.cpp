#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/nfield.h"
void __cdecl researchpossiblehere_q(GameScript *vm)
{
    EngPlayer *pp;
    if (!fetch_player(vm, &pp))
        return;
    ScriptValue v = vm->pop();
    int id, fx;
    float f;
    if (!script_value_decode(&v, &id, &fx, &f)) {
        w4b1_raise(vm, 0xe);
        return;
    }
    char *e = ((B482ac0 *)g_5aa12c)->f482ac0(id, 2);
    if (e != 0 && *(int *)(e + (176)) == 0xe && *(int *)(e + (152)) == *(int *)((char *)pp + (5872)) && *(int *)(e + (184)) >= 1) {
        char *c = ((B482ac0 *)g_5aa12c)->f482ac0((*(int *)((char *)(void *)((lom_iptr)(e) | 0) + (256))), 2);
        ScriptValue r;
        if (c != 0 && *(int *)(c + (176)) == 9 && *(int *)(c + (152)) == *(int *)((char *)pp + (5872)) && *(int *)(c + (184)) >= 1) {
            for (int i = 0; i < *(int *)spell_table; i++) {
                if (((W4b1_4beef0 *)((char *)pp + (104)))->f4beef0(i))
                    continue;
                char *q = (char *)((W4b1_4efe80 *)spell_table)->f4efe80(i);
                int k = *(int *)(q + (32));
                if (k >= 0 && k < 4 && !(*q & 0xc)) {
                    r.tag = 1;
                    r.i = -1;
                    goto push;
                }
            }
        }
        r.tag = 1;
        r.i = 0;
    push:
        W4B1_PUSHV(vm, r);
        return;
    }
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((0))); } else { (vm)->raise_error(3); } } while (0);
}
