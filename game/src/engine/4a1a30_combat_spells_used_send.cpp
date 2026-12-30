#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/gsoff.h"
int G7Gs::combat_spells_used_send()
{
    char pkt[0x108];
    ((G5PktInit *)pkt)->f48cc40();
    int any = 0;
    int i = 0;
    pkt[4] = 0x33;
#ifdef __LP64__
    pkt[0x15] = *((char *)this + lom_gsoff(0x6a8));
    pkt[0x48] = *((char *)this + lom_gsoff(0xc84));
#else
    pkt[0x15] = PF(this, char, 0x6a8);
    pkt[0x48] = PF(this, char, 0xc84);
#endif
    do {
        pkt[0x16 + i] = (char)((G7Tab *)((char *)lom_gv_5ccffc))->combat_spells_used_get(0, i);
        int r = ((G7Tab *)((char *)lom_gv_5ccffc))->combat_spells_used_get(1, i);
        pkt[0x49 + i] = (char)r;
        if (pkt[0x16 + i] != -1 || (char)r != -1)
            any = 1;
        i++;
    } while (i < 0x32);
    if (any)
        return ((G5PktSink *)&g_res)->f489b70(pkt);
    return 0;
}
