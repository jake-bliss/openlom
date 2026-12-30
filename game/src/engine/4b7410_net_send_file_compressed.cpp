#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes.h"
#include "../../include/lom/direct.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct J2ZStreamLp {
    unsigned char *next_in;
    unsigned avail_in;
    unsigned long total_in;
    unsigned char *next_out;
    unsigned avail_out;
    unsigned long total_out;
    char *msg;
    void *state;
    void *zalloc, *zfree, *opaque;
    int data_type;
    unsigned long adler, reserved;
};
extern "C" int lom_z_deflate_init(void *, int, const char *, int);
extern "C" int lom_z_deflate(void *, int);
extern "C" int lom_z_deflate_end(void *);
#define J2ZStream J2ZStreamLp
#define f533900(z, l, v, n) lom_z_deflate_init((z), (l), (v), (int)sizeof(J2ZStreamLp))
#define f533be0(z, f) lom_z_deflate((z), (f))
#define f533f50(z) lom_z_deflate_end(z)
#endif
int J2Xfer::net_send_file_compressed(int kind, int who, int c)
{
    J2XPkt pkt;
    const char *name = Net_3::f4b9570(kind, c);
    pkt.f48cc70(0x1f);
    pkt.kind = (char)kind;
    pkt.c = (short)c;
    pkt.who = (unsigned char)who;
    void *hf = CreateFileA(name, 0x80000000, 1, 0, 3, 0x8000000, 0);
    if (hf == (void *)-1)
        return 0;
    void *hm = CreateFileMappingA(hf, 0, 2, 0, 0, 0);
    if (hm == 0)
        return 0;
    unsigned long size = GetFileSize(hf, 0);
    void *base = MapViewOfFile(hm, 4, 0, 0, 0);
    J2ZStream z;
    z.next_in = (unsigned char *)base;
    z.avail_in = size;
    z.next_out = (unsigned char *)pkt.out;
    z.avail_out = 0x78;
    z.zalloc = 0;
    z.zfree = 0;
    int ir = f533900(&z, -1, str_zlib_version, 0x38);
    if (ir != 0)
        return 0;
    int off = 0;
    int last = -5;
    unsigned r;
    do {
        unsigned char *p1 = z.next_in;
        pkt.off = off;
        z.avail_out = 0x78;
        pkt.len = 0x78;
        z.next_out = (unsigned char *)pkt.out;
        r = f533be0(&z, 4);
        int used = LOM_PD32(z.next_in, p1);
        pkt.len = pkt.len - z.avail_out;
        if (r != 0 && r != 1) {
            pkt.off = 0;
            pkt.len = 0;
            ((J2Sink *)&g_584ae8)->f489b70(&pkt);
            UnmapViewOfFile(base);
            CloseHandle(hm);
            CloseHandle(hf);
            f533f50(&z);
            return 0;
        }
        if (snet)
            snet->s12();
        if (who != 0) {
            mask = 1 << who;
        } else {
            for (int i = 1;; i++) {
                int n = (snet && snet->nplayers >= 1) ? snet->nplayers : 1;
                if (i > n)
                    break;
                int o = snet ? snet->net_local_computer_id() : 1;
                if (i != o)
                    mask = (1 << i) | mask;
            }
        }
        int pct = (off * 100) / (int)size;
        pkt.pct = pct;
        ((J2Sink *)&g_584ae8)->f489b70(&pkt);
        if (f4b6f10() == 0) {
            UnmapViewOfFile(base);
            CloseHandle(hm);
            CloseHandle(hf);
            f533f50(&z);
            return 0;
        }
        if ((char)kind == 'M' && pct - last >= 5)
            last = pct;
        off += used;
    } while (r != 1);
    UnmapViewOfFile(base);
    CloseHandle(hm);
    CloseHandle(hf);
    f533f50(&z);
    pkt.off = 1;
    pkt.len = 0;
    ((J2Sink *)&g_584ae8)->f489b70(&pkt);
    return 1;
}
#else
int J2Xfer::net_send_file_compressed(int kind, int who, int c)
{
    J2XPkt pkt;
    const char *name = Net_3::f4b9570(kind, c);
    pkt.f48cc70(0x1f);
    pkt.kind = (char)kind;
    pkt.c = (short)c;
    pkt.who = (unsigned char)who;
    void *hf = CreateFileA(name, 0x80000000, 1, 0, 3, 0x8000000, 0);
    if (hf == (void *)-1)
        return 0;
    void *hm = CreateFileMappingA(hf, 0, 2, 0, 0, 0);
    if (hm == 0)
        return 0;
    unsigned long size = GetFileSize(hf, 0);
    void *base = MapViewOfFile(hm, 4, 0, 0, 0);
    J2ZStream z;
    z.next_in = (unsigned char *)base;
    z.avail_in = size;
    z.next_out = (unsigned char *)pkt.out;
    z.avail_out = 0x78;
    z.zalloc = 0;
    z.zfree = 0;
    int ir = f533900(&z, -1, str_zlib_version, 0x38);
    if (ir != 0)
        return 0;
    int off = 0;
    int last = -5;
    unsigned r;
    do {
        unsigned char *p1 = z.next_in;
        pkt.off = off;
        z.avail_out = 0x78;
        pkt.len = 0x78;
        z.next_out = (unsigned char *)pkt.out;
        r = f533be0(&z, 4);
        int used = z.next_in - p1;
        pkt.len = pkt.len - z.avail_out;
        if (r != 0 && r != 1) {
            pkt.off = 0;
            pkt.len = 0;
            ((J2Sink *)&g_584ae8)->f489b70(&pkt);
            UnmapViewOfFile(base);
            CloseHandle(hm);
            CloseHandle(hf);
            f533f50(&z);
            return 0;
        }
        if (snet)
            snet->s12();
        if (who != 0) {
            mask = 1 << who;
        } else {
            for (int i = 1;; i++) {
                int n = (snet && snet->nplayers >= 1) ? snet->nplayers : 1;
                if (i > n)
                    break;
                int o = snet ? snet->net_local_computer_id() : 1;
                if (i != o)
                    mask = (1 << i) | mask;
            }
        }
        int pct = (off * 100) / (int)size;
        pkt.pct = pct;
        ((J2Sink *)&g_584ae8)->f489b70(&pkt);
        if (f4b6f10() == 0) {
            UnmapViewOfFile(base);
            CloseHandle(hm);
            CloseHandle(hf);
            f533f50(&z);
            return 0;
        }
        if ((char)kind == 'M' && pct - last >= 5)
            last = pct;
        off += used;
    } while (r != 1);
    UnmapViewOfFile(base);
    CloseHandle(hm);
    CloseHandle(hf);
    f533f50(&z);
    pkt.off = 1;
    pkt.len = 0;
    ((J2Sink *)&g_584ae8)->f489b70(&pkt);
    return 1;
}
#endif
