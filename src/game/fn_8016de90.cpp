
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A170;
extern const Vec3 m_ZeroVector__6CActor;

float x_sqrt__Ff(float);
void BuildAngles__15CSchizoRotationFRC10quaternion(void*, const void*);
void SetRotations__6CActorFRC7radian3(void*, const void*);

static inline void BA_(void* o, const void* q) { BuildAngles__15CSchizoRotationFRC10quaternion(o, q); }
void GlideSetup__13CPlayerObjectFR6CActor(char* self) {
    char* phys = *(char**)(self + 276);
    *(float*)(self + 2084) = lbl_8027A170;
    
    const Vec3* pVec = (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
    
    Vec3 vel = *pVec;
    vel.y = lbl_8027A170;
    Vec3* pv = &vel;
    *(float*)(self + 2232) = x_sqrt__Ff(pv->x * pv->x + pv->y * pv->y + pv->z * pv->z);
    
    Vec3 rot;
    if (*(int*)(self + 244) != 0) {
        BA_(&rot, self + 248);
    } else {
        { const int* s_ = (const int*)(self + 264); ((int*)&rot)[0] = s_[0]; ((int*)&rot)[1] = s_[1]; ((int*)&rot)[2] = s_[2]; }
    }
    
    rot.x = lbl_8027A170;
    SetRotations__6CActorFRC7radian3(self, &rot);
}
}
