extern "C" {
void Fall__13CPlayerObjectFi(void*, int);
float GetVelocityOverrideRemaining__13CPlayerObjectCFv(void*);

static inline float GetModeTime(char* self) {
    char* mode = *(char**)(self + 0x144);
    if (mode != 0)
        return *(float*)(mode + 0x10);
    return 0.0f;
}

void WallKnockbackAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(int*)(self + 0x84C) == 0) {
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    if (GetVelocityOverrideRemaining__13CPlayerObjectCFv(self) <= 0.0f || GetModeTime(self) > *(float*)(self + 0x44C)) {
        typedef void (*Fn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((Fn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
    }
}

// Retail owns the 12-byte constant block at 0x8027CDA4 as {0.0f, 0.0f, 1.0f}.
// The literal pool above supplies the first float; this tail fills the rest of
// the symbol so the split .rodata range is complete.  Keep it declared after
// WallKnockbackAdvance__13CPlayerObjectFR6CActorf so the pool lands at offset 0.
extern const float modeTail[2] = { 0.0f, 1.0f };
}
