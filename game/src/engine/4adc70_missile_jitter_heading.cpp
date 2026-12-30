#include "../../include/lom/unit.h"
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
#pragma intrinsic(cos, sin)
extern const double g_54db60;
int __cdecl f504f00(int, int) __asm__("_game_rand_range");
struct __attribute__((aligned(8))) T4adc70 {
    char p00[0x68];
    char lom_gap_0[68]; float radius;
    char p6c[0xb0 - 0x6c];
    float dx; float  dy;
    char pb8[0xc8 - 0xb8];
    float angle;
    void missile_jitter_heading();
};
void T4adc70::missile_jitter_heading()
{
    int r = f504f00(-0x5a, 0x5a);
    float a = r * g_54db60 + angle;
    float s = sin(a);
    float c = cos(a);
    dx = c * radius;
    dy = s * radius;
    angle = a;
}
