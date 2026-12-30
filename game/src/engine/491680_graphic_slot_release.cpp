#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void G6Imp::graphic_slot_release()
{
    switch (kind) {
    case 1: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        surface_memory_bytes -= 0x20;
        q->surface_free();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 4: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_58364c -= 0x14;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 2: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f495960();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 3: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_583654 -= 0x18;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 5: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f4944b0();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 6: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_583650 -= 0x10;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 7: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_58365c -= 0x38;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 8: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 9: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f494560();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 10: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_5789b8 -= 0x2c;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 11: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f46ba80();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 12: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f4e9d90();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 13: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->f49b680();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 14:
        if (p != 0) {
            lom_delete((Obj6 *)p);
            p = 0;
            lom_cst(8, &(kind),  (0));
            return;
        }
        goto done;
    case 15: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        q->crop_payload_release();
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    case 16: {
        G6Pay *q = (G6Pay *)p;
        if (q == 0)
            goto done;
        g_58362c -= 8;
        eng_dbg_free(q, eng_dbg_file, 0x3eb, 0);
        break;
    }
    default:
        goto done;
    }
done:
    p = 0;
    lom_cst(8, &(kind),  (0));
}
