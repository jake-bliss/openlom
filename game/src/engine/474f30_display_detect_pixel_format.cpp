#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CPix2::display_detect_pixel_format(int i)
{
    G4CDesc d;
    d.size = 0x6c;
    d.pfsize = 0x20;
    G4CSurf *s = surf[i];
    d.flags = 0x1000;
    s->getdesc(&d);
    if ((d.bm | 0x1f) != 0x1f) {
        s904 = 0xb;
        s90c = 6;
        s914 = 0;
        s908 = 3;
        s910 = 3;
        s918 = 2;
        m91a = 0xf800;
        m91c = 0x7c0;
        m91e = 0x3f;
        return;
    }
    if ((d.gm | 0x3e0) != 0x3e0) {
        s904 = 0xb;
        s90c = 5;
        s914 = 0;
        s908 = 3;
        s910 = 2;
        s918 = 3;
        m91a = 0xf800;
        m91c = 0x7e0;
        m91e = 0x1f;
        return;
    }
    s904 = 10;
    s90c = 5;
    s914 = 0;
    if ((d.rm | 0x7c00) != 0x7c00) {
        s908 = 2;
        s910 = 3;
        s918 = 3;
        m91a = 0xfc00;
    } else {
        m91a = 0x7c00;
        s908 = 3;
        s910 = 3;
        s918 = 3;
    }
    m91c = 0x3e0;
    m91e = 0x1f;
}
