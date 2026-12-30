#pragma once

struct Entity;
struct G7Att;
struct G7Ds2;
struct G7DsVt;
struct G7Dsd;
struct G7Dv2;
struct G7Ifc;
struct G7IfcVt;
struct G7Sr;
struct G7Wf;

struct G7Att {
    int v[10];
    int w[13];
    int f5c, f60;
    void f49f200();
    G7Att *f49f230();
    int player_intel_read(void *fp);
    int player_intel_write(void *fp);
    int player_intel_get(int i);
    void player_intel_add_clamped(int i, int d, int lim);
    void player_intel_set_clamped(int i, int x, int lim);
    void f49f3c0(int lim);
    void player_intel_raise_to_floor(int lim);
};

struct G7Hook {
    int lightning_set_data(void *p, int i);
    int lightning_get_data(void *p, int i);
};

struct G7Ob3 {
    char p[0x18];
    char lom_gap_0[24]; int w1c;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
};

struct G7Q {
    char p[0x138];
    char s138[4];
    void f4b2d60();
};

struct G7Ff {
    unsigned a[5];
    char name[0x104];
};

struct G7Sr {
    short s0;
    char p2[2];
    unsigned char fl4;
    char p5[3];
    Entity *e8;
};

struct G7Sf {
    char p[0x4e];
    char lom_gap_0[76]; short n4e;
    G7Sr *a50;
    short f54;
    Entity *f58;
};

struct G7Fr8 {
    int p0, p4;
    int *p8;
    void f4af520();
    void f4b0e00();
    int mount_types_alloc(int n);
};

struct G7V {
    virtual void *d(int fl);
};

struct __attribute__((aligned(8))) G7Tr3 {
    void *a;
    void *b;
    void *c;
    int mount_sprites_any();
};

struct G7Ar {
    int p0, n;
    lom_iptr base;
    lom_iptr f4b0ee0(int i);
    void mount_types_release_imps();
};

struct G7GrB {
    char *base;
    int p4; char lom_gap_0[4]; int  p8;
    char lom_gap_1[4]; int stride;
};

struct G7Blk {
    int w[0x29];
};

struct G7IfcVt {
    void *s0, *s1;
    void (__stdcall *rel)(G7Ifc *);
    void *s3;
    int (__stdcall *getpos)(G7Ifc *, unsigned *, unsigned *);
    void *s5[6];
    int (__stdcall *lock)(G7Ifc *, unsigned, unsigned, void **, unsigned *, void *, void *, unsigned);
    int (__stdcall *play)(G7Ifc *, int, int, int);
    void *s13[2];
    int (__stdcall *setvol)(G7Ifc *, int);
    void *s16[2];
    void (__stdcall *stop)(G7Ifc *);
    int (__stdcall *unlock)(G7Ifc *, void *, unsigned, void *, unsigned);
};

struct G7Ifc {
    G7IfcVt *vt;
};

struct G7Sb {
    G7Ifc *s;
    void *fp;
    int state;
    int w0c;
    unsigned size, bytes, half;
    int mode;
    int w20;
    int done, stop;
    char name[256];
    void snd_stream_close();
    int snd_stream_open_wav(char *name);
    int snd_stream_start_file(char *name, int a);
};
static_assert(sizeof(G7Sb) == 312, "the stride of the two streams");

struct G7Music {
    char p0[4428];
    int menu_mood;
    char p1150[24];
    G7Sb stream[2];
    unsigned timer;
    int w13dc;
    int in_pump;
    char lock[24];
    int mood, level;
    char next[256];
    char variant, part;
    char p1506[18];
    int last_mood;
    char p151c[12];
    int volume;
    int w152c;
    int speech_volume;
    char p1534[28];
    int show_name;
    char *path;
    char p1560[40];
    void *ds;
};
static_assert(__builtin_offsetof(G7Music, stream) == 4456 && __builtin_offsetof(G7Music, mood) == 5116 && __builtin_offsetof(G7Music, variant) == 5380 &&
                  __builtin_offsetof(G7Music, last_mood) == 5400 && __builtin_offsetof(G7Music, speech_volume) == 5424 &&
                  __builtin_offsetof(G7Music, path) == 5464 && __builtin_offsetof(G7Music, ds) == 5512,
              "the sound manager at g_585408");

struct __attribute__((aligned(8))) G7Sx {
    char p[0x4c0];
    char lom_gap_0[736]; char s4c0[0x20];
    char lom_gap_1[32]; char s4e0[0x104];
    char lom_gap_2[68]; int w5e4;
    void f4b2df0();
    void ui_create_ingame_message_box(int p);
};

struct __attribute__((aligned(8))) G7Z1 {
    int w0; char lom_gap_0[4]; int  w4; char lom_gap_1[4]; int  w8; int  wc; int  w10; int  w14; int  w18; int  w1c; int  w20; int  w24; int  w28;
};

struct G7Fin0 {
    int f4b3290x();
};

struct G7Cp164 { int d[0x29]; };

struct G7Fil {
    char p[0xc];
    unsigned char flag;
};

struct __attribute__((aligned(8))) G7Pp {
    char p[0x15d8];
    char lom_gap_0[328]; unsigned char f15d8;
    char q[3];
    int f15dc;
};

struct __attribute__((aligned(8))) G7Sv {
    char p0[8];
    int f8;
    char lom_gap_0[4]; char pc[0x4b2c - 0xc];
    int f4b2c; char lom_gap_1[4]; int  f4b30;
    int a[16];
    int b[16];
    int f4bb4; int  f4bb8; int  f4bbc; int  f4bc0; int  f4bc4;
    char c8; char  c9;
    char pca[0x4c10 - 0x4bca];
    int f4c10;
};

struct __attribute__((aligned(8))) G7Pp2 {
    char p[0x15b0];
    char lom_gap_0[328]; int f15b0;
};

struct G7Db {
    char p[0x10];
    char lom_gap_0[16]; lom_iptr f10;
};

struct G7Wf {
    short tag, ch;
    int sr, avg;
    unsigned short align, bits;
};

struct G7Dsd {
    int size, flags, bytes, res;
    G7Wf *wf;
};

struct G7DsVt {
    void *s[3];
    int (__stdcall *create)(void *, G7Dsd *, void *, int);
};

struct G7Ds {
    G7DsVt *vt;
};

struct __attribute__((aligned(8))) G7Ent8 {
    int a;
    char lom_gap_0[4]; unsigned fl;
};

struct G7Dv2 {
    void *p0[4];
    int (__stdcall *getpos)(G7Ds2 *, unsigned *, unsigned *);
    void *p14[(0x2c - 0x14) / 4];
    int (__stdcall *lock)(G7Ds2 *, unsigned, unsigned, void **, unsigned *, void *, void *, unsigned);
    int (__stdcall *play)(G7Ds2 *, int, int, int);
    void *p34[(0x3c - 0x34) / 4];
    int (__stdcall *setvol)(G7Ds2 *, int);
    void *p40[(0x4c - 0x40) / 4];
    int (__stdcall *unlock)(G7Ds2 *, void *, unsigned, void *, unsigned);
};

struct G7Ds2 {
    G7Dv2 *vt;
};

struct G7E40 {
    char p[40];
};
