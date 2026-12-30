#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::f4eab70(void *hwnd, int a, int b, int c)
{
    i14 = hwnd;
    i1c = a;
    i20 = b;
    i18 = c;
    g_58471c = this;
    int r = f4ead10();
    if (r != -2) {
        if (r != -1) {
            if (r != 0) {
                MessageBoxA(i14, "Failure has occured with Internet play.", "Failure", 0x10);
                return r;
            }
            ni_ack_event = CreateEventA(0, 1, 0, 0);
            if (net_sigs_wait_new_game_ack() == 0)
                r = -1;
        } else {
            i8 = 1;
        }
    }
    return r;
}
