#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
extern int net_send_sequence_by_player[];
extern int g_579268;
extern int g_579270;
int G2cNet::netsession_send_message(char *gm, int idx)
{
    OutputDebugStringA("CDPlay::SendNetworkMessage called...\r\n");
    int *comp = network_session != 0 ? network_session->net_computer_slot_by_id(idx) : 0;
    if (G2C(int, 724) == 0xffff) {
        OutputDebugStringA("No ThisComputerDPID\r\n");
        return 0;
    }
    if (*comp == 0xffff) {
        OutputDebugStringA("No dpId\r\n");
        return 0;
    }
    if (*(int *)((char *)comp + 0x21) != 0)
        return 1;
    int tries = G2C(int, 912);
    if (G2C(G2cDp3 *, 1200) == 0)
        return 0;
    int seq = net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(idx) * 4) - 6162772) / 4)];
    net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(idx) * 4) - 6162772) / 4)] = seq + 1;
    (LOM_UNSHIFTED("src/eng/44b210_netsession_send_message.cpp:25: []: object of unknown layout"), gm[5]) = (char)seq;
    int hr;
    do {
        if (G2C(int, 920) != 0 && tries != G2C(int, 912)) {
            int now = GetTickCount();
            int t = g_579270 - now + G2C(int, 920);
            if (t >= G2C(int, 920))
                t = G2C(int, 920);
            if (t > 0)
                Sleep(t);
            g_579270 = now;
        }
        if (G2C(G2cDp3 *, 1200) != 0) {
            g_579268 = 1;
            hr = ddraw_check_result(G2C(G2cDp3 *, 1200)->s26(G2C(int, 724), *comp, 9, gm, *(int *)(( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/44b210_netsession_send_message.cpp:39: +: object of unknown layout" ) ; } } ) , gm + 0x101))) ,
                         "lpDirectPlay3A->Send(ThisComputerDPID,lpcomputer->dpId,DPSEND_GUARANTEED|DPSEND_OPENSTREAM,gm,gm->size)");
            g_579268 = 0;
        } else {
            DebugBreak();
        }
        if (hr == 1)
            return 1;
        if (G2C(char, 220) != 0) {
            Sleep(G2C(int, 916));
            f4b7e20();
        } else if (WaitForSingleObject(G2C(int, 896), G2C(int, 916)) != 0x102) {
            f4b7e20();
        }
        tries--;
    } while (tries > 0);
    if (G2C(char, 220) != 0)
        Sleep(G2C(int, 916));
    f4b7e20();
    if (*(int *)((char *)comp + 0x21) != 0)
        return 1;
    if (G2C(G2cDp3 *, 1200) == 0)
        return 1;
    OutputDebugStringA("Connection Lost\r\n");
    g_5cd358.f4b6f50(idx);
    return 0;
}
