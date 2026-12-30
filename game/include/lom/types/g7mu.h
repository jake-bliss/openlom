#pragma once

struct __attribute__((aligned(8))) G7Mu : G7Pq {
    char p0[0xfb0];
    char lom_gap_0[412]; int fb0;
    char p1[0x13b4 - 0xfb4];
    char lom_gap_1[56]; void *f13b4;
    void snd_play_faith_music(int pl);
};
