// MATCHING: 50/50 instructions (200 B). The length is computed through
// `pv = &v.x`: taking the address of the local vector makes the compiler
// reload all three components from the stack after `v.y = c`, matching
// retail's `lfs 8(r1)` / `lfs 4(r9)` / `lfs 8(r9)` sequence and the
// y*y-first multiply order. The volatile 8-byte pad only reserves the
// extra stack slot (retail frame 48 vs 40); it is never accessed.

struct Vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
float x_sqrt__Ff(float);
void fn_80197400(void* self, int arg);
void AddPhysics__6CActorFv(void* self);
extern float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD2C;
extern const float lbl_8027CD30;

void fn_80194424(char* self);
}

void fn_80194424(char* self) {
    Vector3* src;
    if (*(void**)(self + 0x114) != 0) {
        src = (Vector3*)(*(char**)(self + 0x114) + 0x1C);
    } else {
        src = (Vector3*)m_ZeroVector__6CActor;
    }

    Vector3 v = *src;
    volatile float pad[2];
    (void)pad;

    float c = lbl_8027CD2C;
    v.y = c;

    float* pv = &v.x;
    float len = x_sqrt__Ff(pv[0] * pv[0] + pv[1] * pv[1] + pv[2] * pv[2]);
    *(float*)(self + 0xD84) = len;

    if (*(void**)(self + 0x114) == 0) {
        AddPhysics__6CActorFv(self);
    }

    char* phys = *(char**)(self + 0x114);
    *(float*)(phys + 0x20) = c;
    fn_80197400(self, 4);
    *(float*)(self + 0xD88) = lbl_8027CD30;
}
