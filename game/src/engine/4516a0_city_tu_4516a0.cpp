extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap178.h"

extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct Obj6 {
    ~Obj6(); virtual void scalar_dtor_slot(unsigned);
};
struct Holder6 {
    int f4;
    char lom_gap_0[4]; char p08[0x1c - 8];
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; char p20[0x2c - 0x20];
    char lom_gap_3[12]; Obj6 *spr;
    Holder6();
    int rd(void *fp) __asm__("__ZN8PathMark4readEPv");
    ~Holder6(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct __attribute__((aligned(8))) SlotM6 {
    SlotM6();
    ~SlotM6();
    char b[0x4c];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) MemA {
    MemA();
    ~MemA();
    char b[0xc];
char lom_gap_0[12]; };
struct __attribute__((aligned(8))) MemB {
    MemB();
    ~MemB();
    char b[0x24];
char lom_gap_0[36]; };
struct ArmyC : Holder6 {
    char p30[0x48 - 0x30];
    char lom_gap_0[24]; int f48;
    char lom_gap_1[4]; int unit_count;
    char lom_gap_2[4]; char p50[0xc0 - 0x50];
    char lom_gap_3[104]; char c0;
    char pc1[3];
    SlotM6 slots[15];
    char p538[0x55c - 0x538];
    MemA a;
    MemB b;
    Obj6 *p58c;
    char p590[0x598 - 0x590];
    Obj6 *p598;
    char p59c[0x5dc - 0x59c];
    ArmyC();
    int read(void *fp) __asm__("__ZN5ArmyR9army_readEPv");
    ~ArmyC(); virtual void scalar_dtor_slot(unsigned);
char lom_gap_4[8]; };
struct __attribute__((aligned(8))) Slot44 {
    int z0; char lom_gap_0[4]; int  z1;
    char lom_gap_1[4]; short x; short  y;
    char lom_gap_2[4]; int idx;
    char lom_gap_3[4]; int one;
    char lom_gap_4[4]; int rest[12];
char lom_gap_5[48]; };
struct City : Holder6 {
    char p30[0x44 - 0x30];
    char lom_gap_0[20]; Obj6 *o44;
    char name[0x66 - 0x48];
    char c66;
    char p67;
    int f68; int  f6c; int  f70; int  f74; int  f78; int  f7c; int  f80;
    char p84[0xc4 - 0x84];
    Slot44 slots[9];
    char p328[0x340 - 0x328];
    char lom_gap_1[16]; int f340; int  f344;
    int f348;
    City(int a, int b);
    int read(void *fp);
    void m4515d0() __asm__("__ZN7T4515d014city_tu_4515d0Ev");
    ~City(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot11();
};
extern int g_5aa12c;
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");
int __cdecl f452e20(void *p, void *f) __asm__("__Z18city_mod_list_readPvS_");
#ifdef __LP64__
static int *city_image_out;
static void city_image(void *city, int *img)
{
    city_image_out = img;
    ((City *)city)->read(0);
    city_image_out = 0;
}
extern void (*lom_city_image)(void *, int *);
void (*lom_city_image)(void *, int *) = city_image;
#endif
int City::read(void *fp)
{
#ifdef __LP64__
    if (city_image_out) {
        for (long o = 0x48; o < 0x48 + 0x2fc; o += 4)
            city_image_out[((LOM_UNSHIFTED("src/eng/4516a0_city_tu_4516a0.cpp:116: +: object of unknown layout"), o - 0x48)) / 4] = (LOM_UNSHIFTED("src/eng/4516a0_city_tu_4516a0.cpp:116: rd: integer of unknown width: some slots here are pointers"), *(int *)((char *)this + (lom_cm(lom_offmap178_v, lom_offmap178_s, 178, 0 + lom_ix(o)) - 0)));
        return 1;
    }
#endif
    int n;
    int flag;
    rd(fp);
    if (g_5aa12c >= 0x34)
        eng_fread(&n, 4, 1, fp);
    else
        n = 0x2bc;
#ifdef __LP64__
    {
        int img[0x2fc / 4];
        int len = n < 0x2fc ? n : 0x2fc;
        eng_fread(img, len, 1, fp);
        for (int i = 0; i < len / 4; i++) {
            char *lo = (char *)this + (144) + (lom_cm(lom_offmap178_v, lom_offmap178_s, 178, 72 + lom_ix(i * 4)) - 144);
            char *hi = (char *)this + (148) + (lom_cm(lom_offmap178_v, lom_offmap178_s, 178, 76 + lom_ix(i * 4)) - 148);
            long v = img[i];
            __builtin_memcpy(lo, &v, hi - lo == 8 ? 8 : 4);
        }
    }
#else
    eng_fread(&name, n, 1, fp);
#endif
    if (n != 0x2fc)
        m4515d0();
    eng_fread(&flag, 4, 1, fp);
    if (flag != 0) {
        ArmyC *a = new ArmyC;
        o44 = (Obj6 *)a;
        a->read(fp);
    }
    if (g_5aa12c >= 0x53)
        f452e20(this, fp);
    return 1;
}
