#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
extern int g_586f44[];
struct D1SnI {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall rel();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall pos(int *o);
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall st(unsigned *o);
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall play(int a, int b, int c);
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall freq(int a);
    virtual int __stdcall pan(int a);
    virtual int __stdcall v17();
    virtual int __stdcall stop();
};
enum {
    SPELL_TABLE_CELL_OF_SOUND_0 = -1259,
    ZONE_RECORD_WORDS = 52,
    ZONE_TABLE_WORDS = 520,
    SPELL_TABLE_CELLS = 480
};
void G4CSndObj::sound_play_ambient_effect_random_pan(int i, int x)
{
    if (this->f13b4 != 0 && g_rec_5a8078[local_player_record_index].state == 2 && this->f1374 > -0x9c4) {
        D1SnI *ref = (D1SnI *)f780;
        if (ref != 0) {
            unsigned st;
            int p;
            ref->st(&st);
            int word = ZONE_RECORD_WORDS * i + x + 1;
            int cell = SPELL_TABLE_CELL_OF_SOUND_0 + ZONE_RECORD_WORDS * i + x;
            int muted = word >= 0 && word < ZONE_TABLE_WORDS ? blk[word / ZONE_RECORD_WORDS].a[word % ZONE_RECORD_WORDS] == -1 : cell >= 0 && cell < SPELL_TABLE_CELLS && g_586f44[cell] == -1;
            if ((st & 5) != 0 && !muted) {
                D1SnI **pp = (D1SnI **)&f784;
                if (*pp != 0) {
                    (*pp)->stop();
                    sound_subtract_buffer_bytes((G4CSn *)*pp);
                    (*pp)->rel();
                    *pp = 0;
                }
                if (sound_load_wav_buffer(x, (int *)pp) != 0) {
                    int a = f53a110() * 400 / 0x8000 - 200;
                    int b = f53a110() * 16000 / 0x8000 - 8000;
                    PF(this, int, 5440) = f53a110() * 7 / 0x8000 - 3;
                    ((D1SnI *)f780)->pos(&p);
                    (*pp)->freq(a + p);
                    (*pp)->pan(b);
                    (*pp)->play(0, 0, 0);
                }
            }
        }
    }
}
