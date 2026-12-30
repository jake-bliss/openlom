#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define FR4(lv) ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); (lv) = t_; r_; })
#else
#define FR4(lv) eng_fread(&(lv), 4, 1, fp)
#endif
struct __attribute__((aligned(8))) G11Q {
    int w[5];
    int promise_read(void *fp);
char lom_gap_0[20]; };
int G11Q::promise_read(void *fp)
{
    ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((w[0])),  (t_)); r_; });
    ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((w[(2)])),  (t_)); r_; });
    ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((w[(4)])),  (t_)); r_; });
    ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((w[(6)])),  (t_)); r_; });
    ({ int t_ = 0; int r_ = eng_fread(&t_, 4, 1, fp); lom_cst(8, &((w[(8)])),  (t_)); r_; });
    return 1;
}
