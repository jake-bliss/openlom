#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
void __cdecl op_can_train_hire_multiple(GameScript *vm)
{
    int c, d, z;
    struct { int fx; float ff; int pad[2]; } T;
    int ra[5], rb[5];
    EngKind7 *k;
    int ok = 1;
    {
        ScriptValue a = vm->pop();
        if (!script_value_decode(&a, &c, &T.fx, &T.ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue b = vm->pop();
        if (!script_value_decode(&b, &d, &T.fx, &T.ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue e = vm->pop();
        if (!script_value_decode(&e, &z, &T.fx, &T.ff)) {
            vm->raise_error(0xe);
            return;
        }
    }
    if (!fetch_kind7(vm, &k))
        return;
    if (!((W4c2M *)k)->f441350(z, 0, ra, c))
        ok = 0;
    if (!((W4c2M *)k)->f441350(z, 1, rb, d))
        ok = 0;
    int o = LOM_LINKIDX(((Entity *)k)->get_link());
    Player *pl = (o >= 0 && o < 16) ? (Player *)&g_players[o] : 0;
    int v = W4C2_FLD(pl, 3400);
    v = v < 0 ? 0 : v >> 8;
    if (rb[2] * d + ra[2] * c > v * 0x100)
        ok = 0;
    v = W4C2_FLD(pl, 3392);
    v = v < 0 ? 0 : v >> 8;
    if (rb[0] * d + ra[0] * c > v * 0x100)
        ok = 0;
    v = W4C2_FLD(pl, 3404);
    v = v < 0 ? 0 : v >> 8;
    if (rb[3] * d + ra[3] * c > v * 0x100)
        ok = 0;
    Entity *bl = g_state.find(W4C2_FLD(k, 256), 3);
    if (bl) {
        int t = (*(int *)((char *)(void *)((lom_iptr)(bl) | 0) + (328)));
        t &= (t < 0) - 1;
        if (rb[4] * d + ra[4] * c > t * 0x100)
            ok = 0;
    } else {
        int t = ((W4c2B4bfdf0 *)pl)->player_sum_initiates();
        if (t < 0)
            t = 0;
        else
            t = ((W4c2B4bfdf0 *)pl)->player_sum_initiates();
        if (rb[4] * d + ra[4] * c > t * 0x100)
            ok = 0;
    }
    v = W4C2_FLD(pl, 3396);
    v = v < 0 ? 0 : v >> 8;
    if (rb[1] * d + ra[1] * c > v * 0x100)
        ok = 0;
    VM_PUSH_LOCALVAL(vm, 1, ok ? -1 : 0);
}
