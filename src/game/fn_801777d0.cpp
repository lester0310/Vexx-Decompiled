struct vector3 { float x, y, z; };
struct Collision { char pad[136]; };

extern "C" {
extern const float lbl_8027A52C;
extern const float lbl_8027A530;
extern const float lbl_8027A534;
extern const float lbl_8027A538;
extern const float lbl_8027A53C;
extern const float lbl_8027A540;
extern const float lbl_8027A544;
extern const float lbl_8027A548;
extern const float lbl_8027A54C;

void x_sincos__FfRfRf(float, float&, float&);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    void*, Collision*, void*, int, const vector3*, const vector3*, float);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const vector3*);
void fn_801171C0(vector3*, const vector3*, const vector3*, float, int);

void fn_801777D0(char* self) {
    int r24 = 0;
    float f31 = lbl_8027A530;
    if (*(int*)(self + 3036) != 0) {
        f31 = lbl_8027A534;
    }

    vector3 v8;
    v8.x = lbl_8027A538;
    v8.y = lbl_8027A538;
    v8.z = lbl_8027A52C;

    float angleOffset = lbl_8027A53C;
    char* p324 = *(char**)(self + 324);
    int type324 = (p324 != 0) ? *(int*)p324 : 0;
    if (type324 == 53) {
        angleOffset = lbl_8027A540;
    }

    float sinVal, cosVal;
    x_sincos__FfRfRf(*(float*)(self + 3416) + angleOffset, sinVal, cosVal);

    float origZ = v8.z;
    float origX = v8.x;
    v8.z = cosVal * origZ - sinVal * origX;
    v8.x = cosVal * origX + sinVal * origZ;

    vector3 delta18;
    delta18.x = lbl_8027A538;
    delta18.y = lbl_8027A538;
    delta18.z = lbl_8027A538;

    void* sptr = *(void**)(self + 520);
    char* actor = 0;
    if (sptr != 0) {
        actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor((char*)sptr + 4);
    }
    if (actor != 0) {
        int flag = 1;
        if (!(*(unsigned int*)(actor + 52) & 2)) flag = 0;
        if (flag == 0) {
            delta18.x = *(float*)(self + 72) - *(float*)(self + 196);
            delta18.y = *(float*)(self + 76) - *(float*)(self + 200);
            delta18.z = *(float*)(self + 80) - *(float*)(self + 204);
        }
    }

    vector3 p40;
    p40.x = lbl_8027A538;
    p40.y = f31;
    p40.z = lbl_8027A544;

    float sinPitch, cosPitch;
    x_sincos__FfRfRf(*(float*)(self + 3420), sinPitch, cosPitch);

    float p40_y = p40.y;
    float p40_z = p40.z;
    p40.z = cosPitch * p40_z + sinPitch * p40_y;
    p40.y = cosPitch * p40_y - sinPitch * p40_z;

    float sinYaw, cosYaw;
    x_sincos__FfRfRf(*(float*)(self + 3416), sinYaw, cosYaw);

    float p40_x = p40.x;
    p40_z = p40.z;
    p40.x = cosYaw * p40_x + sinYaw * p40_z + *(float*)(self + 72);
    p40.z = cosYaw * p40_z - sinYaw * p40_x;

    p40.x += v8.x;
    p40.y += *(float*)(self + 76) + v8.y;
    p40.z += *(float*)(self + 80) + v8.z;

    vector3 p56;
    p56.x = *(float*)(self + 72);
    p56.y = *(float*)(self + 76) + f31;
    p56.z = *(float*)(self + 80);

    vector3 p72 = p40;
    vector3 p88;
    p88.x = p72.x - p56.x;
    p88.y = p72.y - p56.y;
    p88.z = p72.z - p56.z;

    Collision col;
    int hit = FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        *(void**)(self + 88), &col, self, 3, &p56, &p88, lbl_8027A548);
    if (hit != 0 || FluidRegionContaining__6CLevelCFRC7vector3(*(void**)(self + 88), &p72) != 0) {
        p40 = p56;
        if (*(int*)(self + 3036) != 0) {
            p40.y += v8.y;
            p40.z += v8.z;
            p40.x += v8.x;
        }
        r24 = 1;
    }

    vector3 outPos;
    fn_801171C0(&outPos, (const vector3*)(self + 3424), &p40, lbl_8027A548, 1);
    *(vector3*)(self + 3424) = outPos;
    *(float*)(self + 3424) += delta18.x;
    *(float*)(self + 3428) += delta18.y;
    *(float*)(self + 3432) += delta18.z;

    vector3 lookDir;
    lookDir.x = lbl_8027A538;
    lookDir.y = lbl_8027A538;
    lookDir.z = lbl_8027A54C;

    float sinLookPitch, cosLookPitch;
    x_sincos__FfRfRf(*(float*)(self + 3420), sinLookPitch, cosLookPitch);

    float l_y = lookDir.y;
    float l_z = lookDir.z;
    lookDir.z = cosLookPitch * l_z + sinLookPitch * l_y;
    lookDir.y = cosLookPitch * l_y - sinLookPitch * l_z;

    float sinLookYaw, cosLookYaw;
    x_sincos__FfRfRf(*(float*)(self + 3416), sinLookYaw, cosLookYaw);

    float l_x = lookDir.x;
    l_z = lookDir.z;
    lookDir.x = cosLookYaw * l_x + sinLookYaw * l_z + *(float*)(self + 72);
    lookDir.y += f31 + *(float*)(self + 76);
    lookDir.z = cosLookYaw * l_z - sinLookYaw * l_x + *(float*)(self + 80);

    if (r24 == 0 || *(int*)(self + 3036) == 0) {
        lookDir.z += v8.z;
        lookDir.y += v8.y;
        lookDir.x += v8.x;
    }

    vector3 outLook;
    fn_801171C0(&outLook, (const vector3*)(self + 3436), &lookDir, lbl_8027A548, 1);
    *(vector3*)(self + 3436) = outLook;
}
}
