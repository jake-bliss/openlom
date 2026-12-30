#pragma once

struct G11Ar_2 {
    unsigned char pad0[40];
    int f28;
    char q[32];
    int n;
    char r[116];
    unsigned char slots[1140];
    int f506010(int mode);
};

struct __attribute__((aligned(8))) G11Av {
    unsigned char pad0[40];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char q[32];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; char r[116];
    char lom_gap_4[108]; unsigned char slots[1140];
    int f5063b0(int mode);
char lom_gap_5[660]; };

struct G11Sb2 {
    int on;
    int pad;
    unsigned char pad8[24];
    int path_job_has_request();
    int path_job_has_result();
};

struct __attribute__((aligned(8))) G11Sc {
    unsigned char pad0[40];
    char lom_gap_0[40]; int w28;
    char lom_gap_1[4]; unsigned char pad2c[32];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; unsigned char pad50[116];
    char lom_gap_4[108]; unsigned char arr[608];
    int f522870();
char lom_gap_5[352]; };
