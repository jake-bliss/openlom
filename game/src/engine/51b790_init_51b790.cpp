#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,176,328,352};
static const int lom_cv0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,112,116,224,252,256,276};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,84};
struct G11Sb {
    void ai_plan_attack_ctor() __asm__("__ZN4G8Cs19ai_plan_attack_ctorEv");
};
struct G11In {
    int a;
    char lom_gap_0[4]; int pad0[3];
    char lom_gap_1[12]; int w[33];
    int d68;
    int pad1;
    char lom_gap_3[4]; int d70;
    char lom_gap_4[4]; int pad2[(0xb8 - 0x74) / 4];
    int db8;
    int dbc;
    int pad3[(0xe0 - 0xc0) / 4];
    char lom_gap_5[4]; G11Sb sub;
    char pad4[0xfc - 0xe1];
    G11In *self;
    G11In *init_51b790();
};
G11In *G11In::init_51b790()
{
    sub.ai_plan_attack_ctor();
    lom_cst(8, &(a),  (0));
    dbc = 0;
    lom_cst(8, &(d70),  (0));
    d68 = -1;
    db8 = -1;
    for (int i = 0; i < 22; i++) lom_cst(lom_cnw(lom_cn0, 18, (char *)&(w[((lom_cm(lom_cv0, lom_cs0, 22, 16 + lom_ix(i) * 4) - 32) / 4)]) - (char *)(w) + 32), &(w[((lom_cm(lom_cv0, lom_cs0, 22, 16 + lom_ix(i) * 4) - 32) / 4)]),  (-1));
    self = this;
    return this;
}
