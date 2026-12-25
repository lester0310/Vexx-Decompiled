// Vexx (GJXP51) - Span Area 1: fn_8018f064
// Address: 0x8018F064 - 0x8018F14C (size 0xE8)

extern "C" {
extern const float lbl_8027C4C4;
extern const float lbl_8027C4C8;

struct CVector {
    float x, y, z;
};

int fn_80251BB4(void*, int);
CVector BackwardInWorld__6CActorCFv(const void*);
void AddPhysics__6CActorFv(void*);

int CheckForDropFromWall__13CPlayerObjectFv(char* self) {
    if (fn_80251BB4(self + 0x530, 1)) {
        float f = *(float*)(self + 0x328);
        *(float*)(self + 0x3800) = f;
        *(float*)(self + 0x284) = lbl_8027C4C4;

        CVector scaled;
        CVector* out = &scaled;
        CVector back = BackwardInWorld__6CActorCFv(self);
        float scale = lbl_8027C4C8;
        float sx = back.x * scale;
        float sy = back.y * scale;
        float sz = back.z * scale;
        scaled.x = sx;
        scaled.y = sy;
        scaled.z = sz;

        if (*(int*)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);

        char* phys = *(char**)(self + 0x114);
        *(CVector*)(phys + 0x1C) = *out;

        char* vtable = *(char**)(self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        void (*callback)(void*, int) = *(void (**)(void*, int))(vtable + 0x264);
        callback(self + offset, 30);
        return 1;
    }
    return 0;
}
}
