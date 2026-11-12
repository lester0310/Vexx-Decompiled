// NONMATCHING: 196/200 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_80194424 | 49/50 body identical | 196/200 | BLOCKED

extern "C" {
float x_sqrt__Ff(float);
void fn_80197400(void* self, int arg);
void AddPhysics__6CActorFv(void* self);
extern float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD2C;
extern const float lbl_8027CD30;
}

struct Vector3 {
    float x;
    float y;
    float z;
};

void fn_80194424(char* self) {
    Vector3* src;
    if (*(void**)(self + 0x114) != 0) {
        src = (Vector3*)(*(char**)(self + 0x114) + 0x1C);
    } else {
        src = (Vector3*)m_ZeroVector__6CActor;
    }

    Vector3 v = *src;

    float c = lbl_8027CD2C;
    v.y = c;

    float len = x_sqrt__Ff(v.x * v.x + v.y * v.y + v.z * v.z);
    *(float*)(self + 0xD84) = len;

    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* phys = *(char**)(self + 0x114);
    *(float*)(phys + 0x20) = c;
    fn_80197400(self, 4);
    *(float*)(self + 0xD88) = lbl_8027CD30;
}
