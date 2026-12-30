#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
void __stdcall sprite_fill_missing_actions(G6Mp *m)
{
    if (m->imp_seq_is_valid(10) == 0)
        m->f49b150(10, 11);
    if (m->imp_seq_is_valid(11) == 0)
        m->f49b150(11, 10);
    if (m->imp_seq_is_valid(0) == 0)
        m->f49b150(0, 1);
    if (m->imp_seq_is_valid(1) == 0)
        m->f49b150(1, 0);
    if (m->imp_seq_is_valid(2) == 0)
        m->f49b150(2, 0);
    if (m->imp_seq_is_valid(2) == 0)
        m->f49b150(2, 15);
    if (m->imp_seq_is_valid(8) == 0)
        m->f49b150(8, 19);
    if (m->imp_seq_is_valid(9) == 0)
        m->f49b150(9, 19);
    if (m->imp_seq_is_valid(14) == 0)
        m->f49b150(14, 3);
    if (m->imp_seq_is_valid(4) == 0)
        m->f49b150(4, 3);
    if (m->imp_seq_is_valid(5) == 0)
        m->f49b150(5, 3);
    int i = 0;
    do {
        if (m->imp_seq_is_valid(i) == 0)
            m->f49b150(i, 2);
        i++;
    } while (i < 0x16);
}
