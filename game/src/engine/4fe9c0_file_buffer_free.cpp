#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
static __inline void g10_fr(void *q)
{
    if (q != 0)
        eng_dbg_free(q, eng_dbg_file, 0x3f6, 0);
}
struct G10Fi {
    void *p;
#ifdef __LP64__
    char lom_fp[0x10];
#else
    char pad[8];
#endif
    unsigned char fl;
    void file_buffer_free();
};
void G10Fi::file_buffer_free()
{
    if (p != 0 && !(fl & 4))
        g10_fr(p);
}
