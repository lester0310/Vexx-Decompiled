
struct VecEntry {
    int id;
    float timer;
};

struct Vec8 {
    void* allocator;
    VecEntry* begin;
    VecEntry* end;

    inline unsigned int Size() const {
        return (unsigned int)(end - begin);
    }
    inline VecEntry& operator[](int i) {
        return *(i + begin);
    }
};

extern "C" {
extern float lbl_802A7A18;
void fn_802519C4(Vec8* vec, VecEntry* it);
int AttemptToHandleButtonPress__13CPlayerObjectFi(void* self, int id);

void UpdatePendingButtonPresses__13CPlayerObjectFf(char* self, float dt) {
    unsigned int i = 0;
    while (i < ((Vec8*)(self + 0xA4C))->Size()) {
        Vec8* vec = (Vec8*)(self + 0xA4C);
        (*vec)[i].timer += dt;
        if ((*vec)[i].timer >= lbl_802A7A18) {
            fn_802519C4(vec, &(*vec)[i]);
        } else {
            i++;
        }
    }

    Vec8* vec2 = (Vec8*)(self + 0xA4C);
    if (vec2->Size() != 0) {
        if (AttemptToHandleButtonPress__13CPlayerObjectFi(self, vec2->begin[0].id) != 0) {
            fn_802519C4(vec2, vec2->begin);
        }
    }
}

}