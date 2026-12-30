#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
extern int surface_memory_bytes;
struct T4950f0 {
    void a() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void b(SurfArg, lom_iptr) __asm__("__ZN4G6Pl12surface_lockEP5G6Ddsl");
    T4950f0 *cls8_ctor_4950f0(SurfArg x, int y);
};
T4950f0 *T4950f0::cls8_ctor_4950f0(SurfArg x, int y)
{
    surface_memory_bytes += 0x20;
    a();
    b(x, y);
    return this;
}
