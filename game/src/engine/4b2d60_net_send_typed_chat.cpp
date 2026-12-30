#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
extern char g_55ce5c[];
void __fastcall net_send_typed_chat(G7Pk *p)
{
    char buf[300];
    char *e = (local_player_record_index < 0 || local_player_record_index >= 16) ? (char *)0 : (char *)p + ( 32252 ) + local_player_record_index * LOM_PLSTRIDE;
    if (e != 0) {
        f53a090(buf, (const char *)&g_55ce5c, e + 0x44, (char *)p + (539));
        f53a090(p->s138, str_format_s, buf);
        p->net_send_chat_packet();
        ((G7Sx *)p)->f4b2df0();
    }
}
