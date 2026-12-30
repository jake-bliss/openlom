#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct E3Pt {
#ifdef __LP64__
    int x;
    int y;
#else
    long x;
    long y;
#endif
};
struct E3Ui {
    char p00[0x22eb4];
    char lom_gap_0[812]; unsigned f22eb4;
    int *f22eb8;
    char p22ebc[0x22ed0 - 0x22ebc];
    char lom_gap_1[8]; int f22ed0;
    int f22ed4;
    int f22ed8;
    char p22edc[0x29e70 - 0x22edc];
    char lom_gap_2[12076]; Map m;
    void ui_hover_post_4fe030();
};
void E3Ui::ui_hover_post_4fe030()
{
    E3Pt pt;
    GetCursorPos(&pt);
    int id = m.find_id(LOM_SZ32(pt.x), LOM_SZ32(pt.y));
    int a, mode;
    if (id != -1) {
        mode = 1;
    } else {
        id = f22ed4;
        if (id != -1) {
            a = f22ed8;
            mode = 2;
            goto done;
        }
        mode = 0;
        id = -1;
    }
    a = -1;
done:
    f22ed0 = 1;
    vm_push_tp(game_script_vm, 1, a);
    vm_push_tp(game_script_vm, 1, id);
    vm_push_tp(game_script_vm, 1, mode);
    game_script_vm->exec_value(f22eb4, LOM_SVP(f22eb8));
}
