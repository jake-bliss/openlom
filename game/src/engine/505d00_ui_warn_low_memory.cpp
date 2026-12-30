#include "../../include/lom/unit.h"
extern "C" {
struct G11Ms {
    unsigned dwLength, dwMemoryLoad, dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual;
};
__declspec(dllimport) void __stdcall GlobalMemoryStatus(G11Ms *);
__declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned);
}
#include "../../include/lom/direct.h"
extern char shared_string_buffer[];
int __cdecl f53a090(char *buf, const char *fmt, ...);
#define N3HW unsigned
#define N3HP(x) ((void *)(unsigned long)(x))
struct __attribute__((aligned(8))) G11Lm {
    char p[0x26c];
    char lom_gap_0[212]; N3HW hwnd;
    void ui_warn_low_memory(const char *caption, const char *a, const char *b);
};
void G11Lm::ui_warn_low_memory(const char *caption, const char *a, const char *b)
{
    G11Ms ms;
    ms.dwLength = 0x20;
    GlobalMemoryStatus(&ms);
    unsigned total = ms.dwAvailPageFile + ms.dwAvailPhys;
    if (total < 100000000) {
        f53a090(shared_string_buffer, "%s %d %s", a, total / 1000000, b);
        MessageBoxA(N3HP(hwnd), shared_string_buffer, caption, 0);
    }
}
