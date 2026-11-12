// NONMATCHING: 284/280 instructions (-16 bytes)
// BLOCKER: register-matrix
// NOTES: player_portal_enter | 0/71 | 280 / 284 | Vector copy/coalescing and forward-vector base register differ; retai

extern "C" {
extern const float lbl_8027C014;
extern const float lbl_8027C018;
extern const float m_ZeroVector__6CActor[];

void BuildAngles__15CSchizoRotationFRC10quaternion(float*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const float*);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);

struct PortalVector {
    float x;
    float y;
    float z;
};

void fn_80182870(void* self) {
    char* p = static_cast<char*>(self);
    char* physics = *reinterpret_cast<char**>(p + 0x114);
    const float* src = physics ? reinterpret_cast<const float*>(physics + 0x1C)
                               : m_ZeroVector__6CActor;

    PortalVector forward = *reinterpret_cast<const PortalVector*>(src);
    forward.y = lbl_8027C014;

    float len = x_sqrt__Ff(forward.x * forward.x +
                           forward.y * forward.y +
                           forward.z * forward.z);
    if (len == lbl_8027C014) {
        forward.z = lbl_8027C018;
    }

    PortalVector angles;
    if (*reinterpret_cast<int*>(p + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(
            reinterpret_cast<float*>(&angles), p + 0xF8);
    } else {
        const int* rot = reinterpret_cast<const int*>(p + 0x108);
        *reinterpret_cast<int*>(&angles.x) = rot[0];
        *reinterpret_cast<int*>(&angles.y) = rot[1];
        *reinterpret_cast<int*>(&angles.z) = rot[2];
    }

    angles.y = x_atan2__Fff(forward.x, forward.z);
    SetRotations__6CActorFRC7radian3(
        self, reinterpret_cast<const float*>(&angles));

    char* vtbl = *reinterpret_cast<char**>(p + 0x260);
    short offset = *reinterpret_cast<short*>(vtbl + 0x260);
    void (*fn)(void*, int) =
        *reinterpret_cast<void (**)(void*, int)>(vtbl + 0x264);
    fn(p + offset, 102);
}
}
