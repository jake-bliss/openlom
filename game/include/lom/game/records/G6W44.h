struct G6W44 : G5Win { char pad[0x2c]; };
struct G6Win : G5Win {
    int dialog_contains_child(unsigned id);
    int dialog_set_position(int x, int y);
    void dialog_set_focus_item(int i);
};
