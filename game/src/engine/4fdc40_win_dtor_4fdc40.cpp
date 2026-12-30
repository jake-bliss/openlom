#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
extern "C" void __stdcall e3_free(void *, const char *, int, int) __asm__("_lom_storm_SMemFree");
extern int surface_memory_bytes, g_583650;
struct E3A427de0 { char b[4]; ~E3A427de0() __asm__("__ZN9G1CArtTabD1Ev"); };
struct E3A43c160 { char b[4]; ~E3A43c160() __asm__("__lom_thisret___Z17file_thunk_43c160Pv"); };
struct E3A43d1d0 { char b[4]; ~E3A43d1d0() __asm__("__lom_thisret___Z17bldg_thunk_43d1d0Pv"); };
struct __attribute__((aligned(8))) E3A4717b0 { char b[4]; ~E3A4717b0() __asm__("__ZN10J1Dt4717b0D1Ev"); };
struct __attribute__((aligned(8))) E3A478320 { char b[4]; ~E3A478320() __asm__("__ZN7G4CSndDD1Ev"); };
struct E3A47fa40 { char b[4]; ~E3A47fa40() __asm__("__ZN9J1D47fa40D1Ev"); };
struct E3A49a210 { char b[4]; ~E3A49a210() __asm__("__lom_thisret___Z15ui_thunk_49a210Pv"); };
struct E3A4a2ba0 { char b[4]; ~E3A4a2ba0() __asm__("__lom_thisret___ZN4G7Sl7f4a2ba0Ev"); };
struct E3A4af520 { char b[4]; ~E3A4af520() __asm__("__lom_thisret___ZN5G7Fr87f4af520Ev"); };
struct E3A4b4560 { char b[4]; ~E3A4b4560() __asm__("__lom_thisret___ZN4G7Ow7f4b4560Ev"); };
struct __attribute__((aligned(8))) E3A4b9d50 { char b[4]; ~E3A4b9d50() __asm__("__lom_thisret___ZN5G8Arr7f4b9d50Ev"); };
struct __attribute__((aligned(8))) E3A4c39a0 { char b[4]; ~E3A4c39a0() __asm__("__lom_thisret___ZN4G8Pa7f4c39a0Ev"); };
struct E3A4c4b00 { char b[4]; ~E3A4c4b00() __asm__("__lom_thisret___ZN4G8Bm7f4c4b00Ev"); };
struct __attribute__((aligned(8))) E3A4c97c0 { char b[4]; ~E3A4c97c0() __asm__("__lom_thisret___ZN5G9Dlg7f4c97c0Ev"); };
struct E3A50d190 { char b[4]; ~E3A50d190() __asm__("__lom_thisret___Z24static_init_thunk_50d190Pv"); };
struct __attribute__((aligned(8))) E3A51bc30 { char b[4]; ~E3A51bc30() __asm__("__lom_thisret___Z7op_noopP10GameScript"); };
struct E3A5240a0 { char b[4]; ~E3A5240a0() __asm__("__lom_thisret___Z24static_init_thunk_5240a0Pv"); };
struct __attribute__((aligned(8))) E3A530ef0 { char b[4]; ~E3A530ef0() __asm__("__lom_thisret___ZN5E4Th216smk_thunk_530ef0Ev"); };
struct E3AR { char b[4]; ~E3AR(); };
struct __attribute__((aligned(8))) E3Cl { char b[0x20]; void surface_free() __asm__("__ZN4G6Pl12surface_freeEv"); ~E3Cl() { surface_memory_bytes = surface_memory_bytes - 0x20; surface_free(); }
#ifdef __LP64__
                    
#endif
char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E3Pl { char b[8]; ~E3Pl() __asm__("__lom_thisret___Z17file_thunk_491af0Pv"); char lom_gap_0[8]; };
struct E3Ar { int n, c1, c2, c3; char *p; char rest[0x10];
  ~E3Ar() { if (p != 0) e3_free(p, eng_dbg_file, 0x3f6, 0); p = 0; n = 0; c1 = 0; c2 = 0; c3 = 0; } };
struct E3Em { int x; ~E3Em() { g_583650 = g_583650 - 0x10; } };
struct E3El { char b[0x400]; ~E3El() __asm__("__lom_thisret___ZN5G10Tm12thunk_4fdc30Ev"); };
struct E3Ob { char b[4]; ~E3Ob() __asm__("__lom_thisret___ZN4D4Sx18sx_free_all_4d2c80Ev"); static void operator delete(void *p) { f53385e(p, eng_dbg_file, 0x3eb, 0); } };
struct E3Dl { ~E3Dl() { f1ac = f1ac - 0x202cc; f519980(); } virtual void scalar_dtor_slot(unsigned lom_fl) { this->~E3Dl(); if (lom_fl & 1) lom_free_this(this); }
  char p04[0x1ac - 4]; int f1ac; char pb0[0x284 - 0x1b0]; char lom_gap_0[8]; E3Cl inner; void f519980() __asm__("__ZN5G11Fg25map_view_free_vertex_gridEv"); };
struct E3Wd {
  ~E3Wd();
  char p110[0x110];
  char lom_gap_0[48]; char *m110;
  char p1c0[0xac];
  char lom_gap_1[140]; E3A4a2ba0 m1c0;
  char p1dc[0x18];
  char lom_gap_2[12]; E3A49a210 m1dc;
  char p278[0x98];
  char lom_gap_3[12]; E3A4c97c0 m278;
  char p920[0x6a4];
  char lom_gap_4[36]; E3A478320 m920;
  char p1cd8[0x13b4];
  char lom_gap_5[468]; E3A530ef0 m1cd8;
  char p1f0c[0x230];
  char lom_gap_6[24]; E3A51bc30 m1f0c;
  char p2be8[0xcd8];
  E3Dl m2be8;
  char p22f08[0x2007c];
  char lom_gap_7[28]; E3Ar m22f08;
  E3Ar m22f2c;
  E3Ar m22f50;
  E3Ar m22f74;
  E3Ar m22f98;
  E3Ar m22fbc;
  E3Em m22fe0;
  char p23068[0x84];
  E3Pl m23068;
  E3Cl m23070;
  E3Ob *m23090;
  char p232a8[0x214];
  char lom_gap_8[528]; E3El m232a8[8];
  char p2531c[0x74];
  char lom_gap_9[16]; E3A4717b0 m2531c;
  char p255a4[0x284];
  char lom_gap_10[300]; E3A51bc30 m255a4;
  char p25644[0x9c];
  char lom_gap_11[12]; E3A47fa40 m25644;
  char p487dc[0x23194];
  char lom_gap_12[25384]; E3A4c4b00 m487dc;
  char p487f8[0x18];
  char lom_gap_13[20]; E3A4c39a0 m487f8;
  char p48804[0x8];
  char lom_gap_14[8]; E3A5240a0 m48804;
  char p48810[0x8];
  char lom_gap_15[4]; E3A4af520 m48810;
  char p4881c[0x8];
  char lom_gap_16[4]; E3A50d190 m4881c;
  char p48828[0x8];
  char lom_gap_17[4]; E3A43c160 m48828;
  char p48834[0x8];
  char lom_gap_18[4]; E3A43d1d0 m48834;
  char p48840[0x8];
  char lom_gap_19[4]; E3A4af520 m48840;
  char p4884c[0x8];
  char lom_gap_20[4]; E3A4af520 m4884c;
  char p48858[0x8];
  char lom_gap_21[4]; E3A427de0 m48858;
  char p48864[0x8];
  E3A4b9d50 m48864;
  char p48870[0x8];
  E3A4b4560 m48870;
  char p4d5b8[0x4d44];
  char lom_gap_22[16]; E3A51bc30 m4d5b8;
};
E3Wd::~E3Wd()
{
    if (m23090 != 0)
        lom_delete(m23090);
    if (m110 != 0)
        f53385e(m110, eng_dbg_file, 0x3f6, 0);
}
