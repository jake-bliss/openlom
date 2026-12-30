#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
struct D1Snd : G4CSndObj {
    int sound_load_dynamic(int id);
    void sound_release_slot(int *dst, G4CSn **pp) __asm__("__ZN4G4CS18sound_release_slotEPiPP6G4CRel");
};
int D1Snd::sound_load_dynamic(int id)
{
    int i;
    if (this->f13b4 == 0)
        return -1;
    int *p;
    for (i = 0, p = (int *)((char *)this + (2024)); i < 5; i++, p += 7) {
        if (*p == id)
            return i;
    }
    G4CSn **sp = slotC;
    for (i = 0; i < 5; i++) {
        if (sp[i] == 0) {
            if (sound_load_wav_buffer(id, (int *)&slotC[i]) == 0)
                return -1;
            *(int *)((char *)this + i * 0x1c + (2024)) = (LOM_UNSHIFTED("src/eng/478a70_sound_load_dynamic.cpp:21: st: integer of unknown width: some slots here are pointers"), id);
            return i;
        }
    }
    unsigned st;
    for (i = 0; i < 5; i++) {
        sp[i]->st(&st);
        if ((st & 5) == 0) {
            G4CSn **q = &slotC[i];
            sound_subtract_buffer_bytes(*q);
            sound_release_slot((int *)((char *)this + i * 0x1c + (2020)), q);
            if (sound_load_wav_buffer(id, (int *)q) != 0) {
                *(int *)((char *)this + i * 0x1c + (2024)) = (LOM_UNSHIFTED("src/eng/478a70_sound_load_dynamic.cpp:33: st: integer of unknown width: some slots here are pointers"), id);
                return i;
            }
            return -1;
        }
    }
    return -1;
}
