#pragma once

struct Pix2 {
    unsigned char pad000[1668];
    void *surf[1];
    char pp[636];
    int s904;
    unsigned char s908;
    unsigned char pad909[3];
    int s90c;
    unsigned char s910;
    unsigned char pad911[3];
    int s914;
    unsigned char s918;
    char field919;
    unsigned short m91a;
    unsigned short m91c;
    unsigned short m91e;
    int rgb_to_pixel16(int, int, int);
};

struct RecB : G12Bt {
    int f52bb10(int, int);
};

struct Reg50 {
};

struct Res {
    unsigned char base000[432];
    int field1b0;
    int field1b4;
    int field1b8;
    unsigned char pad1bc[143060];
    GameScript *field23090;
    unsigned char pad23094[8836];
    void *head;
    unsigned char ui[16];
    unsigned char pad2532c[628];
    void *tab;
    unsigned char pad255a4[160];
    void f481800();
    int f4f07c0(void *);
    int f503040(int);
    void f503220(int);
    void f5057a0(GameScript *, int, int *);
};

struct Self64 {
    unsigned char base000[76];
    unsigned f50c430();
};

struct Self65 {
    unsigned char base000[76];
    unsigned f50c500();
};

struct Self66 {
    unsigned char base000[76];
    unsigned char pad04c[16];
    int f5c;
    void f50c830();
};

struct Self67 {
    unsigned char base000[76];
    unsigned char pad04c[2];
    short f4e;
    int f50;
    unsigned char pad054[4];
    int f58;
    unsigned char pad05c[4];
    int f50d930(void *);
};

struct Self68 {
    unsigned char base000[76];
    __int64 f50fe80();
};

struct Sigs {
    ~Sigs(); virtual void scalar_dtor_slot(unsigned);
    virtual void v1();   
    virtual int v2(char *);   
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();   
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int v11(int, int, int);   
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int v15();   
    virtual int v16();   
    virtual int v17();   
    virtual int v18();   
    virtual int v19();   
    virtual int v20(int, int);   
    virtual int v21(void *);   
    int field004;
    int field008;
    int ic;
    void *field010;
    void *field014;
    int field018;
    int i1c;
    int field020;
    void *field024;
    unsigned char pad028[48];
    int f58;
    unsigned char pad05c[24];
    int f74;
    unsigned char pad078[796];
    int field394;
    int f4eb280();
    void f4eb500(int, void *);
};

struct Slider {
    int field000;
    int field004;
    int field008;
    int xc;
    int field010;
    int dim[6];
    void *a2c;
    void *field030;
    void *sp[6];
    Dood2 *b4c[6];
    int field064;
    int field068;
    int i6c;
    __attribute__((packed)) double sc;
    int base[6];
    int qy[6];
    int ia8;
    int iac;
    int field0b0[7];
    int tot;
    int id0;
    unsigned flags;
    unsigned char rec[96];
    int out[6];
    int fx;
    int fy;
    void f4eb680(int, int);
    void ui_slider_bar_set_segment_widths(int *);
    void ui_slider_bar_compute_edges();
    int ui_slider_bar_mouse(int, int, int);
};

struct Slots {
    unsigned char pad000[19244];
    SNet *field4b2c;
    int field4b30;
    int field4b34[16];
    int field4b74[16];
    unsigned char pad4bb4[92];
    int w4c10;
    void f4b4570();
    void net_assign_leader(int, int);
    void f4b6fc0(int);
    void net_resync_player_setup();
    int f4b8020(int *, int);
    int net_get_computer_guid(int, int *);
    void net_post_set_controller_packet(int, int);
};

struct Sn512 {
    int display_lock_render_buffer();
    void display_unlock_render_buffer(int);
};

struct Snd {
    unsigned char pad000[5044];
    void *i13b4;
    int sound_manager_init_directsound();
};
