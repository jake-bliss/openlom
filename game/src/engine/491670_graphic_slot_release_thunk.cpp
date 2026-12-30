#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
void graphic_slot_release(void *self) __asm__("__ZN5G6Imp20graphic_slot_releaseEv");
void graphic_slot_release_thunk(void *self)
{
    graphic_slot_release(self);
}
#else
void graphic_slot_release(void);
void graphic_slot_release_thunk(void)
{
    graphic_slot_release();
}
#endif
