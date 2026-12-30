#include "../../include/lom/unit.h"
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
int ui_is_ctrl_down()
{
    short k = GetAsyncKeyState(0x11);
    if (k)
        return (unsigned)k >> 15 & 1;
    return 0;
}
