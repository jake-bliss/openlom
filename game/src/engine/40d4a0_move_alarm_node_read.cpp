#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
extern GameScript *game_script_vm;
struct G1CVm40d4a0 {
    int f4d5fa0(void *a, int *fp) __asm__("__lom_abi_c7e2d13b62");
};
struct __attribute__((aligned(8))) G1CRec40d4a0 {
    char p00[8];
    char lom_gap_0[8]; int a8;
    char lom_gap_1[4]; int ac;
    char lom_gap_2[4]; char p10[4];
    char lom_gap_3[4]; int e14[10];
    char lom_gap_4[40]; int cnt;
    char lom_gap_5[4]; char p40[4];
    char lom_gap_6[4]; int f44;
    int move_alarm_node_read(int *fp);
};
int G1CRec40d4a0::move_alarm_node_read(int *fp)
{
    int r = ((G1CVm40d4a0 *)game_script_vm)->f4d5fa0(this, fp);
    if (r == 0)
        return r;
    if (({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((a8)),  (t_)); r_; }) != 1)
        return 0;
    if (((G1CVm40d4a0 *)game_script_vm)->f4d5fa0(&ac, fp) == 0)
        return 0;
    int *pc = &cnt;
    if ((LOM_UNSHIFTED("src/eng/40d4a0_move_alarm_node_read.cpp:32: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(pc, 4, 1, fp)) == 1) {
        int i = 0;
        if (0 < *pc) {
            int *p = e14;
            do {
                if (eng_fread(p, 4, 1, fp) != 1)
                    return 0;
                i++;
#ifdef __LP64__
                p += 2;
#else
                p++;
#endif
            } while (i < *pc);
        }
        return 1 - (eng_fread(&f44, 4, 1, fp) != 1);
    }
    return 0;
}
