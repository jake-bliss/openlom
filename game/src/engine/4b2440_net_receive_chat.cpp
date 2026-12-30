#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
int G7Cp::net_receive_chat(int *p)
{
    int m = g_rec_5a8078[local_player_record_index].state;
    if (m != 2 && m != 3 && m != 4 && m != 5 && m != 6) {
        G7Un *vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 1, *p);
        vm = game_script_vm;
        VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(p + 2));
        game_script_vm->f4d05e0(pad[0], LOM_GPAY(pad[( 2 )]));
        return 1;
    }
    ui_show_chat_message(p[0], p[1], (char *)(p + 2));
    return 1;
}
