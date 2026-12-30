#include "../../include/lom/unit.h"
#ifdef __LP64__
void g11_51c6b0(void *self) __asm__("__ZN4G11C16ai_advance_phaseEv");
void ai_advance_phase_thunk(void *self)
{
    g11_51c6b0(self);
}
#else
void g11_51c6b0();
void ai_advance_phase_thunk()
{
    g11_51c6b0();
}
#endif
