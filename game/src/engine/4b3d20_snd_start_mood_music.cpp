#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
void G7Pq::snd_start_mood_music()
{
    G7Music *m = (G7Music *)this;
    if (m->ds != 0) {
        G7Sb *s = &m->stream[0];
        s->snd_stream_close();
        s->mode = 0;
        m->level = 1;
        m->mood = 2;
        m->part = 0;
        m->last_mood = -1;
        snd_set_mood_level(0);
        s->snd_stream_start_file(m->next, 0);
    }
}
