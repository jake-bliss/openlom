#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
#include "../../include/lom/game/battle/combat_script.h"
#include "../../include/lom/lp64.h"
extern unsigned custom_play_proc;
extern int g_5a7d20;
extern int g_573428;
extern int app_quit_flag;
extern int g_5aeef8;
struct G3DBg2 : GameState {
    int combat_on_setup_message(int *p);
};
int G3DBg2::combat_on_setup_message(int *p)
{
    if ((char)custom_play_proc != 0) {
        g3d_push1(game_script_vm, 0);
        game_script_vm->f4d09a0(custom_play_proc, LOM_GPAY(g_5a7d20), -1);
    }
    int a = 0, b = 0;
    PF(this, int, 32136) = 0;
    time_accum_481f40();
    g_573428 = (LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:26: []: object of unknown layout"), p[2]);
    short *s = (short *)((LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:27: +: object of unknown layout"), p + 3));
    for (int i = 0; i < 10; i++) {
        if (s[i] > -1 && ((*(unsigned char *)((LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:29: +: object of unknown layout"), (char *)(s + i) + (0x14)))) & 1) == 0) a = 1;
        if (i > 0 && s[i] > -1) b = 1;
    }
    PF(this, int, 168936) = ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/45cf70_combat_on_setup_message.cpp:32: []: object of unknown layout" ) ; } } ) , p[0xd] ) & 1;
    int r = combat_setup_battle(p[0], (LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:33: []: object of unknown layout"), p[1]), 0, a, b, (short *)((LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:33: +: object of unknown layout"), p + 3)), (short *)((LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:33: +: object of unknown layout"), p + 8)), (LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:33: +: object of unknown layout"), p + 0xe), (LOM_UNSHIFTED("src/eng/45cf70_combat_on_setup_message.cpp:33: +: object of unknown layout"), p + 0x13));
    if (app_quit_flag != 0) return 0;
    PF(this, int, 31508) = 1;
#ifdef __LP64__
lom_dbg_tn("mvw", 6, 0, 0, 0);
#endif
    g_5aeef8 = 1;
    return r;
}
