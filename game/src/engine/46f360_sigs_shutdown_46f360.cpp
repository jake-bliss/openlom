#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
 
void __fastcall g4ds_f4eb110(void *) __asm__("__ZN4G9Ni19net_sigs_game_closeEv");
void __fastcall g4ds_f4eb080(void *) __asm__("__ZN4G9Ni15net_sigs_unloadEv");
void __fastcall g4ds_f4eacf0(void *) __asm__("__ZN4G9Ni7f4eacf0Ev");
void sigs_shutdown()
{
    if (sigs_session == 0)
        return;
    g4ds_f4eb110(sigs_session);
    g4ds_f4eb080(sigs_session);
    G4dsSigs *s = sigs_session;
    if (s != 0) {
        g4ds_f4eacf0(s);
        eng_dbg_free(s, eng_dbg_file, 0x3eb, 0);
    }
    sigs_session = 0;
}
