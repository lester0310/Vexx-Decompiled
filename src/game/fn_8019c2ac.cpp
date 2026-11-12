// NONMATCHING: 276/284 instructions (+32 bytes)
// BLOCKER: codegen
// NOTES: fn_8019c2ac | 0/71 | 284 / 276 | Container reload/loop induction differs: retail re-reads `self+0x384` every i

extern "C" {
extern const float lbl_8027D654;
extern const float lbl_8027D658;

void SetPosition__6CActorFRC7vector3(void*, const void*);
void SetCollides__6CActorFi(void*, int);

struct CarryVector {
    float x;
    float y;
    float z;
};

struct CarryEntry {
    void* actor;
    void* owner;
    char pad[16];
};

int fn_8019C2AC(void* self, void* player) {
    char* p = static_cast<char*>(self);
    char* container = *reinterpret_cast<char**>(p + 0x384);
    int begin = *reinterpret_cast<int*>(container + 8);
    int end = *reinterpret_cast<int*>(container + 0xC);
    int count = ((end - begin) * -1431655765) >> 3;

    for (int i = 0; i < count; i++) {
        char* list = *reinterpret_cast<char**>(p + 0x384);
        char* base = *reinterpret_cast<char**>(list + 8);
        CarryEntry* entry = reinterpret_cast<CarryEntry*>(base + i * sizeof(CarryEntry));
        char* actor = static_cast<char*>(entry->actor);
        CarryVector pos = *reinterpret_cast<CarryVector*>(actor + 0x48);

        if (*reinterpret_cast<unsigned char*>(actor + 0x2E) == 0) {
            continue;
        }
        if (entry->owner != 0) {
            continue;
        }
        if (*reinterpret_cast<int*>(actor + 0x26C) != 0) {
            continue;
        }

        int slot = *reinterpret_cast<int*>(static_cast<char*>(player) + 0x5BC);
        *reinterpret_cast<float*>(p + 0x370 + slot * 4) = lbl_8027D654;
        pos.y = pos.y + lbl_8027D658;
        SetPosition__6CActorFRC7vector3(player, &pos);
        SetCollides__6CActorFi(player, 1);
        entry->owner = player;
        *reinterpret_cast<void**>(actor + 0x26C) = player;
        return 1;
    }

    return 0;
}
}
