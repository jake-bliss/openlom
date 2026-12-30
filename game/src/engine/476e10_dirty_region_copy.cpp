#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
struct D1RgC : G4CQ {
    G4CRc clip;
    int dirty_region_copy(D1RgC *o);
};
int D1RgC::dirty_region_copy(D1RgC *o)
{
    int cnt = o->n;
    G4CRc sv = o->clip;
    if (a < cnt) {
        G4CRc c2 = o->clip;
        ENG_FREE(data);
        clip = c2;
        data = 0;
        n = 0;
        a = 0;
        b = 0;
        c = 0;
        data = (char *)eng_dbg_alloc(cnt << 4, eng_dbg_file, 0x3fa, 0);
        if (data == 0)
            return 0;
        a = cnt;
    }
    for (int i = 0, off = 0; i < cnt; i++) {
        int *src;
        if (off < 0 || o->n <= i)
            src = 0;
        else
            src = (int *)(o->data + off);
        int *dst = (int *)(data + off);
        off += 0x10;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
    n = cnt;
    b = o->b;
    c = o->c;
    clip = sv;
    return 1;
}
