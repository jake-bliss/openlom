#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/direct.h"
extern "C" __declspec(dllimport) int __stdcall IsWindow(unsigned h);
extern "C" __declspec(dllimport) int __stdcall PostMessageA(unsigned h, unsigned m, unsigned w, long l);
extern char str_app_exit[];
struct __attribute__((aligned(8))) G10Wc {
    char p[0x26c];
    char lom_gap_0[212]; unsigned hwnd;
    void app_post_close();
};
void G10Wc::app_post_close()
{
    if (IsWindow(hwnd)) {
        OutputDebugStringA(str_app_exit);
        PostMessageA(hwnd, 0x10, 0, 0);
    }
}
