#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g9tmcall.h"
struct D5Tb : G9TmCall {
    char *ent;
    char p04[8];
    int cnt;
    char lom_gap_0[4]; char p10[0x1b8 - 0x10];
    char lom_gap_1[24]; int ready;
    int same(unsigned fl, int b, int a)
    {
        if (fl & 0x100000)
            return 1;
        if ((fl & 0x40000) && (fl & 0x80000))
            return 1;
        if (fl & 0x40000) {
            if (ready == 0)
                region_map_label_connectivity();
            if (b >= 0 && a >= 0 && b < cnt && a < cnt)
                return *(short *)(ent + 2 + b * 6) == *(short *)(ent + 2 + a * 6) ? 1 : 0;
            return 0;
        }
        if (fl & 0x80000) {
            if (ready == 0)
                region_map_label_connectivity();
            if (b >= 0 && a >= 0 && b < cnt && a < cnt)
                return *(short *)(ent + 4 + b * 6) == *(short *)(ent + 4 + a * 6) ? 1 : 0;
        }
        return 0;
    }
};
struct __attribute__((aligned(8))) D5It {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D5Rc : ArmyUnit {
    int f51c170() __asm__("__ZN5G11Ch10chk_51c170Ev");
};
struct __attribute__((aligned(8))) D5Ps {
    char p00[0x68];
    char lom_gap_0[60]; int f68;
    D5Rc *f51bd00(D5Rc *prev) __asm__("__lom_abi_676b3820ba");
    D5It *f51bd40(int h, D5It *prev) __asm__("__ZN4D2Ps15post_cmd_51bd40Eil");
    D5Tb *region_map_get() __asm__("__ZN4G9Ob14region_map_getEv");
    void script_match_rec_51d6b0(GameScript *vm, unsigned tag, lom_svpay payload, int arg);
};
int __stdcall d5_51b870(int x) __asm__("__Z11call_51b870i");
void D5Ps::script_match_rec_51d6b0(GameScript *vm, unsigned tag, lom_svpay payload, int arg)
{
    int h = d5_51b870(arg);
    if (h == 0)
        return;
    for (D5Rc *rec = f51bd00(0); rec != 0; rec = f51bd00(rec)) {
        if (rec->owner != f68 || !rec->f51c170())
            continue;
        int found = 0;
        for (D5It *it = f51bd40(h, 0); it != 0 && !found; it = f51bd40(h, it)) {
            unsigned fl = rec->f54;
            int a = it->f1c;
            int b = rec->location;
            if (region_map_get()->same(fl, b, a))
                found = 1;
        }
        if (found) {
            vm_push_tp(vm, 1, rec->id);
            vm->exec_value(tag, payload);
            int old = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (old != 0)
                return;
        }
    }
}
