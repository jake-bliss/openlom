#include "../../include/lom/unit.h"
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int);
int ui_is_shift_down()
{
    short k = GetAsyncKeyState(0x10);
    if (k)
        return (unsigned)k >> 15 & 1;
    return 0;
}
