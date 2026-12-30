#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
extern GameScript *game_script_vm;
extern "C" void *lom_byte_at(void *, long); struct G1BVmR {
    int f4d5fa0(void *a, int *fp) __asm__("__lom_abi_c7e2d13b62");
};
int G1BNodeA::tick_alarm_node_read(int *fp)
{
    if (eng_fread(&w[0], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[1], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[2], 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&w[3], 4, 1, fp) == 1) {
        if (((G1BVmR *)game_script_vm)->f4d5fa0(&w[4], fp) == 0)
            return 0;
        int *pc = (int *)lom_byte_at(this, 76);
        if (eng_fread(pc, 4, 1, fp) == 1) {
            int i = 0;
            if (0 < *pc) {
                int *p = (int *)lom_byte_at(this, 32);
                do {
                    if (eng_fread(p, 4, 1, fp) != 1)
                        return 0;
                    i++;
#ifdef __LP64__
                    p += i == 1 ? 2 : 1;
#else
                    p++;
#endif
                } while (i < *pc);
            }
            return 1 - (({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((idx)),  (t_)); r_; }) != 1);
        }
        return 0;
    }
    return 0;
}
