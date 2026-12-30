extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,84,88,92,96,100,104,108,112,116,120,124,128,132,136,140,144};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,84,88,92,96,100,104,108,112,116,120,124,128,132,136,140,144};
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
struct BldgC : Holder6 {
    char p30[0x40 - 0x30];
    char lom_gap_0[16]; int f40;
    char lom_gap_1[4]; int f44;
    Obj6 *o48;
    int f4c;
    char lom_gap_2[4]; char p50[0x54 - 0x50];
    char lom_gap_3[4]; short s54;
    short s56;
    char lom_gap_4[4]; int f58;
    char lom_gap_5[4]; int f5c;
    char lom_gap_6[4]; char p60[0x64 - 0x60];
    char lom_gap_7[4]; int f64;
    char lom_gap_8[4]; char p68[0x78 - 0x68];
    char lom_gap_9[16]; int f78;
    char lom_gap_10[4]; int f7c;
    char lom_gap_11[4]; int f80;
    char lom_gap_12[4]; char p84[0x90 - 0x84];
    char lom_gap_13[12]; int f90;
    void m43bac0(int *p);
    int read(void *fp);
    BldgC();
    ~BldgC(); virtual void scalar_dtor_slot(unsigned);
};
extern int g_5aa12c;
int __cdecl eng_fread(void *p, int size, int n, void *fp) __asm__("_lom_crt_fread");
int BldgC::read(void *fp)
{
    int n;
    int flag;
    rd(fp);
    eng_fread(&n, 4, 1, fp);
#ifdef __LP64__
    {
        int img[0x44 / 4];
        int len = n < 0x44 ? n : 0x44;
        eng_fread(img, len, 1, fp);
        for (int i = 0; i < len / 4; i++) {
            char *lo = (char *)this + (152) + (lom_cm(lom_cv0, lom_cs0, 37, 76 + lom_ix(i * 4)) - 152);
            char *hi = (char *)this + (160) + (lom_cm(lom_cv0, lom_cs0, 37, 80 + lom_ix(i * 4)) - 160);
            long v = img[i];
            __builtin_memcpy(lo, &v, hi - lo == 8 ? 8 : 4);
        }
    }
#else
    eng_fread(&f4c, n, 1, fp);
#endif
    eng_fread(&f90, 4, 1, fp);
    if (g_5aa12c >= 0x3b) {
        eng_fread(&flag, 4, 1, fp);
        if (flag != 0) {
            ArmyC *a = new ArmyC;
            o48 = (Obj6 *)a;
            a->read(fp);
        }
    }
    if (g_5aa12c >= 0x5a) {
#ifdef __LP64__
        int t = f44;
        eng_fread(&t, 4, 1, fp);
        lom_cst(8, &(f44),  (t));
#else
        eng_fread(&f44, 4, 1, fp);
#endif
    }
    return 1;
}
