#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7Z1 *__fastcall snd_stream_ctor(G7Z1 *p)
{
    G7Sb *s = (G7Sb *)p;
    s->s = 0;
    s->fp = 0;
    s->mode = 1;
    s->w20 = 1;
    s->done = 0;
    s->stop = 0;
    s->state = 0;
    s->bytes = 64000;
    s->half = 32000;
    return p;
}
