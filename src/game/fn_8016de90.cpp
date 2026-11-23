
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A170;
extern const Vec3 m_ZeroVector__6CActor;

float x_sqrt__Ff(float);
void BuildAngles__15CSchizoRotationFRC10quaternion(void*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const void*);

void fn_8016DE90(char* self) {
    char* phys = *(char**)(self + 276);
    *(float*)(self + 2084) = lbl_8027A170;
    
    const Vec3* pVec = (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
    
    Vec3 vel = *pVec;
    vel.y = lbl_8027A170;
    *(float*)(self + 2232) = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    
    Vec3 rot;
    if (*(int*)(self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
    } else {
        rot = *(const Vec3*)(self + 264);
    }
    
    rot.x = lbl_8027A170;
    SetRotations__6CActorFRC7radian3(self, &rot);
}
}
