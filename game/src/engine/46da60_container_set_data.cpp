#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "../../include/lom/lp64.h"
#include "j1.h"
struct J1V46da60 {
    int t;
    int v;
};
struct J1Vm46da60 : GameScript {
    void f40adb0(J1V46da60 *) __asm__("__lom_abi_bc09d13cdd");
    void script_raise_error_message(const char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void bad()
    {
        error_code = 0xe;
        f4d4550();
        error_code = 0;
        error_aux = 0;
    }
};
extern "C" int __cdecl f4026a0(J1V46da60 *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
extern "C" int __cdecl f46da40(int) __asm__("__Z1fi");
struct J1Ctn46da60 {
    char *f0;
    char *f4;
    int f8;
    int fc;
    char pad10[0x44 - 0x10];
    char lom_gap_0[24]; int f44;
    void f46dff0(int) __asm__("__ZN7G4dsCtn4markEi");
    int container_set_data(int op, int idx, J1Vm46da60 *vm);
};
int J1Ctn46da60::container_set_data(int op, int idx, J1Vm46da60 *vm)
{
    int x;
    J1V46da60 v;
    int y, a, b;
    int zero = 0;
    char *rec = 0;
    if (f46da40(op)) {
        if (idx < zero || idx >= fc) {
            vm->script_raise_error_message("Container::SetData - invalid spot_num");
            return 0;
        }
        rec = f4 + idx * 0x30;
    }
    switch (op) {
    case 0:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x1c), &a, &b)) {
            vm->bad();
            return 0;
        }
        return 1;
    case 1:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x20), &a, &b)) {
            vm->bad();
            return 0;
        }
        return 1;
    case 2:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x24), &a, &b)) {
            vm->bad();
            return 0;
        }
        return 1;
    case 3:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x28), &a, &b)) {
            vm->bad();
            return 0;
        }
        return 1;
    case 4:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)rec, &a, &b)) {
            vm->bad();
            return 0;
        }
        return 1;
    case 5:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 4), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 6:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 8), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 7:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0xc), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 8:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x10), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 9:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x14), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 10:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), &x, &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        *(int *)(rec + 0x14) |= x;
        return 1;
    case 11:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), &x, &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        *(int *)(rec + 0x14) &= ~x;
        return 1;
    case 12:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x18), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 13:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), &x, &a, &b))
            vm->raise_error(0xe);
        *(int *)(rec + 0x14) |= 8;
        return 1;
    case 14:
        vm->pop_int(&y);
        *(int *)(rec + 0x14) &= ~8;
        return 1;
    case 15:
        vm->pop_int(&y);
        if (*(int *)(rec + 0x14) & 8)
            *(int *)(rec + 0x14) &= ~8;
        else
            *(int *)(rec + 0x14) |= 8;
        return 1;
    case 16:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)(rec + 0x2c), &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 17:
        if (!vm->pop_int(&y))
            return 0;
        f46dff0(y);
        return 1;
    case 19:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), &f44, &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 20:
        LOM_SVPOP8(vm, &v);
        if (!f4026a0((J1V46da60 *)LOM_SVWIDE(v), (int *)this, &a, &b)) {
            vm->raise_error(0xe);
            return 0;
        }
        return 1;
    case 23: {
        J1V46da60 v2;
        LOM_SVPOP8(vm, &v2);
        vm->script_raise_error_message("Container::SetData - cannot set value directly");
        return 0;
    }
    }
    return 1;
}
