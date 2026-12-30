#pragma once
 

#include "../../types/g1_records_2.h"
#include "../records/G1DDef.h"
G1DDef *__cdecl h427b80(int) __asm__("__Z12art_type_defi");

struct G1DCls4;
#include "../records/G1DSelf.h"

extern int g_555d70, g_555d74, current_artifact_id, g_5788c4;
#include "../records/G1DVm.h"



#pragma pack(push, 1)
#include "../../types/g1dpkt.h"
#pragma pack(pop)
#include "../records/G1DPktInit.h"
#include "../records/G1DPktSink.h"

#include "../records/G1DRec400.h"
extern G1DRec400 g_rec_5a7d90[];
#include "../records/G1DArmyQ.h"
extern int new_location_proc, g_5a7be8;
#include "../records/G1DUi.h"
extern G1DUi *game_script_vm;
#include "../records/G1DFA.h"
#include "../records/G1DCls4.h"
#include "../records/G1DCmb.h"

#include "../records/G1DAS.h"

struct G1DImpObj;
#include "../records/G1DImp.h"
struct G1DSp;
#include "../records/G1DReg.h"
extern G1DReg g_5cd334;
#include "../records/G1DN9.h"
#define G1D_N920 ((G1DN9 *)((char *)&g_584ae8 + 0x920))
#include "../records/G1DImpObj.h"
#include "../records/G1DSys.h"
extern G1DSys imp_table;
struct G1DSp {
    unsigned w0; lom_iptr w1; unsigned w2; lom_iptr w3; unsigned w4; lom_iptr w5; unsigned w6; lom_iptr w7; unsigned w8, w9; unsigned w10, w11, w12, w13, w14, w15, w16, w17;
    G1DSp();
    static void *operator new[](__SIZE_TYPE__ n) { LOM_VIEW_items_artifacts_184 return eng_dbg_alloc(lom_sz32_fn(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) {  LOM_VIEW_items_artifacts_185 eng_dbg_free(p, eng_dbg_file, 0x3fa, 0); }
    int f42dcf0();
    int f42dd70();
    int f42ddf0();
    int f42de70();
    void aura_type_free_images();
    int aura_type_load_image(int *, int *, unsigned, int *, int);
    void aura_type_free_image(int *, unsigned *);
};
#include "../records/G1DArgs.h"
extern int g_555e48[];
void *__stdcall f4b0b80(unsigned, int *, int) __asm__("__Z9g7_4b0b80jPii");
#include "../records/G1DAH.h"
#include "../../types/g1darmypair.h"
