#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
int G4CPix2::rgb_to_pixel16(int r, int g, int b)
{
    return ((r >> s908) << s904) + ((g >> s910) << s90c) + ((b >> s918) << s914);
}
