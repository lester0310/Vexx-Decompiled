extern "C" {
extern const float lbl_80277068;

struct Element {
    char pad[4];
    float* ptr;
    char pad2[0x20];
};

struct Container {
    char pad[4];
    Element* begin;
    Element* end;
};

struct ReverseIterator {
    Element* current;
    ReverseIterator(Element* p) : current(p) {}
    Element* next() {
        Element* p = current - 1;
        return p;
    }
    bool not_equal(Element* b) const {
        return current != b;
    }
};

Element* FindLastObstacleCheck__20CRecentPlayerAttacksCFv(Container* c) {
    Element* found = 0;
    ReverseIterator it(c->end);
    while (found == 0 && it.not_equal(c->begin)) {
        Element* p = it.next();
        if (p->ptr[2] != lbl_80277068) {
            found = p;
        }
        it.current = p;
    }
    return found;
}
}
