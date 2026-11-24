struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A2FC; // 0.0f
extern const float lbl_8027A300; // 6.28319f (2*pi)

int fn_8017124C(void* self);
void fn_8016A638(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
float fn_80178FF0(void* self, int arg);

void fn_801716A4(char* self, float dt) {
    if (fn_8017124C(self) == 0) {
        char* vt = *(char**)(self + 0x260);
        typedef void (*VFn)(void*, int);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        return;
    }

    float zero = lbl_8027A2FC;
    if (*(float*)(self + 0x5A4) == zero && *(float*)(self + 0x5A8) == zero) {
        fn_8016A638(self);
    }

    float maxStep = dt * lbl_8027A300;
    if (*(float*)(self + 0x59C) != zero) {
        Vec3 angles;
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, self + 0xF8);
        } else {
            angles = *(Vec3*)(self + 0x108);
        }

        float diff = x_ModAngle2__Ff(*(float*)(self + 0x59C));
        *(float*)(self + 0x59C) = diff;

        float rotY = angles.y;
        if (maxStep != zero) {
            float absDiff = (diff < zero) ? -diff : diff;
            if (absDiff > maxStep) {
                float step = (diff < zero) ? -maxStep : maxStep;
                *(float*)(self + 0x59C) = diff - step;
                rotY += step;
            } else {
                rotY += diff;
                *(float*)(self + 0x59C) = zero;
            }
        } else {
            rotY += diff;
        }

        angles.y = rotY;
        SetRotations__6CActorFRC7radian3(self, &angles);
    }

    float res = fn_80178FF0(self, *(int*)(self + 0xA90));
    *(float*)(self + 0xABC) = res;

    if (*(int*)(self + 0xA3C) == 174 && *(unsigned char*)(self + 0x6C) != 0) {
        *(int*)(self + 0xA3C) = 80;
        char* vt = *(char**)(self + 0x260);
        typedef void (*VFn2)(void*);
        ((VFn2)*(void**)(vt + 0x2AC))(self + *(short*)(vt + 0x2A8));
    }
}
}
