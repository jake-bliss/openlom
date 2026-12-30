#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getitem(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    int idx, did;
    float f10, fc;
    GameScript *g = vm;
    ScriptValue v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, &idx, (int *)&fc, &f10)) {
        g->raise_error(0xe);
        return;
    }
    v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), (int *)&f10, &fc)) {
        g->raise_error(0xe);
        return;
    }
    char *o = (char *)g_dialog_reg.lookup(LOM_SLOT(vm));
    if (o == 0) {
        g->set_error_message(g_55c384);
        return;
    }
    int *p = ((W4c3B48D810 *)o)->dialog_item_at(idx);
    if (p == 0) {
        g->set_error_message(g_55c468);
        return;
    }
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((lom_cld(8, &(p[(4)]))))); } else { (g)->raise_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((lom_cld(8, &(p[0]))))); } else { (g)->raise_error(3); } } while (0);
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((p[(2)]))); } else { (g)->raise_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  (((lom_cld(8, &(((lom_urec *)(p))->t[0].tag)))))); lom_sv_put((g)->stack[_n], ((((lom_urec *)(p))->t[0].v))); } else { (g)->throw_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  (((lom_cld(8, &(((lom_urec *)(p))->t[1].tag)))))); lom_sv_put((g)->stack[_n], ((((lom_urec *)(p))->t[1].v))); } else { (g)->throw_error(3); } } while (0);
#ifdef __LP64__
    do { if ((g)->sp != 0) { ScriptValue *s_ = (g)->stack; int n_ = (g)->sp - 1; (g)->sp = n_; lom_cst(8, &(s_[n_].tag),  (((lom_cld(8, &(((lom_urec *)(p))->t[2].tag)))))); s_[n_].p = ((void *)(((lom_urec *)(p))->t[2].v)); } else { (g)->raise_error(3); } } while (0);
#else
    VM_PUSH_RAISE(g, LOM_UR_TAG(p, 2), i, LOM_UR_VAL(p, 2));
#endif
}
