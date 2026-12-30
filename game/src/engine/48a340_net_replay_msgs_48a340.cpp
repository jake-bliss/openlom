#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char *g_55b890;
extern char str_fopen_rb[];
void *__cdecl f539610(char *name, char *mode);
int __cdecl f53a760(char *name);
struct G5GsAY : GameState { int net_replay_msgs_48a340(); };
int G5GsAY::net_replay_msgs_48a340()
{
    G5Pkt m;
    ((G5PktInit *)&m)->f48cc40();
    if (net_game_role() != 1)
        return 0;
    {
        void *fp = f539610(g_55b890, str_fopen_rb);
        if (fp != 0) {
            eng_fread(&m, 0x105, 1, fp);
            unsigned char b = *((LOM_UNSHIFTED("src/eng/48a340_net_replay_msgs_48a340.cpp:17: +: object of unknown layout"), (unsigned char *)fp + 12));
            while ((b & 0x10) == 0) {
                net_packet_deliver(&m);
                eng_fread(&m, 0x105, 1, fp);
                b = *((LOM_UNSHIFTED("src/eng/48a340_net_replay_msgs_48a340.cpp:21: +: object of unknown layout"), (unsigned char *)fp + 12));
            }
            eng_free(fp);
            f53a760(g_55b890);
        }
        return 1;
    }
    return 0;
}
