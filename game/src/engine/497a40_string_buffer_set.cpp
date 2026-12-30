#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Buf::string_buffer_set(const char *src, int n)
{
    int sz = n + 1;
    if (cap < sz) {
        if (p != 0) {
            ENG_FREE(p);
            p = 0;
        }
        p = (char *)eng_dbg_alloc(sz, eng_dbg_file, 0x3fa, 0);
    }
    if (p != 0) {
        cap = sz;
        memmove(p, src, sz);
    }
}
