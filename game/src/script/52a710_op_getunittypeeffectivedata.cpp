#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap231.h"

#include "../../include/lom/game/script/ops_w4c6_b.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
void __cdecl op_getunittypeeffectivedata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    int d4, d3, d2, d5;
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &f, &fl)) goto bad;
    }
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d2, &f, &fl)) goto bad;
    }
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d3, &f, &fl)) goto bad;
    }
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d4, &f, &fl)) goto bad;
    }
    {
        int f;
        float fl;
        ScriptValue v = g->pop();
        if (!script_value_decode(&v, &d5, &f, &fl)) goto bad;
    }
    {
        W4c6Sl slot;
        W4c6Ar *p;
        int idx;
        if (!slot.unit_slot_init(d3, d4)) {
            g->set_error_message(msg_effective_data_cannot_create_unit);
        } else {
            slot.d[(6)] = d2 << 8;
            p = new W4c6Ar(d5);
            if (p == 0) {
                OutputDebugStringA(msg_insufficient_memory_add_army);
            } else {
                g_584ae0 = 1;
                if (((W4c6Ins *)g_5ae958)->f4a7d50(p, 0) == -1) {
                    p->vd(1);
                    OutputDebugStringA(msg_add_sprite_army_failed);
                    {
                        ScriptValue q;
                        q.tag = 1;
                        q.i = -0x63;
                        g->push_value(q);
                    }
                } else {
                    idx = p->f4163a0(&slot);
#ifdef __LP64__
                    *lom_uref(&slot, 0x14) = 0;
                    *lom_uref(&slot, 0x18) = 0;
                    *lom_uref(&slot, 0x1c) = 0;
#else
                    slot.d[6] = 0;
                    slot.d[7] = 0;
                    slot.d[5] = 0;
#endif
                    int pf = *(int *)((char *)p + (80));
                    if (g->sp != 0) {
                        ScriptValue pv;
                        pv.tag = 1;
                        pv.i = pf;
                        int n = g->sp - 1;
                        g->sp = n;
                        g->stack[n] = pv;
                    } else {
                        g->raise_error(3);
                    }
                    {
                        ScriptValue q;
                        q.tag = 1;
                        q.i = idx;
                        g->push_value(q);
                    }
                    g_vm_5a7b78->exec_checked(reset_unit_modifiers_proc.tag, LOM_SVV(reset_unit_modifiers_proc), -2);
                    if (LOM_SLOT(vm) == 0x2f) {
                        int f;
                        float fl;
                        ((W4c6USlot *)(USLOT(p, idx)))->f522000((int *)&fl, &f);
                        if (g->sp != 0) {
                            ScriptValue pv;
                            pv.tag = 1;
                            pv.i = f;
                            int n = g->sp - 1;
                            g->sp = n;
                            g->stack[n] = pv;
                        } else {
                            g->raise_error(3);
                        }
                    } else {
                        int f;
                        float fl;
                        W4c6USlot *us = (W4c6USlot *)(USLOT(p, idx));
                        if (us->unit_get_attr_total(LOM_SLOT(vm), &f)) {
                            {
                                ScriptValue q;
                                q.tag = 1;
                                q.i = f;
                                g->push_value(q);
                            }
                        } else if (us->f527fa0(LOM_SLOT(vm), (int *)&fl)) {
                            {
                                ScriptValue q;
                                q.tag = 2;
                                q.i = *(int *)&fl;
                                g->push_value(q);
                            }
                        } else {
                            g->set_error_message(g_556604);
                            if (g->sp != 0) {
                                ScriptValue pv;
                                pv.tag = 1;
                                pv.i = 0;
                                int n = g->sp - 1;
                                g->sp = n;
                                g->stack[n] = pv;
                            } else {
                                g->raise_error(3);
                            }
                        }
                    }
                    g_state.fn_483be0((Entity *)p);
                }
                g_584ae0 = 0;
                return;
            }
        }
        {
            ScriptValue q;
            q.tag = 1;
            q.i = -0x63;
            g->push_value(q);
        }
        return;
    }
bad:
    g->throw_error(0xe);
}
