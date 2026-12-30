#pragma once
struct __attribute__((aligned(8))) G1DN9 {
    char p[0x136c];
    char lom_gap_0[448]; int f136c;
    char q[0x28];
    char lom_gap_1[8]; int f1398; char lom_gap_2[4]; int  f139c; int  f13a0;
    char r[4];
    int f13a8; int  f13ac;
    void f478c00(int) __asm__("__ZN5E1Snd15snd_play_478c00Ei");
    void sound_stop_owner_channels() __asm__("__ZN9G4CSndObj25sound_stop_owner_channelsEv");
};
