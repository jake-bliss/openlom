#define LOM_BIND_0 __asm__("__ZN4Self20building_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN5BldgC6vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5BldgC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5BldgC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5BldgC6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN5BldgC6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN5BldgC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5BldgC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5BldgC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5BldgC7vslot15Ev")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5BldgC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
struct Val {
    int t;
    int v;
};
struct Ow {
    ~Ow(); virtual void scalar_dtor_slot(unsigned);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int v16(int *);
};
struct VM : GameScript {
    void f40adb0(Val *) __asm__("__lom_abi_bc09d13cdd");
};
struct BV : Entity {
    void f4fd4b0(int *) __asm__("__ZN7Holder67vslot16EPi");
};
struct BldgC : BV {
    virtual int vslot16(int *p);
};
extern int building_delta_proc;
extern int g_578f5c;
extern VM *game_script_vm;
int __cdecl f4026a0(Val *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#define POP(vm, var) \
    do { \
        if (PF(vm, int, 0x54) < PF(vm, int, 0x58)) { \
            int n = ++PF(vm, int, 0x54); \
            int *st = PF(vm, int *, 0x50); \
            var.t = st[n * 2 - 2]; \
            var.v = st[n * 2 - 1]; \
        } else { \
            vm->raise_error(6); \
            var.t = 0; \
        } \
    } while (0)
int BldgC::vslot16(int *p)
{LOM_UNSHIFTED("src/eng/441000_bldg_vslot16_441000.cpp: view parted base: T:ArmyA@src/eng/441000_bldg_vslot16_441000.cpp + 0x0 as T:Entity@src/eng/441000_bldg_vslot16_441000.cpp");
    struct Fr {
        int s10; int  s14; int  s18; int  s1c; int  s20; int  s24;
        Val u;
        int loc[5];
    } f;
    VM *vm;
    int one = 1;
    int *pp = p;
    f4fd4b0(pp);
    if ((building_delta_proc & 0xff) == 6) {
    if (building_delta_proc & 0x100)
        return 0;
    vm = game_script_vm;
    if (vm->sp) {
        int n = --vm->sp;
        int *st = PF(vm, int *, 160);
        lom_cst(8, &(st[(((lom_ix(n * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (one));
        lom_cst(8, &(st[(((lom_ix(n * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (lom_cld(8, &(id))));
    } else {
        vm->error_code = 3;
        vm->script_report_current_error();
        vm->error_code = 0;
        vm->error_aux = 0;
    }
    {
        int z = building_delta_proc;
        game_script_vm->exec_value_sv_2(z, LOM_SVSTORED(g_578f5c));
    }
    vm = game_script_vm;
    do { if (vm->sp < vm->stack_limit) { int n = ++vm->sp; int *st = PF(vm, int *, 160); f.u.t = lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)])); f.u.v = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)])); } else { vm->raise_error(6); f.u.t = 0; } } while (0);
    if (!f4026a0((Val *)LOM_SVWIDE(f.u), &f.s24, &f.s1c, &f.s20)) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    do { if (vm->sp < vm->stack_limit) { int n = ++vm->sp; int *st = PF(vm, int *, 160); f.u.t = lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)])); f.u.v = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)])); } else { vm->raise_error(6); f.u.t = 0; } } while (0);
    if (!f4026a0((Val *)LOM_SVWIDE(f.u), &f.s20, &f.s18, &f.s24)) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    do { if (vm->sp < vm->stack_limit) { int n = ++vm->sp; int *st = PF(vm, int *, 160); f.u.t = lom_cld(8, &(st[(((lom_ix(n * 2 - 2) * 4 - -8) / 8 * 16 + -16) / 4)])); f.u.v = lom_cld(8, &(st[(((lom_ix(n * 2 - 1) * 4 - -4) / 8 * 16 + -8) / 4)])); } else { vm->raise_error(6); f.u.t = 0; } } while (0);
    if (!f4026a0((Val *)LOM_SVWIDE(f.u), &f.s20, &f.s14, &f.s24)) {
        vm->raise_error(0xe);
        return 0;
    }
    vm = game_script_vm;
    LOM_SVPOP8(vm, &f.u);
    if (f4026a0((Val *)LOM_SVWIDE(f.u), &f.s20, &f.s10, &f.s24)) {
        vm = game_script_vm;
        LOM_SVPOP8(vm, &f.u);
        if (f4026a0((Val *)LOM_SVWIDE(f.u), &f.s20, (int *)&p, &f.s24)) {
            pp[0] = *(int *)&p;
            pp[1] = f.s10;
            pp[2] = f.s14;
            pp[3] = f.s18;
            pp[4] = f.s1c;
            Ow *o = (Ow *)lom_cld(8, &(owner));
            if (o && o->v16(f.loc)) {
                for (int i = 0; i < 5; i++)
                    pp[i] += f.loc[i];
            }
            return 1;
        }
    }
    vm->error_code = 0xe;
    vm->script_report_current_error();
    vm->error_code = 0;
    vm->error_aux = 0;
    }
    return 0;
}

__asm__(".weak_definition __ZTV5BldgC");
