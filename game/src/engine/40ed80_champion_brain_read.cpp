#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
extern GameScript *game_script_vm;
extern int next_object_uid;
struct G1CVm40ed80 {
    int f4d5fa0(void *out, int *fp) __asm__("__lom_abi_c7e2d13b62");
};
int G1CNodeC::champion_brain_read(int *fp)
{
    if (eng_fread(&f00, 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&f08, 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&f0c, 4, 1, fp) != 1)
        return 0;
    if (FR4(f10) != 1)
        return 0;
    if (((G1CVm40ed80 *)game_script_vm)->f4d5fa0(&c14, fp) == 0)
        return 0;
    int *pc = &cnt;
    if (eng_fread(pc, 4, 1, fp) != 1)
        return 0;
    int i = 0;
    if (0 < *pc) {
        int *p = arr;
        do {
            if (eng_fread(p, 4, 1, fp) != 1)
                return 0;
            i++;
            p++;
        } while (i < *pc);
    }
    if (eng_fread(&f04, 4, 1, fp) != 1)
        return 0;
    int n = f04 + 1;
    if (next_object_uid <= n)
        next_object_uid = n;
    return 1;
}
