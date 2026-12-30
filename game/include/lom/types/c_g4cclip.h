#pragma once

#include "rect4.h"

struct G4CClip {
    void dirty_region_add_rect(Rect4) __asm__("__ZN7G4CClip21dirty_region_add_rectE5G4CRc");
};
