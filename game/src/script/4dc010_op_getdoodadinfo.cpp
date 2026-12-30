#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getdoodadinfo(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx, cnt, i; long r;
    GameScript *g = vm;
    ScriptValue v = ((W2c2VM *)g)->pop_raise_inline();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->raise_error(0xe);
        return;
    }
    int *o = (int *)((B492760 *)imp_table)->graphic_get_doodad(LOM_SLOT(vm));
    if (LOM_SLOT(vm) < 0) {
        g->set_error_message(g_5727d8);
        return;
    }
    cnt = *(int *)imp_table;
    r = 0;
    i = LOM_SLOT(vm);
    if (lom_cld(8, o) != 0 && (i = 0, 0 < cnt)) {
        do {
            r = (long)((B491ec0 *)imp_table)->graphic_get_page(i);
            if (r == lom_cld(8, o))
                break;
            i++;
        } while (i < cnt);
    }
    if (r == 0)
        i = -1;
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (i)); } else { (g)->throw_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (o[(2)])); } else { (g)->throw_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (o[(3)])); } else { (g)->throw_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (o[(4)])); } else { (g)->throw_error(3); } } while (0);
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (o[(5)])); } else { (g)->throw_error(3); } } while (0);
}
