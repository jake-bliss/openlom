#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
#include "../../include/lom/lp64.h"
void __cdecl op_longmovemergeat(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    struct Fr {
        int x2c;
        int x28;
        int pad0;
        ScriptValue v;
        int x18;
        int x14;
        int x10;
        W4c6Boat *p0;
        W4c6Boat *p1;
        int pad1;
    } fr;
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, LOM_SLOT_ADDR(vm), (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, &fr.x28, (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, &fr.x18, (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, &fr.x2c, (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, &fr.x10, (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    if (g->sp < g->stack_limit) {
        ScriptValue *s = g->stack;
        int n = g->sp + 1;
        g->sp = n;
        fr.v = s[n - 1];
    } else {
        g->raise_error(6);
        fr.v.tag = 0;
    }
    if (!script_value_decode(&fr.v, &fr.x14, (int *)&fr.p0, (float *)&fr.p1)) {
        g->raise_error(0xe);
        return;
    }
    W4c6Boat *a = (W4c6Boat *)g_state.lookup_army(fr.x14, 0x2f);
    fr.p0 = a;
    W4c6Boat *b = (W4c6Boat *)g_state.lookup_army(fr.x10, 0x2f);
    fr.p1 = b;
    if (a == 0 || b == 0) {
        g->set_error_message(msg_army_not_found);
        return;
    }
    if (*(int *)((char *)a + (144)) != *(int *)((char *)b + (144))) {
        g->set_error_message(g_573fb4);
        return;
    }
    if (a == b) {
        g->set_error_message(g_573fa8);
        return;
    }
    unsigned m0 = a->f4207b0(fr.x2c);
    unsigned m1 = b->f4207b0(fr.x18);
    int fl = ((int)fr.x28 < 0) - 1 & 0x80000;
    if (!w4c6_same_region3(m0, a->location, LOM_SLOT(vm))) {
        g->set_error_message(g_573f8c);
        return;
    }
    if (!w4c6_same_region3(m1, b->location, LOM_SLOT(vm))) {
        g->set_error_message(g_573f8c);
        return;
    }
    W4c6Boat *c = ((W4c6Cs2 *)g_5ae958)->f4a8360(LOM_SLOT(vm));
    int t;
    if (a == c) {
        t = lom_cld(8, &(b->location));
    } else {
        if (b != c) goto L1c;
        t = lom_cld(8, &(a->location));
    }
    {
        int r = ((W4c6Mp3 *)w4c6f4c6fc0())->f4a8b50(t, c->location);
        if (r < 0)
            r = 0;
        int *tab = ((W4c6MapT *)w4c6f4c6fc0())->tab;
        int q = tab[r + c->location * 8];
        if (c->f420890(q) == 0) {
            int k = 0;
            int off = q << 5;
            do {
                tab = ((W4c6MapT *)w4c6f4c6fc0())->tab;
                q = *(int *)((char *)tab + off);
                if (c->f420890(q) != 0)
                    break;
                k++;
                off += 4;
            } while (k < 8);
            a = fr.p0;
            if (k > 7)
                return;
        }
        c->f420b80(q, 0, ~fr.x2c, -1, -1, 0);
        b = fr.p1;
    }
L1c:
    if (a != c)
        a->f420b80(LOM_SLOT(vm), fl | 0x108040, fr.x2c, b->real_id, fr.x28, 0);
    if (b == c)
        return;
    b->f420b80(LOM_SLOT(vm), fl | 0x108040, fr.x18, a->real_id, fr.x28, 0);
}
