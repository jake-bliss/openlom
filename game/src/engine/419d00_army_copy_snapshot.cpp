extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct ImpBlk {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct ArmyCp {
    Blk44 base;
    int f44; char lom_gap_0[4]; int  f48; char lom_gap_1[4]; int  unit_count; char lom_gap_2[4]; int  f50; char lom_gap_3[4]; int  f54; char lom_gap_4[4]; int  f58; char lom_gap_5[4]; int  f5c; int  f60; int  f64;
    Blk58 blk68;
    int fc0;
    Blk4c slots[15];
    int f538; char lom_gap_6[4]; int  f53c; int  f540; int  f544; int  f548; int  f54c; int  f550; int  f554; int  f558;
    Blk0c blk55c;
    ImpBlk blk568;
    int f58c; char lom_gap_7[4]; int  f590; int  f594; int  f598; char lom_gap_8[4]; int  f59c; int  f5a0; int  f5a4; int  f5a8;
    char f5ac;
    char lom_gap_9[7]; int f5b0; char lom_gap_10[4]; int  f5b4; int  f5b8; int  f5bc; int  f5c0; int  f5c4;
    char f5c8;
    int f5cc;
    char f5d0;
    int f5d4;
    char f5d8;
    ArmyCp *army_copy_snapshot(const ArmyCp *s);
};
ArmyCp *ArmyCp::army_copy_snapshot(const ArmyCp *s)
{
    base = s->base;
    lom_cst(8, &(base.d[(22)]),  (0));
    lom_cst(8, &(f44),  (lom_cld(8, &(s->f44))));
    lom_cst(8, &(f48),  (lom_cld(8, &(s->f48))));
    lom_cst(8, &(unit_count),  (lom_cld(8, &(s->unit_count))));
    lom_cst(8, &(f50),  (lom_cld(8, &(s->f50))));
    lom_cst(8, &(f54),  (lom_cld(8, &(s->f54))));
    lom_cst(8, &(f58),  (lom_cld(8, &(s->f58))));
    f5c = s->f5c;
    f60 = s->f60;
    f64 = s->f64;
    blk68 = s->blk68;
    fc0 = s->fc0;
    for (int i = 0; i < 15; i++)
        slots[i] = s->slots[i];
    lom_cst(8, &(f538),  (lom_cld(8, &(s->f538))));
    f53c = s->f53c;
    f540 = s->f540;
    f544 = s->f544;
    f548 = s->f548;
    f54c = s->f54c;
    f550 = s->f550;
    f554 = s->f554;
    f558 = s->f558;
    blk55c = s->blk55c;
    blk568 = s->blk568;
    lom_cst(8, &(f58c),  (lom_cld(8, &(s->f58c))));
    f590 = s->f590;
    f594 = s->f594;
    lom_cst(8, &(f598),  (lom_cld(8, &(s->f598))));
    f59c = s->f59c;
    f5a0 = s->f5a0;
    f5a4 = s->f5a4;
    f5a8 = s->f5a8;
    f5ac = s->f5ac;
    lom_cst(8, &(f5b0),  (lom_cld(8, &(s->f5b0))));
    f5b4 = s->f5b4;
    f5b8 = s->f5b8;
    f5bc = s->f5bc;
    f5c0 = s->f5c0;
    f5c4 = s->f5c4;
    f5c8 = s->f5c8;
    f5cc = s->f5cc;
    f5d0 = s->f5d0;
    f5d4 = s->f5d4;
    f5d8 = s->f5d8;
    return this;
}
