extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"

extern char path_step_pool[];
int __cdecl eng_fread(void *p, int size, int n, void *fp);
extern int g_5aa12c;
struct Slot {
    void unit_load_slot(void *) __asm__("__ZN6G12QSv14unit_load_slotEPi");
};
struct Wk {
    void f427a40(void *, void *) __asm__("__ZN3Buf19path_pool_load_pathEPiPv");
};
struct ArmyR : ArmyUnit {
    int army_read(void *fp);
    void f4f6b00(void *) __asm__("__ZN8PathMark4readEPv");
};
#define R1(o) eng_fread(&PF(this, char, o), 1, 1, fp)
#ifdef __LP64__
#define R(o, n) do { int t = PF(this, int, o); eng_fread(&t, n, 1, fp); PF(this, int, o) = t; } while (0)
#define R4(o) R(o, 4)
#else
#define R4(o) eng_fread(&PF(this, int, o), 4, 1, fp)
#define R(o, n) eng_fread((char *)this + (o), n, 1, fp)
#endif
int ArmyR::army_read(void *fpa)
{
    void *fp = fpa;
    f4f6b00(fp);
    do { int t = PF(this, int, 136); eng_fread(&t, 4, 1, fp); lom_cst(8, &(PF(this, int, 136)),  (t)); } while (0);
    do { int t = this->owner; eng_fread(&t, 4, 1, fp); lom_cst(8, &(this->owner),  (t)); } while (0);
    int *cnt = (int *)((char *)this + (152));
#ifdef __LP64__
    do { int t = this->unit_count; eng_fread(&t, 4, 1, fp); lom_cst(8, &(this->unit_count),  (t)); } while (0);
#else
    eng_fread(cnt, 4, 1, fp);
#endif
    do { int t = this->f50; eng_fread(&t, 4, 1, fp); lom_cst(8, &(this->f50),  (t)); } while (0);
    int i = 0;
    char *p = (char *)cnt + (228);
#ifdef __LP64__
    for (i = 0; i < unit_count && i < 15; i++)
        ((Slot *)&slots[i])->unit_load_slot(fp);
    (void)p;
#else
    if (*cnt > 0) {
        p = (char *)this + 0xc4;
        do {
            ((Slot *)p)->unit_load_slot(fp);
            i++;
            p += 0x4c;
        } while (i < PF(this, int, 0x4c));
    }
#endif
    do { int t = this->f53c; eng_fread(&t, 4, 1, fp); this->f53c = t; } while (0);
    do { int t = this->f540; eng_fread(&t, 4, 1, fp); this->f540 = t; } while (0);
    do { int t = this->f544; eng_fread(&t, 4, 1, fp); this->f544 = t; } while (0);
    do { int t = this->f548; eng_fread(&t, 4, 1, fp); this->f548 = t; } while (0);
    ((Wk *)&path_step_pool)->f427a40((char *)&this->f538, fp);
    if (g_5aa12c < 0x3f) {
        int t[3];
        eng_fread((int *)&fpa, 4, 1, fp);
        eng_fread(&t[0], 4, 1, fp);
        eng_fread(&t[1], 4, 1, fp);
        eng_fread(&t[2], 4, 1, fp);
    }
    do { int t = this->f54; eng_fread(&t, 4, 1, fp); lom_cst(8, &(this->f54),  (t)); } while (0);
    do { int t = PF(this, int, 176); eng_fread(&t, 4, 1, fp); lom_cst(8, &(PF(this, int, 176)),  (t)); } while (0);
    do { int t = this->f64; eng_fread(&t, 4, 1, fp); this->f64 = t; } while (0);
#ifdef __LP64__
    {
        int img[0x58 / 4];
        eng_fread(img, 0x58, 1, fp);
        for (int i = 0; i < 0x58 / 4; i++) {
            char *lo = (char *)this + (200) + (lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 104 + lom_ix(i * 4)) - 200);
            char *hi = (char *)this + (208) + (lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 108 + lom_ix(i * 4)) - 208);
            long v = img[i];
            __builtin_memcpy(lo, &v, hi - lo == 8 ? 8 : 4);
        }
        if ((img[0] == 0xe || img[0] == 0xf) && (signed char)(img[7] >> 8) > 0)
            __builtin_memcpy((char *)this + (256), &img[7], 60);
    }
#else
    R(0x68, 0x58);
#endif
    char *a = (char *)&this->f54c;
    char *b = (char *)&this->f550;
    *(int *)a = -1;
    *(int *)b = -1;
    if (g_5aa12c >= 0x33) {
        eng_fread(a, 4, 1, fp);
        if (g_5aa12c >= 0x38)
            eng_fread(b, 4, 1, fp);
        if (g_5aa12c >= 0x3d) {
            do { int t = f5b0; eng_fread(&t, 4, 1, fp); lom_cst(8, &(f5b0),  (t)); } while (0);
            do { int t = f5b4; eng_fread(&t, 4, 1, fp); f5b4 = t; } while (0);
            do { int t = f5b8; eng_fread(&t, 4, 1, fp); f5b8 = t; } while (0);
            do { int t = this->f5bc; eng_fread(&t, 4, 1, fp); this->f5bc = t; } while (0);
            do { int t = this->f5c0; eng_fread(&t, 4, 1, fp); this->f5c0 = t; } while (0);
            do { int t = this->f5c4; eng_fread(&t, 4, 1, fp); this->f5c4 = t; } while (0);
        }
        if (g_5aa12c >= 0x42) {
            if (g_5aa12c >= 0x5d)
                do { int t = f5cc; eng_fread(&t, 4, 1, fp); f5cc = t; } while (0);
            else
                R1(2400);
            R1(2404);
        }
        if (g_5aa12c >= 0x59 && g_5aa12c <= 0x5b) {
            eng_fread((int *)&fpa, 4, 1, fp);
            if (*(int *)&fpa)
                PF(this, int, 96) |= 8;
            else
                PF(this, int, 96) &= ~8;
        }
        if (g_5aa12c >= 0x6a)
            R1(2396);
    }
    return 1;
}
