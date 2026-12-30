#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CPix::pixel16_to_rgb(unsigned *r, unsigned *g, unsigned *b, unsigned px)
{
    unsigned v = px & 0xffff;
    *r = ((v >> s904) << s908) & 0xff;
    *g = ((v >> s90c) << s910) & 0xff;
    *b = ((v >> s914) << s918) & 0xff;
}
