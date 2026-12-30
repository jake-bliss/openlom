#include "../../include/lom/unit.h"
extern int g_58312c;
#ifdef __LP64__
void f46ba30(void *self) __asm__("__ZN7G3EPool25container_slot_array_freeEv");
void pool_sub_54_tail(void *self)
{
    g_58312c -= 0x54;
    f46ba30(self);
}
#else
void f46ba30();
void pool_sub_54_tail()
{
    g_58312c -= 0x54;
    f46ba30();
}
#endif
