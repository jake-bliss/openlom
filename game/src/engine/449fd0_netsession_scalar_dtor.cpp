#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G2cNetD {
    G2cNetD *netsession_scalar_dtor(unsigned fl);
    void f44a000() __asm__("__ZN6G2cNet15netsession_dtorEv");
};
G2cNetD *G2cNetD::netsession_scalar_dtor(unsigned fl)
{
    f44a000();
    if ((fl & 1) && this)
        eng_dbg_free(this, eng_dbg_file, 0x3eb, 0);
    return this;
}
