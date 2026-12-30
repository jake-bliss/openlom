#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
extern char g_46fd80[] __asm__("__Z14sigs_enum_portiPKci");
 
int G4dsSigs2::w4(const char *s)
{
    int r = 0;
    modem_device_index = -1;
    g_58325c = 0;
    g4ds_api_enum_sessions((void *)&g_46fd80);
    if (modem_device_index >= 0 && ((SNet *)this)->checkport(modem_device_index))
        r = w2(s);
    return r;
}
