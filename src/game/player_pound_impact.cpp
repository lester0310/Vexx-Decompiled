extern "C" {
extern const float lbl_8027BF14; // 0.0f

void ActivateTimeWarp__6CLevelFfff(void* level, float a, float b, float c);
void AddFloatingPhysics__6CActor(void* self);

static inline char* EnsureFloatingPhysics(char* self) {
    if (*(void**)(self + 0x118) == 0)
        AddFloatingPhysics__6CActor(self);
    return *(char**)(self + 0x118);
}

void LoseCurrentPowerup__13CPlayerObjectFv(char* self) {
    switch (*(int*)(self + 0x8AC)) {
    case 1:
        ActivateTimeWarp__6CLevelFfff(*(void**)(self + 0x58), 0.0f, 0.0f, 0.0f);
        break;
    case 2:
        *(float*)(EnsureFloatingPhysics(self) + 0x18) = *(float*)(self + 0x8B0);
        *(float*)(EnsureFloatingPhysics(self) + 0x04) = *(float*)(self + 0x8B4);
        break;
    case 3:
        break;
    }

    *(int*)(self + 0x8AC) = 0;
    *(unsigned int*)(self + 0x44) &= ~0x01000000U;
}
}
