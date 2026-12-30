#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) G11Qw {
    int w[5];
    int promise_write(void *fp);
char lom_gap_0[20]; };
int G11Qw::promise_write(void *fp)
{
    (LOM_UNSHIFTED("src/eng/509fc0_promise_write.cpp:8: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[0], 4, 1, fp));
    (LOM_UNSHIFTED("src/eng/509fc0_promise_write.cpp:9: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(2)], 4, 1, fp));
    (LOM_UNSHIFTED("src/eng/509fc0_promise_write.cpp:10: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(4)], 4, 1, fp));
    (LOM_UNSHIFTED("src/eng/509fc0_promise_write.cpp:11: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(6)], 4, 1, fp));
    (LOM_UNSHIFTED("src/eng/509fc0_promise_write.cpp:12: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&w[(8)], 4, 1, fp));
    return 1;
}
