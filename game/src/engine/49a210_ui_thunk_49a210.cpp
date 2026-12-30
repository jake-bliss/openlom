#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#ifdef __LP64__
void hotkey_table_free(void *self) __asm__("__ZN5G6Tab17hotkey_table_freeEv");
void ui_thunk_49a210(void *self)
{
    hotkey_table_free(self);
}
#else
void hotkey_table_free(void);
void ui_thunk_49a210(void)
{
    hotkey_table_free();
}
#endif
