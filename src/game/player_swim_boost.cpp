struct Vec3 {
    float x, y, z;
};

struct Actors {
    char* at(unsigned int offset) { return *(char**)((char*)begin + offset); }
    unsigned int size() { return end - begin; }
    int capacity;
    char** begin;
    char** end;
};

extern "C" {
extern const float lbl_802A7AF8;
extern const float lbl_8027A5DC;
extern const float lbl_8027A5E0;
extern const float lbl_8027A5E4;
float x_sqrt__Ff(float);
float PoleTopExtent__13CPlayerObjectFP6CActor(void*, void*);
float PoleBottomExtent__13CPlayerObjectFP6CActor(void*, void*);
void GrabPole__13CPlayerObjectFP6CActor(void*, void*);

static inline int ReadMode(int* mode, int missing) {
    int value = 0;
    if (!missing) value = *mode;
    return value;
}

void CheckForPoleActorCollisions__13CPlayerObjectFv(char* self) {
    int* mode = *(int**)(self + 324);
    int missing = mode == 0;
    if (ReadMode(mode, missing) == 27 || ReadMode(mode, missing) == 73)
        return;

    float radius;
    if (!*(int*)(self + 2124)) radius = lbl_802A7AF8;
    else radius = lbl_8027A5DC;
    Actors* actors = (Actors*)(self + 2688);
    unsigned int i = 0;
    if (i < (unsigned int)(actors->end - actors->begin)) {
        unsigned int offset = 0;
        Vec3 delta;
        const Vec3* pos = (const Vec3*)(self + 72);
        float zero = lbl_8027A5E0;
        float height = lbl_8027A5E4;
        do {
            char* actor = ((Actors*)(self + 2688))->at(offset);
            Vec3* d = &delta;
            int x = *(int*)(self + 72);
            int y = *(int*)&pos->y;
            int z = *(int*)&pos->z;
            *(int*)&delta.x = x;
            *(int*)&d->y = y;
            *(int*)&d->z = z;
            const Vec3* other = (const Vec3*)(actor + 72);
            delta.x -= other->x;
            d->y -= other->y;
            d->z -= other->z;
            delta.y = zero;
            float len = x_sqrt__Ff(delta.x * delta.x + d->y * d->y + d->z * d->z);
            if (len < radius && pos->y <= PoleTopExtent__13CPlayerObjectFP6CActor(self, actor) + height &&
                pos->y >= PoleBottomExtent__13CPlayerObjectFP6CActor(self, actor) && *(unsigned char*)(actor + 46) &&
                !*(void**)(self + 3376)) {
                int* state = *(int**)(self + 324);
                if (ReadMode(state, state == 0) != 54)
                    GrabPole__13CPlayerObjectFP6CActor(self, actor);
            }
            offset = ++i * 4;
        } while (i < ((Actors*)(self + 2688))->size());
    }
}
}
