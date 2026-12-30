#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_f.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
struct LomLockVT {
    void *pad0[25];
    int (__stdcall *f64)(LockDDS *, int, void *, int, int);
    void *pad1[6];
    int (__stdcall *f80)(LockDDS *, int);
};
#define LOM_LOCKVT(s) ((LomLockVT *)(s)->vt)
#else
#define LOM_LOCKVT(s) ((s)->vt)
#endif
void __cdecl op_locktest(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int flag;
    int t = v.tag & 0xff;
    if (t == 4) {
        flag = (int)v.f;
    } else if (t == 2) {
        flag = v.i >> 8;
    } else if (t == 1) {
        flag = v.i;
    } else {
        vm->raise_error(0xe);
        return;
    }
    ScriptValue w = vm->pop_inline();
    int n, fx;
    float f;
    if (!script_value_decode(&w, &n, &fx, &f)) {
        vm->throw_error(0xe);
        return;
    }
    unsigned long t0 = GetTickCount();
    for (int i = 0; i < n; i++) {
        if (flag != 0) {
            LOM_LOCKVT(win_back_surface)->f64(win_back_surface, 0, g_585238, 1, 0);
            LOM_LOCKVT(win_back_surface)->f80(win_back_surface, ui_locked_surface_pixels);
        }
    }
    unsigned long t1 = GetTickCount();
    VM_PUSH_LOCALVAL(vm, 1, (int)(t1 - t0));
}
