// Vexx (GJXP51) - Span Area 1: fn_801ad754
// Address: 0x801AD754 - 0x801ADAC0 (size 0x36C)

struct vector3 {
    float x, y, z;
};

extern "C" {
void* fn_80116DA4(void*);
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);

void fn_801AD754(void* self) {
    volatile float pad[6];
    (void)pad;
    if (*(int*)((char*)self + 752) == 0) {
        return;
    }

    vector3 v1 = *(vector3*)((char*)self + 72);
    void* target = fn_80116DA4(self);

    vector3 target_pos = *(vector3*)((char*)target + 1356);

    vector3 diff;
    diff.x = v1.x - target_pos.x;
    diff.y = v1.y - target_pos.y;
    diff.z = v1.z - target_pos.z;

    float sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    float len = x_sqrt__Ff(sq);

    float sq2 = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
    if (sq2 >= 1e-07f) {
        float inv = x_1oversqrt__Ff(sq2);
        diff.x *= inv;
        diff.y *= inv;
        diff.z *= inv;
    } else {
        float fy = diff.y * 1e+06f;
        float fx = diff.x * 1e+06f;
        float fz = diff.z * 1e+06f;
        float sq3 = fy * fy + fx * fx + fz * fz;
        if (sq3 >= 1e-07f) {
            float inv2 = x_1oversqrt__Ff(sq3);
            diff.z = fz * inv2;
            diff.x = fx * inv2;
            diff.y = fy * inv2;
        }
    }

    vector3 v_up;
    v_up.x = 0.0f;
    v_up.y = 0.0f;
    v_up.z = -1.0f;
    if (*(int*)((char*)self + 752) != 1) {
        v_up.z = 1.0f;
    }

    float dot = diff.x * v_up.x + diff.y * v_up.y + diff.z * v_up.z;
    if (dot == 0.0f) {
        return;
    }

    vector3 p_inter = target_pos;
    p_inter.x -= diff.x;
    p_inter.y -= diff.y;
    p_inter.z -= diff.z;
    p_inter.x *= 0.1f;
    p_inter.y *= 0.1f;
    p_inter.z *= 0.1f;

    vector3 p_final;
    p_final.x = v1.x + p_inter.x;
    p_final.y = v1.y + p_inter.y;
    p_final.z = v1.z + p_inter.z;

    float final_sq = p_final.y * p_final.y + p_final.x * p_final.x + p_final.z * p_final.z;
    float final_len = x_sqrt__Ff(final_sq);

    float scale = 0.0f;
    if (final_len > 0.0f) {
        scale = len / final_len;
    }

    p_final.x *= scale;
    p_final.y *= scale;
    p_final.z *= scale;

    void* target2 = fn_80116DA4(self);
    vector3 target2_pos = *(vector3*)((char*)target2 + 1356);

    vector3 new_pos;
    new_pos.x = target2_pos.x + p_final.x;
    new_pos.y = *(float*)((char*)self + 76);
    new_pos.z = target2_pos.z + p_final.z;

    SetPosition__6CActorFRC7vector3(self, &new_pos);
}
}
