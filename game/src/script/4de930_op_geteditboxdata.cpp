#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct L492 { long f492de0(int) __asm__("__ZN8G6ImpArr7f492de0Ei"); };
#else
typedef W4c5B492de0 L492;
#endif
#ifdef __LP64__
struct EbTx {
    int x, y;
    char *text;
    int len, n10;
    void *font;
    int p18;
    unsigned char fl;
    char p1d[3];
};
#define EB_PUSH(vm, T, P) \
    do { \
        ScriptValue _v; \
        _v.tag = (T); \
        lom_sv_put(_v, (P)); \
        int _n = (vm)->sp; \
        if (_n != 0) { \
            _n--; \
            (vm)->sp = _n; \
            (vm)->stack[_n] = _v; \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
void __cdecl op_geteditboxdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx;
    GameScript *g = vm;
    ScriptValue v = g->pop();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->throw_error(0xe);
        return;
    }
    EbTx *o = (EbTx *)((W4c5B493360 *)imp_table)->graphic_get_edit_box(LOM_SLOT(vm));
    if (o == 0) {
        g->set_error_message(g_5728dc);
        return;
    }
    EB_PUSH(g, 1, *(int *)&o->fl);
    EB_PUSH(g, 1, o->x);
    EB_PUSH(g, 1, o->y);
    EB_PUSH(g, 8, o->text);
    EB_PUSH(g, 1, o->n10);
    int cnt = *(int *)imp_table;
    lom_iptr r = 0;
    int i = LOM_SLOT(vm);
    if (o->font != 0 && (i = 0, 0 < cnt)) {
        do {
            r = ((L492 *)imp_table)->f492de0(i);
            if (r == (lom_iptr)o->font)
                break;
            i++;
        } while (i < cnt);
    }
    if (r == 0)
        EB_PUSH(g, 1, -1);
    else
        EB_PUSH(g, 1, i);
    g->push(1, LOM_SVN(o->p18));
}
#else
void __cdecl op_geteditboxdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    float fc;
    int fx;
    GameScript *g = vm;
    ScriptValue v = g->pop();
    if (!script_value_decode(&v, LOM_SLOT_ADDR(vm), &fx, &fc)) {
        g->throw_error(0xe);
        return;
    }
    int *o = ((W4c5B493360 *)imp_table)->graphic_get_edit_box(LOM_SLOT(vm));
    if (o == 0) {
        g->set_error_message(g_5728dc);
        return;
    }
    W4C5_PUSH_RAISE_LV(g, 1, o[7]);
    W4C5_PUSH_RAISE_LV(g, 1, o[0]);
    W4C5_PUSH_RAISE_LV(g, 1, o[1]);
    W4C5_PUSH_RAISE_LV(g, 8, o[2]);
    W4C5_PUSH_RAISE_LV(g, 1, o[4]);
    int cnt = *(int *)imp_table;
    int r = 0;
    int i = LOM_SLOT(vm);
    if (o[5] != 0 && (i = 0, 0 < cnt)) {
        do {
            r = ((L492 *)imp_table)->f492de0(i);
            if (r == o[5])
                break;
            i++;
        } while (i < cnt);
    }
    if (r == 0)
        W4C5_PUSH_RAISE_LV(g, 1, -1);
    else
        W4C5_PUSH_RAISE_LV(g, 1, i);
    g->push(1, LOM_SVN(o[6]));
}
#endif
