#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
extern int g_57926c;
int G2cNet::netsession_receive_message(void *m)
{
    int rc = 1;
    if (G2C(G2cDp3 *, 0x4a0) != 0) {
        int *size = (int *)((LOM_UNSHIFTED("src/eng/44b130_netsession_receive_message.cpp:8: +: object of unknown layout"), (char *)m + 0x101));
        int *from = (int *)((LOM_UNSHIFTED("src/eng/44b130_netsession_receive_message.cpp:9: +: object of unknown layout"), (char *)m + 0x108));
        *size = 0x105;
        g_57926c = 1;
        int ok = ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s25(from, (int *)((( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/44b130_netsession_receive_message.cpp:12: +: object of unknown layout" ) ; } } ) , ( char *)m + 0x10c) ), 1, m, size),
                         "lpDirectPlay3A->Receive(lpnm->lpWhoSent(), lpnm->lpWhoGot(), DPRECEIVE_ALL, (BYTE *)lpnm, (LPDWORD)lpnm->lpSize())");
        g_57926c = 0;
        switch (ok) {
        case 1:
            rc = 0;
            OutputDebugStringA("CDPlay::ReceiveNetworkMessage got a message...\r\n");
        }
        if (rc == 0 && *from == 0) {
            switch (*(int *)m) {
            case 3:
                v6();
                break;
            case 5: {
                int r = v23(*(int *)((LOM_UNSHIFTED("src/eng/44b130_netsession_receive_message.cpp:26: +: object of unknown layout"), (char *)m + 8)));
                OutputDebugStringA("CDPlay...A player left the game\r\n");
                g_5cd358.f4b6f50(r);
                break;
            }
            }
            return v21(m);
        }
    }
    return rc;
}
