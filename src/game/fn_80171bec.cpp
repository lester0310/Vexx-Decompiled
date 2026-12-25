// Vexx (GJXP51) - Span Area 1: fn_80171bec
// Address: 0x80171BEC - 0x80171CB0 (size 0xC4, 49 insns)
// Matching ISO C++98

struct Pad {
    char bytes[3];
};

struct Vector3 {
    float x;
    float y;
    float z;

    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

extern "C" {
extern const float lbl_8027A314;
extern const float lbl_8027A318;

void AddPhysics__6CActorFv(void* self);
void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void* self, int a);

void FlareKickSetup__13CPlayerObjectFR6CActor(char* self) {
    Vector3 vec;
    Pad p;
    (void)p;

    int mode = 0;
    int* sub = *reinterpret_cast<int**>(self + 0x144);
    if (sub != 0) {
        mode = *sub;
    }

    float f;
    switch (mode) {
    case 0x5b:
        f = *reinterpret_cast<float*>(self + 0x338);
        break;
    case 0xd3:
        f = lbl_8027A318;
        break;
    default:
        f = *reinterpret_cast<float*>(self + 0x338);
        break;
    }

    if (*reinterpret_cast<void**>(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* phys = *reinterpret_cast<char**>(self + 0x114);
    vec.Set(lbl_8027A314, f, lbl_8027A314);
    *reinterpret_cast<Vector3*>(phys + 0x1c) = vec;

    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 7);
    *reinterpret_cast<int*>(self + 0xb14) = 0;
}
}
