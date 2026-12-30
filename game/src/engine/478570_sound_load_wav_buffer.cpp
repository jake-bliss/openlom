#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
extern "C" void *__cdecl memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
extern int g_584af0;
int __cdecl f53aa30(const char *a, const char *b, int n);
struct E1Fl {
    char *data;
    int a;
    char lom_gap_0[4]; int size;
    char lom_gap_1[4]; int b; int  c;
    E1Fl(const char *name, int z, char *buf, int n, int mode) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~E1Fl() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
struct E1Wf {
    short tag;
    short ch;
    int rate;
    int avg;
    short blk;
    short bits;
    int cb;
};
struct E1Db {
    int size, flags, bytes, rsv;
    E1Wf *wf;
};
struct E1Dv {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall mk(E1Db *d, int *out, int z);
};
struct E1Bv {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall lock(int off, int n, void **p1, int *n1, void **p2, int *n2, int fl);
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16();
    virtual int __stdcall v17();
    virtual int __stdcall v18();
    virtual int __stdcall unlock(void *p1, int n1, void *p2, int n2);
};
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
#endif
int G4CSndObj::sound_load_wav_buffer(int id, int *slot)
{
    char buf[0x10000];
    struct Fr {
        int n1;
        unsigned size;
        void *p1;
        unsigned lim;
        int tag;
        char *wav;
        E1Wf wf;
            union { E1Db db; struct { int pad[4]; unsigned short chn; } c; } u;
        G4CSndObj *self;
        int rate;
    } F;
    F.self = this;
    F.p1 = 0;
    F.wav = 0;
    unsigned short bits;
    if (lom_cld(8, &(f13b4)) == 0)
        return 0;
    const char *name = ((const char **) ( lom_cld ( 8 , &PF(this, int, 4448 ) )))[id];
    if (name == 0)
        return 0;
    if (*name == 0)
        return 0;
    E1Fl fl(name, 0, buf, 0x10000, g_584af0 ? 0 : 3);
    char *data = fl.data;
    if (data == 0)
        return 0;
    F.size = fl.size;
    unsigned off = 0xc;
    unsigned len;
    if (off < F.size) {
        F.lim = F.size + 4;
        bits = (unsigned short)F.lim;
        do {
            if (F.lim < off)
                break;
            F.tag = *(int *)(data + off);
#ifdef __LP64__
            if (getenv("LOM_TRACE_LOC"))
                lom_log(1, "trace_snd name=%s off=%u tag=%08x size=%u", name, off, (unsigned)F.tag, F.size);
#endif
            off += 4;
            if (F.lim < off)
                break;
            len = *(int *)(data + off);
            off += 4;
            if (f53aa30((char *)&F.tag, "fmt", 3) == 0) {
                if (F.size + 0x10 < off)
                    break;
                F.u.c.chn = *(short *)(data + off + 2);
                off += 4;
                F.rate = *(int *)(data + off);
                bits = *(short *)(data + off + 10);
                off += 10;
                off = off + len - 14;
            } else {
                if (f53aa30((char *)&F.tag, "data", 4) == 0) {
                    if (F.size + len < off)
                        return 0;
                    F.wav = (char *)eng_dbg_alloc(len, eng_dbg_file, 0x3fa, 0);
                    if (F.wav == 0)
                        return 0;
                    memcpy(F.wav, data + off, len);
                    break;
                }
                off += len;
            }
        } while (off < F.size);
    }
    if (F.wav == 0)
        return 0;
    F.wf.tag = 0;
    F.wf.ch = F.u.c.chn;
    F.wf.rate = 0;
    F.wf.avg = 0;
    F.wf.blk = 0;
    F.wf.bits = bits;
    F.wf.cb = 0;
    F.wf.blk = (short)((bits * F.u.c.chn) >> 3);
    F.wf.rate = F.rate;
    F.wf.avg = F.rate * (unsigned short)F.wf.blk;
    F.u.db.rsv = 0;
    F.u.db.bytes = len;
    F.u.db.wf = &F.wf;
    F.wf.tag = 1;
    F.u.db.size = 0x14;
    F.u.db.flags = 0xe2;
    if (PF(F.self, E1Dv *, 5512)->mk(&F.u.db, slot, 0) != 0) {
        eng_dbg_free(F.wav, eng_dbg_file, 0x3eb, 0);
        return 0;
    }
    sound_memory_bytes += F.u.db.bytes;
    ((E1Bv *)lom_cld(8, &(*slot)))->lock(0, len, &F.p1, &F.n1, 0, 0, 0);
    memcpy(F.p1, F.wav, F.n1);
    ((E1Bv *)lom_cld(8, &(*slot)))->unlock(F.p1, F.n1, 0, 0);
    eng_dbg_free(F.wav, eng_dbg_file, 0x3f6, 0);
    return 1;
}
