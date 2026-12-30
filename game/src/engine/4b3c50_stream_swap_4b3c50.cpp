#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Fp::f4b3c50()
{
    G7Sb *s = (G7Sb *)this;
    G7Music *m = (G7Music *)&g_585408;
    if (s->fp != 0) {
        eng_free(s->fp);
        s->fp = 0;
    }
    if (m->menu_mood != 0)
        ((G7A *)m)->f4b3a40();
    else
        ((G7A *)m)->snd_build_mood_track_name();
    m->part = 1 - m->part;
    s->fp = ((G7Rm2 *)&g_584ae8)->f4fe6e0(m->next);
    f4b3990();
}
