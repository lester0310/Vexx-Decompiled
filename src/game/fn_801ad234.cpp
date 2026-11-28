// Vexx (GJXP51) - Span Area 1: fn_801ad234
// Address: 0x801AD234 - 0x801AD570 (size 0x33C)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern vector3 m_ZeroVector__6CActor;
void* fn_80116DA4(void*);
float fn_801AD12C(void*, vector3*);
float x_sqrt__Ff(float);
void AddPhysics__6CActorFv(void*);

void fn_801AD234(void* self) {

    vector3 v1 = *(vector3*)((char*)self + 72);
    void* target = fn_80116DA4(self);

    vector3 delta;
    delta.x = v1.x - *(float*)((char*)target + 1356);
    delta.y = v1.y - *(float*)((char*)target + 1360);
    delta.z = v1.z - *(float*)((char*)target + 1364);

    void* sub = *(void**)((char*)self + 276);
    vector3 v2;
    if (sub != 0) {
        v2 = *(vector3*)((char*)sub + 28);
    } else {
        v2 = m_ZeroVector__6CActor;
    }

    float f31 = fn_801AD12C(self, &v2);

    float sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    float dist = x_sqrt__Ff(sq);

    float f30 = 0.0f;
    float thresh1 = *(float*)((char*)self + 720);
    if (f31 > thresh1) {
        f30 = (f31 - thresh1) / (1.0f - thresh1) * 50.0f;
    } else {
        float thresh2 = *(float*)((char*)self + 724);
        if (f31 < thresh2) {
            f30 = (1.0f - (f31 / thresh2)) * -50.0f;
        }
    }

    vector3 v3 = v1;
    float v3_sq = v3.x * v3.x + v3.y * v3.y + v3.z * v3.z;
    float v3_len = x_sqrt__Ff(v3_sq);

    float mult = 0.0f;
    if (v3_len > 0.0f) {
        mult = f30 / v3_len;
    }

    v3.x *= mult;
    v3.y *= mult;
    v3.z *= mult;

    if (f31 < *(float*)((char*)self + 724) && dist < 8.0f) {
        float f30_scale = 1.0f;
        if (dist < 5.0f) {
            vector3 v4 = v1;
            float v4_sq = v4.x * v4.x + v4.y * v4.y + v4.z * v4.z;
            float v4_len = x_sqrt__Ff(v4_sq);
            float m2 = 0.0f;
            if (v4_len > 0.0f) {
                m2 = 3.0f / v4_len;
            }
            v3.x = v4.x * m2;
            v3.y = v4.y * m2;
            v3.z = v4.z * m2;
        } else {
            f30_scale = (dist - 5.0f) / 3.0f;
        }
        v3.x *= f30_scale;
        v3.y *= f30_scale;
        v3.z *= f30_scale;
    }

    if (*(void**)((char*)self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    void* sub2 = *(void**)((char*)self + 276);
    *(vector3*)((char*)sub2 + 28) = v3;
}
}
