#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap119.h"

#include "../../include/lom/game/interface/hud_time.h"
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *cs);
#include "../../include/lom/direct.h"
typedef void(__stdcall *D3Tcb4780e0)(unsigned, unsigned, unsigned long, unsigned long, unsigned long);
extern "C" __declspec(dllimport) unsigned __stdcall timeSetEvent(unsigned d, unsigned r, D3Tcb4780e0 cb, unsigned long u, unsigned f);
void __stdcall f4b36d0(unsigned, unsigned, unsigned long, unsigned long, unsigned long) __asm__("__Z21snd_stream_pump_timeriiiii");
struct __attribute__((aligned(8))) D3A4780e0 {
    char b[0xd0];
    D3A4780e0() __asm__("__lom_thisret___ZN4G4CE7f47a730Ev");
    ~D3A4780e0() __asm__("__lom_thisret___ZN4G4CE7f47a770Ev");
char lom_gap_0[16]; };
struct __attribute__((aligned(8))) D3B4780e0 {
    char b[12];
    D3B4780e0() __asm__("__lom_thisret___ZN5G4CT37f477f20Ev");
    ~D3B4780e0() __asm__("__lom_thisret___ZN5G4CT37f477f40Ev");
char lom_gap_0[12]; };
struct __attribute__((aligned(8))) D3C4780e0 {
    char b[300];
    D3C4780e0() __asm__("__lom_thisret___Z9g7_4b3290P4G7Z1");
    ~D3C4780e0() __asm__("__lom_thisret___Z7op_noopP10GameScript");
char lom_gap_0[12]; };
struct __attribute__((aligned(8))) sound_manager_ctor {
    char p0[0x78c];
    char lom_gap_0[252]; D3A4780e0 a[10];
    char p2[0xfb4 - 0xfac];
    D3B4780e0 b;
    D3C4780e0 c[2];
    char p3[0x13b8 - 0x1218];
    sound_manager_ctor();
char lom_gap_1[24]; };
extern int sound_memory_bytes;
sound_manager_ctor::sound_manager_ctor()
{
    unsigned *t = (unsigned *)this;
    void **h = (void **)t;
    sound_memory_bytes = sound_memory_bytes + 0x13b8;
    lom_cst(8, &(t[(1378)]),  (0));
    unsigned *r = t + (120);
    int n = 5;
    do {
        *h = 0;
        unsigned *q = r;
        for (int k = 7; k != 0; k--) {
            *q = 0xffffffff;
            q++;
        }
        h++;
        r += 7;
        n--;
    } while (n != 0);
    r = t + (155);
    h = (void **)(t + (10));
    n = 0x32;
    do {
        *h = 0;
        unsigned *q = r;
        for (int k = 7; k != 0; k--) {
            *q = 0xffffffff;
            q++;
        }
        h++;
        r += 7;
        n--;
    } while (n != 0);
    r = t + (505);
    h = (void **)(t + (110));
    n = 5;
    do {
        *h = 0;
        unsigned *q = r;
        for (int k = 7; k != 0; k--) {
            *q = 0xffffffff;
            q++;
        }
        h++;
        r += 7;
        n--;
    } while (n != 0);
    r = t + (1368);
    t[(1107)] = 0;
    for (int k2 = 7; k2 != 0; k2--) {
        lom_cst(8, &(t[((lom_cm(lom_offmap119_v, lom_offmap119_s, 119, 0 + lom_ix(0x4e6 + 7 - k2) * 4) - 0) / 4)]),  (0xffffffff));
        ;
    }
    t[(1272)] = 0;
    t[(1361)] = 200;
    t[(1362)] = 0x14;
    lom_cst(8, &(t[(540)]),  (0));
    lom_cst(8, &(t[(542)]),  (0));
    t[(544)] = 0xffffffff;
    t[(1350)] = 0xffffffff;
    *(char *)(t + (1345)) = 1;
    t[(1351)] = 0;
    t[(1352)] = 0;
    t[(1360)] = 0;
    t[(1106)] = 0xffffffff;
    InitializeCriticalSection(t + ( 1273 ));
    t[(1359)] = 1;
    t[(1280)] = 1;
    t[(1354)] = 0;
    t[(1355)] = 0;
    t[(1356)] = 0;
    t[(1357)] = 0;
    t[(1358)] = 0;
    t[(1353)] = 0xffffffff;
    t[(1363)] = 0;
    t[(1364)] = 0;
    t[(1279)] = 2;
    *((char *)t + (5381)) = 0;
    t[(1270)] = timeSetEvent(t[(1361)], t[(1362)], f4b36d0, 0, 1);
}
