#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
void graphic_table_free(void *self) __asm__("__ZN8G6ImpArr18graphic_table_freeEv");
void graphic_table_free_thunk(void *self)
{
    graphic_table_free(self);
}
#else
void graphic_table_free(void);
void graphic_table_free_thunk(void)
{
    graphic_table_free();
}
#endif
