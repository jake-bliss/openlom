struct MapB9 : Map {
    int map_loc_occupied_by_army(int loc);
    int near_free(int from, unsigned mask);
};
