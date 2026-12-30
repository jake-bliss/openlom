#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
 
void __fastcall g4ds_f4b8b90(void *) __asm__("__ZN3G8N7f4b8b90Ev");
void __fastcall g4ds_f4b7d40(void *) __asm__("__ZN3G8N21net_interface_cleanupEv");
void G4dsSigs::v1()
{
    g4ds_f4b8b90(this);
    if (sigs_session != 0)
        f394 = 0;
    g4ds_f4b7d40(this);
}
