#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap22.h"

#include "../../include/lom/uslot.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_value.h"
#include "../../include/lom/types/script.h"
#include "../../include/lom/types/c_g12sl.h"
struct BVm : GameScript {};
inline void push_r(BVm *vm, int x)
{
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    int n = vm->sp;
    if (n != 0) {
        n--;
        vm->sp = n;
        vm->stack[n] = v;
    } else {
        vm->raise_error(3);
    }
}
inline void push_t(BVm *vm, int x)
{
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    int n = vm->sp;
    if (n != 0) {
        n--;
        vm->sp = n;
        vm->stack[n] = v;
    } else {
        vm->error_code = 3;
        vm->script_report_current_error();
        vm->error_code = 0;
        vm->error_aux = 0;
    }
}
inline void push_c(BVm *vm, int x)
{
    ScriptValue v;
    v.tag = 1;
    v.i = x;
    if (vm->sp != 0) {
        ScriptValue *s = vm->stack;
        int n = vm->sp - 1;
        vm->sp = n;
        s[n] = v;
    } else {
        vm->raise_error(3);
    }
}
inline int vm_done(BVm *vm)
{
    int x = vm->exit_flag;
    vm->exit_flag = vm->quit_flag;
    return x;
}
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/bldg_unit.h"
struct __attribute__((aligned(8))) BBld : BldgUnit {};
struct __attribute__((aligned(8))) BO {
    char p00[0x68];
    char lom_gap_0[72]; int f68;
    char p6c[0x80 - 0x6c];
    int f80;
    char p84[0xd4 - 0x84];
    char lom_gap_1[20]; int fd4;
};
struct BG {
    BO *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
};
extern BG g_5aa12c;
struct BA {
    char p00[0x50];
    int cur;
};
struct BRec;
struct B13 {
    char p00[0x48];
    char lom_gap_0[72]; BA *army;
    int f4c;
    char lom_gap_1[4]; char p50[0x56 - 0x50];
    char lom_gap_2[4]; short s56;
    char lom_gap_3[4]; int f58;
    char lom_gap_4[4]; int f5c;
    char lom_gap_5[4]; char p60[0x78 - 0x60];
    char lom_gap_6[24]; int f78; char lom_gap_7[4]; int  f7c; char lom_gap_8[4]; int  f80;
    int f43de80(int k) __asm__("__ZN4Self31building_find_child_of_type_altEi");
    int f43e820(BRec **out, int a, int b, int p) __asm__("__ZN4Self27building_check_upgrade_costEPP3Reciii");
    void building_enum_possible(BVm *vm, unsigned tag, lom_svpay payload);
};
void B13::building_enum_possible(BVm *vm, unsigned tag, lom_svpay payload)
{LOM_UNSHIFTED("src/eng/43e910_building_enum_possible.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as T:BBld@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/eng/43e910_building_enum_possible.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as T:BO@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/eng/43e910_building_enum_possible.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN3B1322building_enum_possibleEP3BVmj9lom_svpay:a:15135@src/eng/43e910_building_enum_possible.cpp"); LOM_UNSHIFTED("src/eng/43e910_building_enum_possible.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN3B1322building_enum_possibleEP3BVmj9lom_svpay:b:15177@src/eng/43e910_building_enum_possible.cpp");
    BRec *r;
    if (f4c < 0)
        return;
    if (f58 == 0xd) {
        BO *a = g_5aa12c.f482ac0(f78, 3);
        BO *b = g_5aa12c.f482ac0(f7c, 3);
        int i = f43de80(0xf);
        if (i < 0) {
            if (a && a->f80 == s56) {
                push_r(vm, a->f80);
                push_r(vm, 0xf);
                push_r(vm, 1);
                vm->exec_value(tag, payload);
                if (vm_done(vm))
                    return;
            }
            if (b && b->f80 == s56) {
                push_r(vm, b->f80);
                push_r(vm, 0xf);
                push_r(vm, 1);
                vm->exec_value(tag, payload);
                if (vm_done(vm))
                    return;
            }
        } else {
            BBld *c = (BBld *)g_5aa12c.f482ac0(i, 2);
            if (c->f5c < 3) {
                if (a && a->f80 == s56) {
                    push_r(vm, a->f80);
                    push_r(vm, 0xf);
                    push_c(vm, c->f5c + 1);
                    vm->exec_value(tag, payload);
                    if (vm_done(vm))
                        return;
                }
                if (b && b->f80 == s56) {
                    push_r(vm, b->f80);
                    push_r(vm, 0xf);
                    push_c(vm, c->f5c + 1);
                    vm->exec_value(tag, payload);
                    if (vm_done(vm))
                        return;
                }
            }
        }
    } else {
        if (f58 == 0xe)
            return;
        BO *o = g_5aa12c.f482ac0(f80, 3);
        int lv = 0;
        if (o && o->f68 == f4c)
            lv = lom_cld(8, &(o->fd4));
        if (f5c >= lv)
            return;
        if (!f43e820(&r, f58, f5c + 1, f4c))
            return;
        push_t(vm, s56);
        push_t(vm, f58);
        push_r(vm, f5c + 1);
        vm->exec_value(tag, payload);
        vm->exit_flag = vm->quit_flag;
        return;
    }
    if (!g_5aa12c.f482ac0(f80, 3))
        return;
    int i9 = f43de80(9);
    int ia = f43de80(0xa);
    int ic = f43de80(0xc);
    if (i9 >= 0 || ia >= 0 || ic >= 0)
        return;
    BA *ar = army;
    if (!ar)
        return;
    int k;
    switch (((G12Sl *)(USLOT(ar, LOM_UCUR(ar))))->f525fc0()) {
    case 0:
        k = 9;
        break;
    case 1:
        k = 0xa;
        break;
    case 2:
        k = 0xc;
        break;
    default:
        return;
    }
    if (!f43e820(&r, k, 1, f4c))
        return;
    BO *a = g_5aa12c.f482ac0(f78, 3);
    BO *b = g_5aa12c.f482ac0(f7c, 3);
    int lv = 0;
    if (a && a->f68 == f4c && a->fd4 > 0)
        lv = lom_cld(8, &(a->fd4));
    if (b && b->f68 == f4c && lv < b->fd4)
        lv = lom_cld(8, &(b->fd4));
    if (lv <= 0)
        return;
    if (a) {
        push_r(vm, a->f80);
        push_r(vm, k);
        push_r(vm, 1);
        vm->exec_value(tag, payload);
        if (vm_done(vm))
            return;
    }
    if (b) {
        push_r(vm, b->f80);
        push_r(vm, k);
        push_r(vm, 1);
        vm->exec_value(tag, payload);
        if (vm_done(vm))
            return;
    }
}
