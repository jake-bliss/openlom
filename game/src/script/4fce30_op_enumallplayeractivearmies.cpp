#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumallplayeractivearmies(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    ScriptValue t;
    t = g->pop();
    unsigned tag;
    if (vmc_41da00(g) == 0) {
        tag = t.tag;
        if ((char)tag != 6 || (tag & 0x100)) {
            g->throw_error(0x12);
            tag = 0;
        }
    } else {
        tag = 0;
    }
    if ((char)tag == 0)
        return;
    int owner, jx;
    float jf;
    ScriptValue w;
    w = g->pop();
    if (script_value_decode(&w, LOM_SLOT_ADDR(vm), &jx, &jf)) {
        w = g->pop();
        if (script_value_decode(&w, &owner, &jx, &jf)) {
            int *e = ((W4c5T4fbed0 *)map_entity_table)->f4fbed0(0);
            for (;;) {
                if (e == 0)
                    return;
                int *next = ((W4c5T4fbed0 *)map_entity_table)->f4fbed0(LOM_PARG(e));
                Entity *c = (Entity *)e;
                if ((unsigned)LOM_LINKIDX(c->get_link()) != (unsigned)owner) {
                    e = next;
                    continue;
                }
                int f;
                if (LOM_SLOT(vm) < 0) {
                    if ((~c->flags & 0x100) == 0 || ((B407d50 *)c)->f407d50() != 0 || ((E7Army *)c)->f420620() != 0) {
                        e = next;
                        continue;
                    }
                    int id = c->id;
                    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (id)); } else { (g)->throw_error(3); } } while (0);
                    g->exec_value(tag, LOM_SVV(t));
                    f = g->exit_flag;
                    g->exit_flag = g->quit_flag;
                } else {
                    if ((~c->flags & 0x100) == 0 || ((B407d50 *)c)->f407d50() != 0 || ((E7Army *)c)->f420620() != 0 ||
                        ((W4c5E5071c0 *)c)->f5071c0(LOM_SLOT(vm)) == 0) {
                        e = next;
                        continue;
                    }
                    int id = c->id;
                    if (g->sp == 0) {
                        g->raise_error(3);
                    } else {
                        int n = g->sp - 1;
                        g->sp = n;
                        lom_cst(8, &(g->stack[n].tag),  (1));
                        lom_cst(8, &(g->stack[n].i),  (id));
                    }
                    g->exec_value(tag, LOM_SVV(t));
                    f = g->exit_flag;
                    g->exit_flag = g->quit_flag;
                }
                e = next;
                if (f)
                    return;
            }
        }
    }
    g->throw_error(0xe);
}
