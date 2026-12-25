// Final actor update helpers and creation table lookup.
struct CreationVector {
    float x, y, z;
    CreationVector(float x, float y, float z) : x(x), y(y), z(z) {}
    CreationVector operator-(const CreationVector& v) const {
        return CreationVector(x - v.x, y - v.y, z - v.z);
    }
};
struct CreationTarget {
    char field0[20];
    int enabled;
    char field18[12];
    CreationVector position;
    int value;
    CreationVector getPosition() const { return position; }
};
struct CreationSpecialties {
    char field0[12];
    CreationTarget* target;
};
struct CreationActor {
    char field0[64];
    unsigned flags;
    int field44;
    CreationVector position;
    char field54[420];
    void* sounds;
    char field1FC[16];
    CreationSpecialties* specialties;
    const CreationVector& getPosition() const { return position; }
};
struct CreationInfo {
    const char* name;
    void* factory;
};

extern "C" {
int GetInformationAboutSoundToBePlayed__6CActorCFRUiR7vector3RC10CSoundInfo(const CreationActor* a, int& value, CreationVector& offset) {
    int found = 0;
    CreationTarget* target = a->specialties ? a->specialties->target : 0;
    if (target && target->enabled) {
        offset = target->getPosition() - a->getPosition();
        value = target->value;
        found = 1;
    }
    return found;
}

void Update__6CActorFf(CreationActor*, float);
void SetUpdateGridPlacement__6CActorFv(CreationActor*);
void __dt__7CSoundsFv(void*, int);
void fn_800D20B0(int, int);
void UpdateDuringPerformance__6CActorFf(CreationActor* a, float dt) { Update__6CActorFf(a, dt); }
void SetNeverUpdates__6CActorFi(CreationActor* a, int never) {
    if (never) a->flags |= 0x4000;
    else a->flags &= ~0x4000;
    SetUpdateGridPlacement__6CActorFv(a);
}
void fn_800D6F80(CreationActor* a) {
    if (a->sounds) __dt__7CSoundsFv(a->sounds, 3);
    a->sounds = 0;
}
void fn_800D6FC4() { fn_800D20B0(1, 65535); }

int x_stricmp__FPCcT0(const char*, const char*);
const CreationInfo* FindCreationInfo__13ActorCreationFPCcPCQ213ActorCreation13CCreationInfoi(
    const char* name, const CreationInfo* entries, int count) {
    const CreationInfo* result = 0;
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        int cmp = x_stricmp__FPCcT0(name, entries[mid].name);
        if (cmp < 0) high = mid - 1;
        else if (cmp > 0) low = mid + 1;
        else {
            result = &entries[mid];
            low = high + 1;
        }
    }
    return result;
}
}
