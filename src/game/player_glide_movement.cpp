struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

typedef void (*ChangeModeFn)(void*, int);

extern "C" {
extern const float lbl_8027A174; // 1.0f
extern const float lbl_8027A178; // 0.5f
extern const float lbl_8027A17C; // 0.0174533f
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A180; // 0.05f
extern const float lbl_8027A184; // 57.2958f

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
void fn_80117474(radian3*, int, float, float, float);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3&);
void CalculateGlidingTurning__13CPlayerObjectFf(void*, float);
}

class CActor;

class CPlayerObject {
public:
    static void GlideAdvance(CActor& actor, float elapsed);
    void CalculateGlidingVelocity(float elapsed);
};

void CPlayerObject::GlideAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = reinterpret_cast<CPlayerObject*>(&actor);
    char* p = (char*)self;
    float limit = *(float*)(p + 0x4B0);
    float input = *(float*)(p + 0x5A8);
    float negLimit = -limit;
    float target = (negLimit + (limit - negLimit) * ((input + lbl_8027A174) * lbl_8027A178)) * lbl_8027A17C;

    radian3 angles;
    if (*(int*)(p + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)(p + 0xF8));
    } else {
        const int* src = (const int*)(p + 0x108);
        *(int*)&angles.x = *(int*)(p + 0x108);
        *(int*)&angles.y = src[1];
        *(int*)&angles.z = src[2];
    }

    fn_80117474(&angles, (int)(elapsed / lbl_8026D6B8), angles.x, target, lbl_8027A180);
    angles.x = x_ModAngle2__Ff(angles.x);
    SetRotations__6CActorFRC7radian3(p, angles);

    self->CalculateGlidingVelocity(elapsed);
    CalculateGlidingTurning__13CPlayerObjectFf(p, elapsed);

    if (*(int*)(p + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)(p + 0xF8));
    } else {
        const int* src = (const int*)(p + 0x108);
        *(int*)&angles.x = *(int*)(p + 0x108);
        *(int*)&angles.y = src[1];
        *(int*)&angles.z = src[2];
    }

    float degrees = x_ModAngle2__Ff(angles.x) * lbl_8027A184;
    float halfLimit = *(float*)(p + 0x4B0) * lbl_8027A178;

    int mode;
    if (degrees < -halfLimit) {
        mode = *(int**)(p + 0x144) != 0 ? **(int**)(p + 0x144) : 0;
        if (mode != 0x22) {
            char* vt = *(char**)(p + 0x260);
            ((ChangeModeFn)*(void**)(vt + 0x264))(p + *(short*)(vt + 0x260), 0x22);
        }
    } else if (degrees > halfLimit) {
        mode = *(int**)(p + 0x144) != 0 ? **(int**)(p + 0x144) : 0;
        if (mode != 0x23) {
            char* vt = *(char**)(p + 0x260);
            ((ChangeModeFn)*(void**)(vt + 0x264))(p + *(short*)(vt + 0x260), 0x23);
        }
    } else {
        mode = *(int**)(p + 0x144) != 0 ? **(int**)(p + 0x144) : 0;
        if (mode != 0x21) {
            char* vt = *(char**)(p + 0x260);
            ((ChangeModeFn)*(void**)(vt + 0x264))(p + *(short*)(vt + 0x260), 0x21);
        }
    }

    *(float*)(p + 0x8BC) = degrees;
}
