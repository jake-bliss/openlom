#include "../../include/lom/unit.h"
#ifdef __LP64__
void f43d1e0(void *self) __asm__("__ZN4Self27building_requirements_clearEv");
void bldg_thunk_43d1d0(void *self)
{
    f43d1e0(self);
}
#else
void f43d1e0();
void bldg_thunk_43d1d0()
{
    f43d1e0();
}
#endif
