#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int J1Gs4841b0::send_computers_assigned_packet()
{
    int ok;
    if (network_session != 0) {
        int mine = network_session->field390;
        ok = mine == network_session->net_local_computer_id();
    }
    else
        ok = 1;
    if (ok) {
        Buf m;
        m.f48cc70(0x51);
        *(unsigned *)((char *)&m + 0x15) = g_5843e0;
        ((Sink *)&g_584ae8)->f489b70(&m);
    }
    ((J1NetClr *)&g_5cd358)->f4b4ba0();
    return 1;
}
