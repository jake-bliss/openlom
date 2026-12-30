#include "../../include/lom/unit.h"
#include "../../include/lom/script_vm.h"
#ifdef __LP64__
#define D1_RET long
struct D1Sv {
    unsigned tag;
    long i;
};
#else
#define D1_RET int
struct D1Sv {
    unsigned tag;
    int i;
};
#endif
struct D1Vm : GameScript {
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    D1_RET vm_pop_int();
};
D1_RET D1Vm::vm_pop_int()
{
    D1Sv v;
    int z = 0;
    if (sp < stack_limit) {
        v = ((D1Sv *)stack)[sp++];
    } else {
        error_code = 6;
        f4d4550();
        v.tag = 0;
        error_code = z;
        error_aux = z;
    }
    int e = error_code;
    error_code = z;
    error_aux = z;
    if (e == 0) {
        if ((char)v.tag != 8) {
            error_code = 0xe;
            f4d4550();
            error_code = z;
            error_aux = z;
        } else {
            return v.i;
        }
    }
    return 0;
}
