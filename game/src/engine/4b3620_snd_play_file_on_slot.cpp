#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Pq::snd_play_file_on_slot(char *name, int slot)
{
    G7Music *m = (G7Music *)this;
    if (m->ds == 0)
        return 0;
    G7Sb *s = &m->stream[slot];
    s->snd_stream_close();
    s->mode = 1;
    return s->snd_stream_start_file(name, slot) != 0;
}
