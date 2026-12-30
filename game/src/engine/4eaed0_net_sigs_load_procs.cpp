#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Ni::net_sigs_load_procs()
{
    p2c = (G9F3)GetProcAddress(h24, "InitializeDLL");
    p30 = (G9F0)GetProcAddress(h24, "CloseDLL");
    p40 = (G9F0)GetProcAddress(h24, "CheckGameConnectStatus");
    p44 = (G9F0)GetProcAddress(h24, "GameClose");
    p34 = (G9F0)GetProcAddress(h24, "CheckForAnyTCPMessage");
    p38 = (G9F3)GetProcAddress(h24, "PeekForTCPMessage");
    p48 = (G9F1)GetProcAddress(h24, "GetNumberOfPlayers");
    p4c = (G9F0)GetProcAddress(h24, "SendTCPMessage");
    p50 = (G9F3)GetProcAddress(h24, "SendTCPPointMessage");
    p3c = (G9F3)GetProcAddress(h24, "RecvTCPMessage");
    p54 = (G9F2)GetProcAddress(h24, "GetPlayerXName");
    p58 = (G9F0)GetProcAddress(h24, "GetMyPlayerNumber");
    p5c = (G9F0)GetProcAddress(h24, "GetGameOption");
    p60 = (G9F0)GetProcAddress(h24, "TellMeGameMessReceived");
    p64 = (G9F0)GetProcAddress(h24, "FreeGameMessageBuffer");
    p68 = (G9F0)GetProcAddress(h24, "PingTime");
    p6c = (G9F0)GetProcAddress(h24, "TellMeSpecialChatReceived");
    p70 = (G9F0)GetProcAddress(h24, "TellMePlayerLeftGame");
    p74 = (G9FII)GetProcAddress(h24, "GetUDPPlayerData");
    if (p2c != 0 && p30 != 0 && p40 != 0 && p44 != 0 && p34 != 0 && p38 != 0 && p48 != 0 && p4c != 0 && p50 != 0 && p3c != 0 && p54 != 0 && p58 != 0 && p5c != 0 && p60 != 0 && p64 != 0 && p68 != 0 && p70 != 0 && p6c != 0 && p74 != 0)
        return 1;
    return 0;
}
