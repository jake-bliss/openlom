#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setplayerintelinfo(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int e, d, a, b; float f1, f2;
    GameScript *g = vm;
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &a, (int *)&f2, &f1))
            goto err;
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &b, (int *)&f1, &f2))
            goto err;
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f1, &f2))
            goto err;
    }
    {
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d, (int *)&f1, &f2))
            goto err;
    }
    {
        EngPlayerRec *p = (d >= 0 && d < 16) ? &g_players[d] : 0;
        if (p == 0) {
            g->set_error_message(msg_getplayerintelinfo_no_me);
            return;
        }
        char *q = (LOM_SLOT(vm) >= 0 && LOM_SLOT(vm) < 16) ? (char *)p + ( 3440 ) + LOM_SLOT(vm) * LOM_HSTRIDE : 0;
        if (q == 0) {
            g->set_error_message(msg_no_you_player);
            return;
        }
        e = 0x32;
        if (generic_event_proc != 0) {
            do { if ((g_vm_5a7b78)->sp != 0) { ScriptValue *s_ = (g_vm_5a7b78)->stack; int n_ = (g_vm_5a7b78)->sp - 1; (g_vm_5a7b78)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((d))); } else { (g_vm_5a7b78)->raise_error(3); } } while (0);
            do { if ((g_vm_5a7b78)->sp != 0) { ScriptValue *s_ = (g_vm_5a7b78)->stack; int n_ = (g_vm_5a7b78)->sp - 1; (g_vm_5a7b78)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  (((vm_slot)))); } else { (g_vm_5a7b78)->raise_error(3); } } while (0);
            do { if ((g_vm_5a7b78)->sp != 0) { ScriptValue *s_ = (g_vm_5a7b78)->stack; int n_ = (g_vm_5a7b78)->sp - 1; (g_vm_5a7b78)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((10))); } else { (g_vm_5a7b78)->raise_error(3); } } while (0);
            g_vm_5a7b78->exec_checked(generic_event_proc, LOM_GPAY(g_5a7d88), -2);
            GameScript *h = g_vm_5a7b78;
            ScriptValue v = h->pop();
            if (!script_value_decode(&v, &e, (int *)&f1, &f2)) {
                h->throw_error(0xe);
            }
        }
        ((W4c3B49F370 *)(q + 0x18))->player_intel_set_clamped(b, a, e);
        return;
    }
err:
    g->throw_error(0xe);
}
