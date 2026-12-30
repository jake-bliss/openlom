#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::f4ead10()
{
    int loc[4];
    loc[0] = ni_ip_template[0];
    loc[1] = ni_ip_template[1];
    loc[2] = ni_ip_template[2];
    loc[3] = ni_ip_template[3];
    int u = 0;
    int a = 0;
    int b = 0;
    int r = -1;
    h24 = LoadLibraryA("SNWValid.dll");
    if (h24 == 0) {
        MessageBoxA(i14, "SNWValid.dll not found in Windows system folder.\nPlease check your installation before continuing.", "File load error", 0x10);
    } else {
        p28 = (G9F7)GetProcAddress(h24, "SNWValidate");
        if (p28 == 0)
            MessageBoxA(i14, "There was a problem Initializing SNWValid.dll.\nPlease check your installation before continuing.", "Initialization Error", 0x10);
        else
            r = p28(i18, loc, &a, &b, i1c, i20, i14);
        FreeLibrary(h24);
        if (r != -2) {
            if (r == -1) {
                u = 0;
            } else {
                if (r != 0)
                    goto done;
                u = 1;
            }
        }
    }
    if (r == 0) {
        h24 = 0;
        h24 = LoadLibraryA("SierraNW.dll");
        if (h24 != 0) {
            r = net_sigs_load_procs();
            if (r == 0) {
                FreeLibrary(h24);
                MessageBoxA(i14, "There was a problem Initializing SierraNW.dll.\nPlease check your installation before continuing.", "Initialization Error", 0x10);
                i4 = 0;
                return -1;
            }
            r = p2c(loc, a, b);
            if (r != 0) {
                unsigned tid;
                h10 = CreateThread(0, 0, (void *)f4eb3e0, 0, 0, &tid);
                i4 = u;
                return 0;
            }
            FreeLibrary(h24);
            h24 = 0;
            i4 = 0;
            return -1;
        }
        MessageBoxA(i14, "SierraNW.dll not found in Window system folder.\nPlease check your installation before continuing.", "File load error", 0x10);
        r = -1;
    }
done:
    i4 = u;
    return r;
}
