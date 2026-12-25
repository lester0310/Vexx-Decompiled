// Vexx (GJXP51)
extern "C" {
struct Item {
    char pad[8];
    int id;
    char pad2[0x1c];
};

struct Container {
    char pad[4];
    Item* begin;
    Item* end;
};

Item* Find__20CRecentPlayerAttacksCFi(Container* c, int id) {
    Item* found = 0;
    for (Item* it = c->begin; ; it++) {
        if (found != 0) break;
        if (it == c->end) break;
        if (it->id == id) found = it;
    }
    return found;
}
}
