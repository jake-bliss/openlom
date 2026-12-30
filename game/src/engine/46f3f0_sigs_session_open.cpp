#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
#define NI ((J1Ni46f3f0 *)sigs_session)
struct __attribute__((aligned(8))) J1NiN : J1Ni46f3f0 {
    J1NiN() __asm__("__lom_thisret___ZN4G9Ni7f4eab10Ev");
    static void *operator new(__SIZE_TYPE__ n) { return f533864(n, str_storm_h_path_lomse, 0x3ef, 0); }
    static void operator delete(void *p) { f53385e(p, str_storm_h_path_lomse, 0x3eb, 0); }
};
int J1Sigs2::sigs_session_open()
{
    struct Fr {
        char drive[8];
        char path[0x104];
        char gap[52];
        char msg[0x104];
        char dir[0x100];
    } f;
    char (&drive)[8] = f.drive;
    char (&path)[0x104] = f.path;
    char (&msg)[0x104] = f.msg;
    char (&dir)[0x100] = f.dir;
    if (g_5831d8) {
        g_5831d8 = 0;
        NI->net_sigs_game_close();
    }
    if (sigs_session) {
        NI->net_sigs_game_close();
        NI->net_sigs_unload();
        J1Ni46f3f0 *old = NI;
        if (old) {
            old->f4eacf0();
            f53385e(old, str_storm_h_path_lomse, 0x3eb, 0);
        }
        sigs_session = 0;
    }
    J1Ni46f3f0 *o = new J1NiN;
    sigs_session = (Sigs *)o;
    if (o) {
        GetModuleFileNameA(0, path, 0x104);
        if (!J1Imp54d098(path))
            J1Imp54d0c0();
        _splitpath(path, drive, dir, 0, 0);
        sprintf(msg, "%s%s", drive, dir);
        int r = NI->f4eab70(g_584d54, msg, path, "LOM_SE");
        if (r == -2) {
            J1Imp54d29c(0);
            return 0;
        }
        if (r == -1) {
            OutputDebugStringA("InitializeSIGS - got FAILED_TO_UPDATE\n");
        } else {
            if (r != 0)
                goto done;
            if (NI->net_sigs_connection_status()) {
                *(int *)((char *)this + (892)) = 0;
                *(int *)((char *)this + (228)) = 1;
                *(int *)((char *)this + (928)) = 1;
                *(int *)((char *)this + (224)) = 1;
                g_557a78 = NI->net_sigs_my_player_number();
                g_5831e0 = NI->net_sigs_player_count();
                int n = NI->net_sigs_player_count();
                for (int i = 0; i < n; i++) {
                    char *e = (char *)this + (16) + i * 0x25;
                    *(int *)e = i;
                    *(int *)((LOM_UNSHIFTED("src/eng/46f3f0_sigs_session_open.cpp:66: +: object of unknown layout"), e + 4)) = i + 1;
                    *(int *)((LOM_UNSHIFTED("src/eng/46f3f0_sigs_session_open.cpp:67: +: object of unknown layout"), e + 0x21)) = 0;
                    NI->net_sigs_player_name(( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/46f3f0_sigs_session_open.cpp:68: +: object of unknown layout" ) ; } } ) , e + 8) , 0x17, i);
                    strcpy((char *)g_583138 + i * 0x28, (LOM_UNSHIFTED("src/eng/46f3f0_sigs_session_open.cpp:69: +: object of unknown layout"), e + 8));
                }
                f2c4 = NI->net_sigs_my_player_number() + 1;
                f120 = NI->net_sigs_my_player_number() + 1;
                *(int *)((char *)this + (224)) = 1;
                f100 = n;
                ((J1SessBase *)this)->f4b8b80();
                if (NI->f4eb280())
                    f390 = ((J1SessBase *)this)->net_local_computer_id();
                goto done;
            }
        }
        NI->net_sigs_unload();
        {
            J1Ni46f3f0 *old = NI;
            if (old) {
                old->f4eacf0();
                f53385e(old, str_storm_h_path_lomse, 0x3eb, 0);
            }
            sigs_session = 0;
        }
    }
done:
    if (sigs_session) {
        strncpy(title, "SIGS Game", 0x1d);
        fd = 0;
        if (sigs_session) {
            ((J1Net3 *)&g_5cd358)->f4b6520(1);
            return 1;
        }
    }
    return 0;
}
