#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T452c20 {
    void dt() __asm__("__ZN4CityD1Ev");
    T452c20 *city_scalar_dtor(unsigned fl);
};
T452c20 *T452c20::city_scalar_dtor(unsigned fl)
{
    dt();
    if ((fl & 1) && this != 0)
        eng_dbg_free(this, eng_dbg_file, 0x3eb, 0);
    return this;
}
