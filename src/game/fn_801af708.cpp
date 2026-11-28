// Vexx (GJXP51) - Span Area 1: fn_801af708
// Address: 0x801AF708 - 0x801AFAB4 (size 0x3AC)

struct vector3 {
    float x, y, z;
};

extern "C" {
void* Player__6CLevelCFi(void*, int);
extern vector3 m_ZeroVector__6CActor;
float fn_800EB5F4(void*, const vector3*);
void SetActive__6CActorFi(void*, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void fn_801D3550(void*, const vector3*);
int fn_800BA00C(vector3*, const vector3*, float, float);
void fn_800BA160(vector3*, const vector3*, float, float);
void AddPhysics__6CActorFv(void*);
void fn_801D3518(void*, void*);
void UseGroundInfo__6CActorFi(void*, int);
void SetGravityEffect__6CActorf(void*, float);

void fn_801AF708(void* self) {
    int r24 = 1;
    vector3 pos8;

    if (*(int*)((char*)self + 1408) != 0) {
        void* player = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
        void* pPhys = *(void**)((char*)player + 276);
        vector3 vel = pPhys ? *(vector3*)((char*)pPhys + 28) : m_ZeroVector__6CActor;

        vel.x *= 0.75f;
        vel.y = 0.0f;
        vel.z *= 0.75f;

        vector3 p40 = *(vector3*)((char*)player + 72);
        p40.x += vel.x;
        p40.y = *(float*)((char*)self + 76) + vel.y;
        p40.z += vel.z;

        void* a1412 = *(void**)((char*)self + 1412);
        float h1 = fn_800EB5F4(a1412, &p40);
        if (h1 < -1.0f) {
            pos8 = p40;
            r24 = 0;
        } else {
            float h2 = fn_800EB5F4(a1412, (const vector3*)((char*)player + 72));
            if (h2 < -1.0f) {
                r24 = 0;
                pos8 = *(vector3*)((char*)player + 72);
            }
        }
    }

    if (r24 != 0) {
        void* a1412_2 = *(void**)((char*)self + 1412);
        pos8 = *(vector3*)((char*)a1412_2 + 72);
        pos8.x += *(float*)((char*)self + 72);
        pos8.y += *(float*)((char*)self + 76);
        pos8.z += *(float*)((char*)self + 80);

        pos8.x *= 0.5f;
        pos8.y *= 0.5f;
        pos8.z *= 0.5f;
    }

    void* a1412_3 = *(void**)((char*)self + 1412);
    *(float*)(&pos8.y) = *(float*)((char*)a1412_3 + 76);
    SetActive__6CActorFi(*(void**)((char*)self + 1420), 1);

    vector3 pos24 = pos8;
    pos24.y += 0.75f;
    SetPosition__6CActorFRC7vector3(*(void**)((char*)self + 1420), &pos24);

    fn_801D3550((char*)self + 1368, &pos8);

    vector3 diff;
    diff.x = pos8.x - *(float*)((char*)self + 72);
    diff.y = pos8.y - *(float*)((char*)self + 76);
    diff.z = pos8.z - *(float*)((char*)self + 80);

    void* phys31 = *(void**)((char*)self + 276);
    float val12 = phys31 ? *(float*)((char*)phys31 + 12) : 0.0f;
    float f31 = -val12 * *(float*)((char*)*(void**)((char*)self + 88) + 56);

    vector3 v56;
    int r30 = fn_800BA00C(&v56, &diff, 0.5f, f31);
    fn_800BA160(&v56, &diff, 1.0f, f31);

    if (r30 == 0) {
        // preserve
    }

    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }

    void* phys = *(void**)((char*)self + 276);
    *(vector3*)((char*)phys + 28) = v56;

    void* pl = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
    fn_801D3518((char*)self + 1368, pl);
    fn_801D3518((char*)self + 1340, 0);

    UseGroundInfo__6CActorFi(self, 1);
    *(float*)((char*)self + 1168) = 0.0f;
    *(float*)((char*)self + 1172) = 0.0f;
    *(float*)((char*)self + 1176) = 0.0f;

    SetGravityEffect__6CActorf(self, 2.6f);
}
}
