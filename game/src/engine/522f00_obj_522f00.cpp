#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern int sprite_zoom_mode;
#include "../../include/lom/lp64.h"
struct Q522 : Entity {
    int obj_522f00();
};
int Q522::obj_522f00()
{
    lom_uptr r = army_helper_523530_2(sprite_zoom_mode);
    return r != 0 ? 1 : 0;
}
#else
extern int sprite_zoom_mode;
int __stdcall f523530(int);
int obj_522f00()
{
    int r = f523530(sprite_zoom_mode);
    return r != 0 ? 1 : 0;
}
#endif
