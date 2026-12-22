// Vexx (GJXP51) - matrix by vector products, written as paired-single assembly in retail
// Range: 0x8021929C - 0x80219344
struct Vec3 {
    float x, y, z;
};
typedef float Matrix34[3][4];

extern "C" {
// 0x8021929C
void fn_8021929C(const Matrix34 m, const Vec3* from, Vec3* to) {
    Vec3 result;
    result.x = m[0][0] * from->x + m[0][1] * from->y + m[0][2] * from->z + m[0][3];
    result.y = m[1][0] * from->x + m[1][1] * from->y + m[1][2] * from->z + m[1][3];
    result.z = m[2][0] * from->x + m[2][1] * from->y + m[2][2] * from->z + m[2][3];
    *to = result;
}

// 0x802192F0
void fn_802192F0(const Matrix34 m, const Vec3* from, Vec3* to) {
    Vec3 result;
    result.x = m[0][0] * from->x + m[0][1] * from->y + m[0][2] * from->z;
    result.y = m[1][0] * from->x + m[1][1] * from->y + m[1][2] * from->z;
    result.z = m[2][0] * from->x + m[2][1] * from->y + m[2][2] * from->z;
    *to = result;
}
}
