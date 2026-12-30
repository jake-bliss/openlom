#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
int Map::load_named(lom_iptr id)
{
#ifdef __LP64__
    void *buf = g_res.file_open_local_or_cd(LOM_I2P(char *, id));
#else
    void *buf = g_res.get(id);
#endif
    if (buf == 0)
        return 0;
    if (!load_buf(buf, 1)) {
        eng_free(buf);
        return 0;
    }
    eng_free(buf);
    notify_loc(1);
    g_locobs.fn_4c5ef0(lw, lh);
    return 1;
}
