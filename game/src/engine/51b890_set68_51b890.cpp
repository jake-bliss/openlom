#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G11L {
    int w[63];
    void f51b820() __asm__("__ZN5G11Ar19ai_free_region_dataEv");
#ifdef __LP64__
    void ai_resize_region_data() __asm__("__ZN4D2Rg21ai_resize_region_dataEv");
#else
    int ai_resize_region_data();
#endif
    int set68_51b890(int x);
};
int G11L::set68_51b890(int x)
{
    f51b820();
    w[(41)] = x;
#ifdef __LP64__
    ai_resize_region_data();
    return 0;
#else
    return ai_resize_region_data();
#endif
}
