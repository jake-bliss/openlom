#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct D4Bx {
    char p[0x4c];
    void f4ecc90() __asm__("__ZN4G9Bx7f4ecc90Ev");
    void f4eccc0(lom_iptr p1, lom_iptr p2, int p3, lom_iptr p4, int p5, lom_iptr p6, int p7, lom_iptr p8) __asm__("__ZN4G9Bx7f4eccc0Ellililil");
};
extern D4Bx g_5cca70;
struct __attribute__((aligned(8))) D4Rc {
    char p[0x10];
    char lom_gap_0[16]; unsigned tag;
    char lom_gap_1[4]; int pl;
};
struct __attribute__((aligned(8))) D4Ob {
    char p[0x28];
    char lom_gap_0[40]; int f28;
    D4Rc *f43be20() __asm__("__ZN4Self17building_get_infoEv");
    void bx_op_set_4ef070();
};

void D4Ob::bx_op_set_4ef070()
{
    D4Rc *rc = f43be20();
    if (rc == 0) {
        g_5cca70.f4ecc90();
        return;
    }
    GameScript *vm = game_script_vm;
    int uv = f28;
    VM_PUSH_LOCALVAL(vm, 1, uv);
    game_script_vm->exec_value(rc->tag, LOM_SVSTORED(rc->pl));
    vm = game_script_vm;
    ScriptValue a;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int k = vm->sp + 1;
        vm->sp = k;
        a = st[k - 1];
    } else {
        vm->raise_error(6);
        a.tag = 0;
    }
    if ((char)a.tag == 0)
        return;
    vm = game_script_vm;
    ScriptValue b;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int k = vm->sp + 1;
        vm->sp = k;
        b = st[k - 1];
    } else {
        vm->raise_error(6);
        b.tag = 0;
    }
    if ((char)b.tag == 0)
        return;
    vm = game_script_vm;
    ScriptValue c;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int k = vm->sp + 1;
        vm->sp = k;
        c = st[k - 1];
    } else {
        vm->raise_error(6);
        c.tag = 0;
    }
    if ((char)c.tag == 0)
        return;
    vm = game_script_vm;
    ScriptValue d;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int k = vm->sp + 1;
        vm->sp = k;
        d = st[k - 1];
    } else {
        vm->raise_error(6);
        d.tag = 0;
    }
    if (vmc_41da00(vm) != 0) {
        d.p = 0;
    } else if ((char)d.tag != 8) {
        vm->throw_error(0xe);
        d.p = 0;
    }
    vm = game_script_vm;
    ScriptValue t = vm->pop();
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    lom_iptr r;
    if (e == 0) {
        if ((char)t.tag != 8) {
            vm->throw_error(0xe);
            r = 0;
        } else {
            r = LOM_P2I(t.p);
        }
    } else {
        r = 0;
    }
    g_5cca70.f4eccc0(r, LOM_P2I(d.p), c.tag, LOM_SVQ(c), b.tag, LOM_SVQ(b), a.tag, LOM_SVQ(a));
}
