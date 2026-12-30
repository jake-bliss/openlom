#include "../../include/lom/unit.h"
#ifdef __LP64__
void f43c170(void *self) __asm__("__ZN4Self24building_info_list_clearEv");
void file_thunk_43c160(void *self)
{
    f43c170(self);
}
#else
void f43c170();
void file_thunk_43c160()
{
    f43c170();
}
#endif
