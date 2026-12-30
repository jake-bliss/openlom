#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct B {
    void f(GameScript *, int) __asm__("__ZN4Self23building_set_data_fieldEP1Qi");
};
extern GameScript *game_script_vm;
struct Self {
    int net_handle_set_building_data(int *p);
    B *find(int, int) __asm__("__ZN9GameState4findEii");
};
int Self::net_handle_set_building_data(int *p)
{
    B *b = find(p[0], 2);
    if (!b)
        return 0;
    int lo = (LOM_UNSHIFTED("src/eng/440c80_net_handle_set_building_data.cpp:18: []: object of unknown layout"), p[2]);
    int hi = (LOM_UNSHIFTED("src/eng/440c80_net_handle_set_building_data.cpp:19: []: object of unknown layout"), p[3]);
    GameScript *vm = game_script_vm;
    int sp = vm->sp;
    if (sp != 0) {
        vm->sp = --sp;
        int *s = PF(vm, int *, 160);
        lom_cst(8, &(s[(((lom_ix(sp * 2) * 4 - 0) / 8 * 16 + 0) / 4)]),  (lo));
        lom_cst(8, &(s[(((lom_ix(sp * 2 + 1) * 4 - 4) / 8 * 16 + 8) / 4)]),  (hi));
    } else {
        vm->error_code = 3;
        vm->report();
        vm->error_code = 0;
        vm->error_aux = 0;
    }
    b->f(game_script_vm, (LOM_UNSHIFTED("src/eng/440c80_net_handle_set_building_data.cpp:33: []: object of unknown layout"), p[1]));
    return 1;
}
