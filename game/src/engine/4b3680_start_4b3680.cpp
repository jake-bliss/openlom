#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Pq::f4b3680(char *name)
{
    G7Music *m = (G7Music *)this;
    if (m->ds == 0)
        return 0;
    G7Sb *s = &m->stream[0];
    s->snd_stream_close();
    s->mode = 3;
    return s->snd_stream_start_file(name, 0) != 0;
}
