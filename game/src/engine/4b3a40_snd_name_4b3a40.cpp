#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern char snd_fmt_stinger_lose[];
extern char snd_fmt_stinger_win[];
extern char snd_fmt_stinger_neutral[];
void G7Pq::f4b3a40()
{
    G7Music *m = (G7Music *)this;
    if (m->level != 5) {
        f53a090(m->next, snd_fmt_stinger_neutral, m->path);
        return;
    }
    if (m->part == 0) {
        f53a090(m->next, m->mood != 0 ? snd_fmt_stinger_win : snd_fmt_stinger_lose, m->path);
        return;
    }
    m->stream[0].state = 1;
}
