struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80279F90;
extern const float lbl_80279F94;
extern const float lbl_80279F98;
void RightwardInWorld__6CActorCFv(Vec3*, const void*);
float x_1oversqrt__Ff(float);

void CalculateUnitForwardAlongGround__13CPlayerObjectFiRC7vector3(char* self, int useFacing, const Vec3* n) {
    Vec3 cross;
    Vec3 right;
    Vec3* normal;
    if (useFacing) {
        const Vec3* facing = (const Vec3*)(self + 1472);
        if (facing->x * facing->x + facing->y * facing->y + facing->z * facing->z == lbl_80279F90) goto fallback;
        Vec3* dst = (Vec3*)(self + 2356);
        *dst = *facing;
        normal = dst;
    } else {
    fallback:
        RightwardInWorld__6CActorCFv(&right, self);
        Vec3* dst = (Vec3*)(self + 2356);
        cross.x = n->y * right.z - n->z * right.y;
        cross.y = n->z * right.x - n->x * right.z;
        cross.z = n->x * right.y - n->y * right.x;
        *dst = cross;
        normal = dst;
    }

    float inv = 0.0f;
    float x = *(float*)(self + 2356);
    float y = normal->y;
    float z = normal->z;
    float sq = x * x + y * y + z * z;
    float eps = lbl_80279F94;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        *(float*)(self + 2356) *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_80279F98;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            *(float*)(self + 2356) = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}
}
