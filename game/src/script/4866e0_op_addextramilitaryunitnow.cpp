#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
#include "../../include/lom/game/script/ops_w3a2_b.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
struct W486Q : GameScript {
    void f40adb0(ScriptValue *out) __asm__("__lom_abi_bc09d13cdd");
};
#define AE_POPR(g, a) \
    do { \
        if ((g)->sp < (g)->stack_limit) { \
            ScriptValue *_s = (g)->stack; \
            int _n = (g)->sp + 1; \
            (g)->sp = _n; \
            (a) = _s[_n - 1]; \
        } else { \
            (g)->raise_error(6); \
            (a).tag = 0; \
        } \
    } while (0)
void __cdecl op_addextramilitaryunitnow(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        char *ow;
        int p1;
        int d; int  c; int  b; int  a; int  e;
        float f1; float  f2;
        ScriptValue v;
    } f;
    GameScript *g = vm;
    if (!fetch_unit(g, (EngUnit **)&f.ow))
        return;
    AE_POPR(g, f.v);
    if (!script_value_decode(&f.v, &f.e, (int *)&f.f2, &f.f1)) {
        g->raise_error(0xe);
        return;
    }
    ((W486Q *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, &f.c, (int *)&f.f1, &f.f2))
        goto bad;
    ((W486Q *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, &f.d, (int *)&f.f1, &f.f2))
        goto bad;
    ((W486Q *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, &f.b, (int *)&f.f1, &f.f2))
        goto bad;
    ((W486Q *)g)->f40adb0(&f.v);
    if (!script_value_decode(&f.v, &f.a, (int *)&f.f1, &f.f2))
        goto bad;
    {
        char *u = (f.d >= 0 && f.d < g_5cd2f0 && g_5cd2f4 != 0) ? g_5cd2f4 + ((lom_ix(f.d * 0x3e8) - 0) / 1000 * 1104 + 0) : 0;
        if (u == 0) {
            g->set_error_message(g_55b4a8);
            return;
        }
        ((B480130 *)g_5aa12c)->f480130(f.a, f.b, f.c, f.d, *(int *)(u + ( 312 )), -1, *(int *)(u + ( 308 )), &f.p1, LOM_SLOT_ADDR(vm), 0, f.ow[( 2360 )]);
        int *r = ((W4c3B485080 *)g_5aa12c)->f485080(f.p1, 0x2f);
        if (r != 0) {
            if (f.e > 0)
                LOM_ROWW(r[LOM_SLOT(vm) * 0x13 + 0x35], r, LOM_SLOT(vm), 0x10) = f.e << 8;
            ((W4c3B52B560 *)g_5cd18c)->polymorph_table_remove(LOM_ROWW(r[(LOM_SLOT(vm) + 3) * 0x13], r, LOM_SLOT(vm), 0x20));
            LOM_ROWW(r[(LOM_SLOT(vm) + 3) * 0x13], r, LOM_SLOT(vm), 0x20) = lom_cld ( 8 , & ( *(int *)(f.ow + ( 440 ) ) ));
        }
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (f.p1)); } else { (g)->throw_error(3); } } while (0);
        do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], ((vm_slot))); } else { (g)->throw_error(3); } } while (0);
    }
    return;
bad:
    g->throw_error(0xe);
}
