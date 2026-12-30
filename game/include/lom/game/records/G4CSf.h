struct __attribute__((aligned(8))) G4CSf {
    unsigned char pad00[4972];
    char lom_gap_0[448]; int f136c;
    int f1370;
    unsigned char pad1374[64];
    char lom_gap_1[20]; int f13b4;
    void music_set_volume(int a);
    void sound_set_effects_volume(int v);
    void sound_set_speech_volume(int v);
    void sound_set_ambient_volume(int a);
};
