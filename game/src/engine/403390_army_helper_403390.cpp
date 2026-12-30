extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g12sl.h"
extern GameScript *game_script_vm;
extern int g_5a7d5c, g_5a7d60;
int __cdecl f504f00(int, int);
struct Q {
    int f506010(int) __asm__("__ZN5G11Ar16army_thief_levelEi");
    int f522870() __asm__("__ZN5G11Sc16army_total_levelEv");
};
int __stdcall army_helper_403390(Entity *a, Entity *b)
{
    if (g_5a7d5c != 0) {
        GameScript *vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, a->id);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, b->id);
        game_script_vm->exec_checked(g_5a7d5c, LOM_GPAY(g_5a7d60), -1);
        int res = 0;
        vm = game_script_vm;
        ScriptValue v = vm->pop_inline();
        switch (v.tag & 0xff) {
        case 4:
            res = (int)v.f;
            break;
        case 2:
            res = v.i >> 8;
            break;
        case 1:
            res = v.i;
            break;
        default:
            vm->throw_error(0xe);
            break;
        }
        return res != 0;
    }
    int tbl[20] = {0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 3};
    int i = f504f00(0, 20);
    int k = tbl[i];
    if (k == 0)
        return 0;
    if (k == 3)
        return 1;
    if (k == 1) {
        int s = ((Q *)a)->f506010(1);
        int r = ((Q *)b)->f522870();
        if (s >= r)
            i += s - r;
        else
            i += (s - r) * 2;
    }
    int o1, o2;
    ((G12Sl *)((char *)a + (384)))->unit_get_attr_total(3, &o1);
    ((G12Sl *)((char *)b + (384)))->unit_get_attr_total(3, &o2);
    int x = i + (o1 - o2) - 4;
    if (x < 0)
        x = 0;
    else if (x > 3)
        x = 3;
    return tbl[x] != 0;
}
