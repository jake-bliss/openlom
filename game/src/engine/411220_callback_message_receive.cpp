#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
struct __attribute__((aligned(8))) G1CGs411220 {
    char p00[0x47b8];
    char lom_gap_0[11048]; int mode;
    int callback_message_receive(int *p);
};
int G1CGs411220::callback_message_receive(int *p)
{
    if (mode != 1 || *p != 0) {
        for (int i = (LOM_UNSHIFTED("src/eng/411220_callback_message_receive.cpp:15: []: object of unknown layout"), p[3]) - 1; i >= 0; i--) {
            GameScript *vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, p[4 + i]);
        }
        game_script_vm->exec_checked(( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/411220_callback_message_receive.cpp:19: []: object of unknown layout" ) ; } } ) , p[1]) , LOM_SVI32(( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/411220_callback_message_receive.cpp:19: []: object of unknown layout" ) ; } } ) , p[2] )), -( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/411220_callback_message_receive.cpp:19: []: object of unknown layout" ) ; } } ) , p[3])) ;
    }
    return 1;
}
