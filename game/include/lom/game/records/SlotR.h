struct SlotR {
    int x00[5];
    int x14;
    int x18;
    int x1c;
    int key;
    unsigned char pad24[40];
    void unit_slot_release();
    void unit_slot_init(int a, int b);
};
