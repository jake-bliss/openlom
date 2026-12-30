#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
extern char g_55b168[][8];
#ifdef __LP64__
extern "C" int feof(void *);
#define AT_EOF(f) feof((void *)(f))
#else
#define AT_EOF(f) ((f)[0xc] & 0x10)
#endif
struct __attribute__((aligned(8))) E2Gs483010 : GameState {
    int save_file_read_header_only(const char *name, char *a, char *b);
    int f483a10(void *fp, char *a, char *b) __asm__("__ZN5G5GsH16save_header_readEPvPcS1_");
};
int E2Gs483010::save_file_read_header_only(const char *name, char *a, char *b)
{
    f0 = 0;
    char *fp = (char *)((E2Open *)&g_584ae8)->f4fe6e0(name);
    if (fp == 0)
        return 0;
    fa4 = f548e10(f548ec0(fp));
    char tag[8];
    for (;;) {
        if (f5397f0(tag, 8, 1, fp) != 1)
            tag[0] = 0;
        if (AT_EOF(fp))
            return 1;
        int i;
        for (i = 0; i < 9; i++)
            if (strncmp(tag, g_55b168[i], 7) == 0)
                break;
        if (i == 9)
            break;
        if (i != 5) {
            if (i == 8 && f483a10(fp, a, b)) {
                char c = a[0x2f];
                a[0x2d] = 1;
                if (c > 1)
                    c = 1;
                a[0x2d] = c;
                if (c <= a[0x2e])
                    c = a[0x2e];
                a[0x2d] = c;
                f5394d0(fp);
                return 1;
            }
            break;
        }
        if (f5397f0(&f0, 4, 1, fp) == 0)
            break;
    }
    f5394d0(fp);
    return 0;
}
